#pragma once
#include "HdrShaderColor.h"
#include "imgui_impl_dx11.h"
#include <d3d11.h>
#include <wrl/client.h>

namespace dg::hdr::overlay_color {
// The overlay palette and font atlas use sRGB. Encode only these pixels
// for the negotiated HDR surface, with a 160-nit reference white.
inline HRESULT Compile(bool pq,ID3DBlob** bytecode){
    static constexpr char source[]=R"HLSL(
Texture2D atlas : register(t0);
SamplerState atlasSampler : register(s0);
struct Pixel {float4 position : SV_POSITION;float4 color : COLOR0;float2 uv : TEXCOORD0;};
float DecodeSrgb(float c){
    c=saturate(c);
    return c<=0.04045?c/12.92:pow((c+0.055)/1.055,2.4);
}
float4 main(Pixel input) : SV_Target {
    const float4 ui=input.color*atlas.Sample(atlasSampler,input.uv);
    const float3 rgb=float3(DecodeSrgb(ui.r),DecodeSrgb(ui.g),DecodeSrgb(ui.b));
#if HDR10
    const float3 encoded=EncodePq(ToBt2020(rgb)*UI_WHITE_NITS);
#else
    const float3 encoded=rgb*(UI_WHITE_NITS/80.0);
#endif
    return float4(encoded,ui.a);
}
)HLSL";
    return CompileColorShader(source,pq,"DGE HDR overlay",bytecode);
}

class PixelShader {
    Microsoft::WRL::ComPtr<ID3D11Device> device_;
    Microsoft::WRL::ComPtr<ID3D11PixelShader> shader_;
    bool pq_=false;

    static void Bind(const ImDrawList*,const ImDrawCmd* command){
        const auto* render=static_cast<const ImGui_ImplDX11_RenderState*>(ImGui::GetPlatformIO().Renderer_RenderState);
        if(render)render->DeviceContext->PSSetShader(static_cast<ID3D11PixelShader*>(command->UserCallbackData),nullptr,0);
    }
public:
    void Use(ID3D11Device* device,bool pq){
        if(!device)return;
        if(device_.Get()!=device||pq_!=pq){
            shader_.Reset();
            device_=device;
            pq_=pq;
            Microsoft::WRL::ComPtr<ID3DBlob> bytecode;
            if(SUCCEEDED(Compile(pq,&bytecode)))
                device->CreatePixelShader(bytecode->GetBufferPointer(),bytecode->GetBufferSize(),nullptr,&shader_);
        }
        if(!shader_)return;
        // The DX11 backend executes this before drawing and restores the
        // engine's original pixel shader when it finishes the overlay.
        ImGui::GetBackgroundDrawList()->AddCallback(&Bind,shader_.Get());
    }

    void Reset(){
        shader_.Reset();
        device_.Reset();
    }
};
}
