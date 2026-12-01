#pragma once
#include "HdrShaderColor.h"

namespace dg::hdr::game_ui {
inline HRESULT Compile(bool pq,ID3DBlob** bytecode,bool preview=false){
    // The game's UITargetRT is a BGRA8 sRGB view containing linear
    // premultiplied color when sampled. HDRSourceRT matches the output.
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
#if !DGE_UI_PREVIEW
    if(ui.a<=0.0) return scene;
#endif
    const float sceneWeight=1.0-saturate(ui.a);
    const float white=clamp(UI_WHITE_NITS*uiLevel,1.0,4.0*UI_WHITE_NITS);
#if DGE_UI_PREVIEW
#if HDR10
    return float4(EncodePq(ToBt2020(ui.rgb)*white),1.0);
#else
    return float4(ui.rgb*(white/80.0),1.0);
#endif
#elif HDR10
    const float3 color=EncodePq(DecodePq(scene.rgb)*sceneWeight+ToBt2020(ui.rgb)*white);
    return float4(color,scene.a);
#else
    const float3 color=scene.rgb*sceneWeight+ui.rgb*(white/80.0);
    return float4(color,scene.a);
#endif
}
)HLSL";
    const std::string shader=std::string(preview?"#define DGE_UI_PREVIEW 1\n":"#define DGE_UI_PREVIEW 0\n")+source;
    return CompileColorShader(shader,pq,"DGE HDR game interface",bytecode);
}
}
