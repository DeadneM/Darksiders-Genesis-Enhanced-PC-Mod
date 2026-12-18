#pragma once
#include "HdrShaderColor.h"

namespace dg::hdr::game_ui {
inline HRESULT Compile(bool pq,ID3DBlob** bytecode,bool decodeUi=false,bool adjustScene=false,bool pauseExit=false){
    // The game binds a BGRA8 UNORM view for UITargetRT. This blend
    // expects linear premultiplied RGB. HDRSourceRT matches the output.
    // The native UILevel binding is b0 + 0xAC in both permutations.
    static constexpr char source[]=R"HLSL(
Texture2D uiLayer : register(t0);
Texture2D hdrScene : register(t1);
SamplerState uiSampler : register(s0);
SamplerState sceneSampler : register(s1);
cbuffer UiGlobals : register(b0) { float uiLevel : packoffset(c10.w); };
#if DGE_ADJUST_SCENE
cbuffer SceneGlobals : register(b1) {
    float sceneGain; float scenePeak; float sceneGray; float sceneBlack;
#if DGE_PAUSE_EXIT
    float pauseRelease;
#endif
};
#endif
#if DGE_PAUSE_EXIT
float CoverageAt(float2 uv){
    return uiLayer.SampleLevel(uiSampler,uv,0).a;
}
float2 ColumnProbes(float x){
    return float2(CoverageAt(float2(x,0.14)),CoverageAt(float2(x,0.86)));
}
bool TouchesPausePanel(float2 uv,float floorAlpha){
    const float2 probes=ColumnProbes(uv.x);
    [branch] if(all(probes>floorAlpha))return true;

    // The moving border can leave 3-4 more texels beyond the first one.
    // Extend only on a tall edge. Never bridge a gap to a separate HUD mark.
    const uint reach=any(probes>floorAlpha)?5u:1u;
    uint width,height;
    uiLayer.GetDimensions(width,height);
    const float stepX=(uv.x<0.5?1.0:-1.0)/width;
    [loop] for(uint i=1;i<=reach;++i){
        const float x=uv.x+stepX*i;
        if(CoverageAt(float2(x,uv.y))<=floorAlpha)return false;
        if(all(ColumnProbes(x)>floorAlpha))return true;
    }
    return false;
}
float4 ReleasePauseMatte(float2 uv,float4 ui){
    // The menu art and glyphs fade to black before Slate drops their alpha.
    // Detect a tall central layer by coverage, independent of the local art.
    // Two outside samples preserve a shared screen fade and avoid the HUD.
    const float4 left=uiLayer.SampleLevel(uiSampler,float2(0.04,0.36),0);
    const float4 right=uiLayer.SampleLevel(uiSampler,float2(0.96,0.36),0);
    const float4 backdrop=left.a<right.a?left:right;
    // BGRA8 can retain a visible dark panel at just one alpha step.
    // Keep a half-step tolerance for filtering around the common fade.
    const float floorAlpha=backdrop.a+0.5/255.0;
    if(ui.a<=floorAlpha || (backdrop.a>0.0 && any(backdrop.rgb>4.5/255.0)))return ui;
    const float center=min(CoverageAt(float2(0.41,0.35)),CoverageAt(float2(0.59,0.65)));
    if(center<=floorAlpha)return ui;
    if(!TouchesPausePanel(uv,floorAlpha))return ui;

    // Fade the panel as one layer. Keep bright foreground marks, including
    // antialiased HUD edges, using straight color only for the soft guard.
    const float peak=max(ui.r,max(ui.g,ui.b))/max(ui.a,1e-8);
    const float release=pauseRelease*(1.0-smoothstep(0.25,0.65,peak));
    return lerp(ui,float4(0,0,0,backdrop.a),release);
}
#endif
#if DGE_ADJUST_SCENE
float3 CalibrateDarkTones(float3 nits){
    if(sceneGray==18.0&&sceneBlack==0.0) return nits;
#if HDR10
    const float luminance=max(dot(nits,float3(0.2627,0.6780,0.0593)),0.0);
#else
    const float luminance=max(dot(nits,float3(0.2126,0.7152,0.0722)),0.0);
#endif
    if(luminance>=100.0) return nits;
    if(luminance<18.0){
        const float fraction=luminance/18.0;
        return nits*(sceneGray/18.0)+sceneBlack*(1.0-fraction);
    }
    const float mapped=lerp(sceneGray,100.0,(luminance-18.0)/82.0);
    return nits*(mapped/luminance);
}

float3 LimitHighlights(float3 nits){
    const float peak=max(nits.r,max(nits.g,nits.b));
    const float knee=scenePeak*0.75;
    if(scenePeak<=0.0||peak<=knee) return nits;
    const float range=scenePeak-knee;
    const float excess=peak-knee;
    const float mapped=knee+range*(excess/(range+excess));
    return nits*(mapped/peak);
}
#endif
float4 main(float2 uv : TEXCOORD0) : SV_Target {
    const float4 scene=hdrScene.Sample(sceneSampler,uv);
    float4 ui=uiLayer.Sample(uiSampler,uv);
#if DGE_PAUSE_EXIT
    [branch] if(ui.a>0.0) ui=ReleasePauseMatte(uv,ui);
    if(ui.a<=0.0&&sceneGain==1.0&&scenePeak==0.0&&sceneGray==18.0&&sceneBlack==0.0) return scene;
#endif
#if DGE_ADJUST_SCENE
    const float gain=sceneGain;
#else
    if(ui.a<=0.0) return scene;
    const float gain=1.0;
#endif
    const float coverage=saturate(ui.a);
    const float sceneWeight=1.0-coverage;
    float3 uiLinear=ui.rgb;
#if DGE_DECODE_UI
    // Decode the straight color and restore its original coverage.
    const float3 straight=saturate(ui.rgb/max(coverage,1e-8));
    uiLinear=coverage*lerp(straight/12.92,pow((straight+0.055)/1.055,2.4),step(0.04045,straight));
#endif
    const float white=clamp(UI_WHITE_NITS*uiLevel,1.0,UI_MAX_WHITE_NITS);
#if HDR10
    float3 sceneNits=DecodePq(scene.rgb)*gain;
#else
    float3 sceneNits=scene.rgb*(80.0*gain);
#endif
#if DGE_ADJUST_SCENE
    sceneNits=LimitHighlights(CalibrateDarkTones(sceneNits));
#endif
#if HDR10
    const float3 color=EncodePq(sceneNits*sceneWeight+ToBt2020(uiLinear)*white);
#else
    const float3 color=(sceneNits*sceneWeight+uiLinear*white)/80.0;
#endif
    return float4(color,scene.a);
}
)HLSL";
    const std::string shader=std::string(decodeUi?"#define DGE_DECODE_UI 1\n":"#define DGE_DECODE_UI 0\n")+
        (adjustScene?"#define DGE_ADJUST_SCENE 1\n":"#define DGE_ADJUST_SCENE 0\n")+
        (pauseExit&&adjustScene?"#define DGE_PAUSE_EXIT 1\n":"#define DGE_PAUSE_EXIT 0\n")+source;
    return CompileColorShader(shader,pq,"DGE HDR game interface",bytecode);
}
}
