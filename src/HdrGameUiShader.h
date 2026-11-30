#pragma once
#include "HdrShaderColor.h"

namespace dg::hdr::game_ui {
inline HRESULT Compile(bool pq,ID3DBlob** bytecode){
    // The game's UITargetRT is a BGRA8 sRGB view containing linear
    // premultiplied color when sampled. HDRSourceRT matches the output.
    // The native UILevel binding is b0 + 0xAC in both permutations.
    static constexpr char source[]=R"HLSL(
Texture2D uiLayer : register(t0);
Texture2D hdrScene : register(t1);
SamplerState uiSampler : register(s0);
SamplerState sceneSampler : register(s1);
cbuffer UiGlobals : register(b0) { float uiLevel : packoffset(c10.w); };

float3 MenuBackdrop(float3 nits,float coverage,float white){
#if HDR10
    const float luminance=dot(nits,float3(0.2627,0.6780,0.0593));
#else
    const float luminance=dot(nits,float3(0.2126,0.7152,0.0722));
#endif
    // Roll off highlights under translucent menus. At low coverage,
    // ease in the roll-off to preserve text edges and light overlays.
    const float knee=max(white,80.0);
    const float excess=max(luminance-knee,0.0);
    const float mapped=knee+excess/(1.0+excess/knee);
    const float scale=min(1.0,mapped/max(luminance,0.001));
    return nits*lerp(1.0,scale,smoothstep(0.05,0.50,coverage));
}

float3 RestoreUiContrast(float3 premultiplied,float coverage){
    // Normalize for coverage so antialiased white text keeps its original alpha.
    // Scale all channels together to retain hue and saturation.
    const float peak=max(premultiplied.r,max(premultiplied.g,premultiplied.b));
    return premultiplied*sqrt(saturate(peak/max(coverage,0.00001)));
}

float4 main(float2 uv : TEXCOORD0) : SV_Target {
    const float4 scene=hdrScene.Sample(sceneSampler,uv);
    const float4 ui=uiLayer.Sample(uiSampler,uv);
    if(ui.a<=0.0) return scene;
    const float coverage=saturate(ui.a);
    const float sceneWeight=1.0-coverage;
    const float3 foreground=RestoreUiContrast(ui.rgb,coverage);
    const float white=clamp(UI_WHITE_NITS*uiLevel,1.0,4.0*UI_WHITE_NITS);
#if HDR10
    const float3 backdrop=MenuBackdrop(DecodePq(scene.rgb),coverage,white);
    const float3 color=EncodePq(backdrop*sceneWeight+ToBt2020(foreground)*white);
#else
    const float3 backdrop=MenuBackdrop(scene.rgb*80.0,coverage,white);
    const float3 color=(backdrop*sceneWeight+foreground*white)/80.0;
#endif
    return float4(color,1.0);
}
)HLSL";
    return CompileColorShader(source,pq,"DGE HDR game interface",bytecode);
}
}
