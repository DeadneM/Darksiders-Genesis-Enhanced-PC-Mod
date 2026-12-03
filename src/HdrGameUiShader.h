#pragma once
#include "HdrShaderColor.h"

namespace dg::hdr::game_ui {
inline HRESULT Compile(bool pq,ID3DBlob** bytecode,bool decodeUi=false){
    // The game binds a BGRA8 UNORM view for UITargetRT. This blend
    // expects linear premultiplied RGB. HDRSourceRT matches the output.
    // The native UILevel binding is b0 + 0xAC in both permutations.
    static constexpr char source[]=R"HLSL(
Texture2D uiLayer : register(t0);
Texture2D hdrScene : register(t1);
SamplerState uiSampler : register(s0);
SamplerState sceneSampler : register(s1);
cbuffer UiGlobals : register(b0) { float uiLevel : packoffset(c10.w); };
float4 main(float2 uv : TEXCOORD0) : SV_Target {
    const float4 scene=hdrScene.Sample(sceneSampler,uv);
    const float4 ui=uiLayer.Sample(uiSampler,uv);
    if(ui.a<=0.0) return scene;
    const float coverage=saturate(ui.a);
    const float sceneWeight=1.0-coverage;
    float3 uiLinear=ui.rgb;
#if DGE_DECODE_UI
    // Decode the straight color and restore its original coverage.
    const float3 straight=saturate(ui.rgb/coverage);
    uiLinear=coverage*lerp(straight/12.92,pow((straight+0.055)/1.055,2.4),step(0.04045,straight));
#endif
    const float white=clamp(UI_WHITE_NITS*uiLevel,1.0,UI_MAX_WHITE_NITS);
#if HDR10
    const float3 color=EncodePq(DecodePq(scene.rgb)*sceneWeight+ToBt2020(uiLinear)*white);
#else
    const float3 color=scene.rgb*sceneWeight+uiLinear*(white/80.0);
#endif
    return float4(color,scene.a);
}
)HLSL";
    const std::string shader=std::string(decodeUi?"#define DGE_DECODE_UI 1\n":"#define DGE_DECODE_UI 0\n")+source;
    return CompileColorShader(shader,pq,"DGE HDR game interface",bytecode);
}
}
