#include "HdrGameUiShader.h"
#include <d3d11.h>
#include <wrl/client.h>
#include <array>
#include <cmath>
#include <cstring>
#include <iostream>
#include <stdexcept>

namespace {
using Microsoft::WRL::ComPtr;
using Pixel=std::array<float,4>;

void Check(bool ok,const char* reason){
    if(!ok)throw std::runtime_error(reason);
}

float Pq(double nits){
    const double f=std::pow(nits/10000.0,0.1593017578125);
    return float(std::pow((0.8359375+18.8515625*f)/(1+18.6875*f),78.84375));
}

float Encode(double nits,bool pq){return pq?Pq(nits):float(nits/80.0);}

class RenderFixture {
    ComPtr<ID3D11Device> device;
    ComPtr<ID3D11DeviceContext> context;
    ComPtr<ID3D11VertexShader> vertexShader;
    ComPtr<ID3D11Texture2D> result,staging;
    ComPtr<ID3D11RenderTargetView> target;
    ComPtr<ID3D11SamplerState> sampler;

    ComPtr<ID3D11Texture2D> MakeTexture(DXGI_FORMAT format,UINT bind,const void* pixels=nullptr,UINT stride=0,bool readback=false){
        D3D11_TEXTURE2D_DESC d{};
        d.Width=d.Height=d.MipLevels=d.ArraySize=1;
        d.Format=format;
        d.SampleDesc.Count=1;
        d.BindFlags=bind;
        if(readback){d.Usage=D3D11_USAGE_STAGING;d.CPUAccessFlags=D3D11_CPU_ACCESS_READ;}
        const D3D11_SUBRESOURCE_DATA initial{pixels,stride,0};
        ComPtr<ID3D11Texture2D> t;
        Check(SUCCEEDED(device->CreateTexture2D(&d,pixels?&initial:nullptr,&t)),"create compositor fixture texture");
        return t;
    }

public:
    RenderFixture(){
        Check(SUCCEEDED(D3D11CreateDevice(nullptr,D3D_DRIVER_TYPE_WARP,nullptr,0,nullptr,0,D3D11_SDK_VERSION,
            &device,nullptr,&context)),"create software D3D11 device");
        constexpr char source[]=R"HLSL(
struct Pixel { float4 position:SV_POSITION; float2 uv:TEXCOORD0; };
Pixel main(uint index:SV_VertexID) {
    Pixel p;
    p.position=float4(index==1?3.0:-1.0,index==2?-3.0:1.0,0.0,1.0);
    p.uv=float2(0.5,0.5);
    return p;
}
)HLSL";
        ComPtr<ID3DBlob> code;
        Check(SUCCEEDED(D3DCompile(source,sizeof(source)-1,"fixture vertex shader",nullptr,nullptr,"main","vs_4_0",0,0,&code,nullptr)),
            "compile compositor fixture vertex shader");
        Check(SUCCEEDED(device->CreateVertexShader(code->GetBufferPointer(),code->GetBufferSize(),nullptr,&vertexShader)),
            "create compositor fixture vertex shader");
        result=MakeTexture(DXGI_FORMAT_R32G32B32A32_FLOAT,D3D11_BIND_RENDER_TARGET);
        staging=MakeTexture(DXGI_FORMAT_R32G32B32A32_FLOAT,0,nullptr,0,true);
        Check(SUCCEEDED(device->CreateRenderTargetView(result.Get(),nullptr,&target)),"create fixture render-target view");
        D3D11_SAMPLER_DESC desc{};
        desc.Filter=D3D11_FILTER_MIN_MAG_MIP_POINT;
        desc.AddressU=desc.AddressV=desc.AddressW=D3D11_TEXTURE_ADDRESS_CLAMP;
        desc.ComparisonFunc=D3D11_COMPARISON_NEVER;
        desc.MaxLOD=D3D11_FLOAT32_MAX;
        Check(SUCCEEDED(device->CreateSamplerState(&desc,&sampler)),"create compositor fixture sampler");
        D3D11_RASTERIZER_DESC raster{};
        raster.FillMode=D3D11_FILL_SOLID;
        raster.CullMode=D3D11_CULL_NONE;
        raster.DepthClipEnable=TRUE;
        ComPtr<ID3D11RasterizerState> state;
        Check(SUCCEEDED(device->CreateRasterizerState(&raster,&state)),"create compositor fixture rasterizer");
        context->RSSetState(state.Get());
    }

    ComPtr<ID3D11PixelShader> CreatePixelShader(bool pq){
        ComPtr<ID3DBlob> code;
        Check(SUCCEEDED(dg::hdr::game_ui::Compile(pq,&code)),"compile game interface pixel shader");
        ComPtr<ID3D11PixelShader> shader;
        Check(SUCCEEDED(device->CreatePixelShader(code->GetBufferPointer(),code->GetBufferSize(),nullptr,&shader)),
            "create game interface pixel shader");
        return shader;
    }

    Pixel Draw(ID3D11PixelShader* shader,const std::array<unsigned char,4>& ui,const Pixel& scene,float level){
        const auto layer=MakeTexture(DXGI_FORMAT_R8G8B8A8_UNORM_SRGB,D3D11_BIND_SHADER_RESOURCE,ui.data(),4);
        const auto source=MakeTexture(DXGI_FORMAT_R32G32B32A32_FLOAT,D3D11_BIND_SHADER_RESOURCE,scene.data(),16);
        ComPtr<ID3D11ShaderResourceView> uiView,sceneView;
        Check(SUCCEEDED(device->CreateShaderResourceView(layer.Get(),nullptr,&uiView))&&
            SUCCEEDED(device->CreateShaderResourceView(source.Get(),nullptr,&sceneView)),"create fixture input views");

        // Match the original composer constant buffer with UILevel at 0xAC.
        std::array<float,44> cb{};
        cb.back()=level;
        D3D11_BUFFER_DESC desc{};
        desc.ByteWidth=static_cast<UINT>(sizeof(cb));
        desc.BindFlags=D3D11_BIND_CONSTANT_BUFFER;
        const D3D11_SUBRESOURCE_DATA initial{cb.data(),0,0};
        ComPtr<ID3D11Buffer> constants;
        Check(SUCCEEDED(device->CreateBuffer(&desc,&initial,&constants)),"create fixture UI constants");

        ID3D11Buffer* buffer=constants.Get();
        ID3D11ShaderResourceView* views[]={uiView.Get(),sceneView.Get()};
        ID3D11SamplerState* samplers[]={sampler.Get(),sampler.Get()};
        ID3D11RenderTargetView* rtv=target.Get();
        const D3D11_VIEWPORT viewport{0,0,1,1,0,1};
        context->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
        context->VSSetShader(vertexShader.Get(),nullptr,0);
        context->PSSetShader(shader,nullptr,0);
        context->PSSetShaderResources(0,2,views);
        context->PSSetSamplers(0,2,samplers);
        context->PSSetConstantBuffers(0,1,&buffer);
        context->RSSetViewports(1,&viewport);
        context->OMSetRenderTargets(1,&rtv,nullptr);
        context->Draw(3,0);
        context->OMSetRenderTargets(0,nullptr,nullptr);
        context->CopyResource(staging.Get(),result.Get());
        D3D11_MAPPED_SUBRESOURCE mapped{};
        Check(SUCCEEDED(context->Map(staging.Get(),0,D3D11_MAP_READ,0,&mapped)),"read compositor fixture pixel");
        Pixel pixel{};
        std::memcpy(pixel.data(),mapped.pData,sizeof(pixel));
        context->Unmap(staging.Get(),0);
        return pixel;
    }
};

void Run(){
    RenderFixture render;
    for(bool pq:{false,true}){
        auto shader=render.CreatePixelShader(pq);
        const auto white=dg::hdr::UiWhiteNits;
        const float background=Encode(60,pq);
        const Pixel scene{background,background,background,1};
        Check(render.Draw(shader.Get(),{0,0,0,0},scene,4)==scene,"clear interface preserves the exact HDR scene pixel");
        const auto first=render.Draw(shader.Get(),{255,255,255,255},scene,1);
        const auto second=render.Draw(shader.Get(),{255,255,255,255},scene,2);
        Check(std::abs(first[0]-Encode(white,pq))<.002f&&std::abs(second[0]-Encode(2*white,pq))<.002f,
            "game UI constant changes reference-white luminance in each output format");
        const auto red=render.Draw(shader.Get(),{255,0,0,255},scene,1);
        Check(std::abs(red[0]-Encode(white*(pq?.627404:1),pq))<.002f&&
            std::abs(red[1]-Encode(white*(pq?.069097:0),pq))<.002f&&
            std::abs(red[2]-Encode(white*(pq?.016391:0),pq))<.002f,
            "calibration maps a primary into the negotiated output primaries");
        const auto partial=render.Draw(shader.Get(),{188,188,188,128},scene,1);
        const double premultiplied=std::pow((188.0/255+.055)/1.055,2.4);
        const auto expected=Encode(60.0*(1.0-128.0/255)+white*premultiplied,pq);
        Check(std::abs(partial[0]-expected)<.009f,"partially covered white retains its original brightness and coverage");
        const Pixel black{Encode(0,pq),Encode(0,pq),Encode(0,pq),1};
        const auto panelGray=render.Draw(shader.Get(),{88,88,88,255},black,1);
        const double gray=std::pow((88.0/255+.055)/1.055,2.4);
        Check(std::abs(panelGray[0]-Encode(white*gray*std::sqrt(gray),pq))<.002f,
            "dim panel colors regain contrast even in an opaque UI layer");
        const auto zero=render.Draw(shader.Get(),{0,0,0,128},scene,0);
        Check(std::isfinite(zero[0])&&std::abs(zero[0]-Encode(60.0*(1.0-128.0/255),pq))<.002f,
            "a zero legacy gain is safe over semi-transparent black");

        const float high=Encode(1600,pq);
        const Pixel brightScene{high,high,high,1};
        Check(render.Draw(shader.Get(),{0,0,0,0},brightScene,1)==brightScene,
            "no menu coverage preserves a bright scene exactly");
        const auto darkPanel=render.Draw(shader.Get(),{0,0,0,128},brightScene,1);
        const double knee=white;
        const double excess=1600.0-knee;
        const double rolled=knee+excess/(1.0+excess/knee);
        Check(std::abs(darkPanel[0]-Encode(rolled*(1.0-128.0/255.0),pq))<.004f&&darkPanel[3]==1.f,
            "HDR highlights under a menu panel roll off while the final composite stays opaque");
        const auto softEdge=render.Draw(shader.Get(),{0,0,0,5},brightScene,1);
        Check(std::abs(softEdge[0]-Encode(1600.0*(1.0-5.0/255.0),pq))<.005f,
            "light coverage at text edges uses the scene without backdrop compression");
    }
}
}

int main(){
    try{
        Run();
        std::cout<<"HDR game interface pixels passed in HDR10 and scRGB on D3D11 WARP\n";
        return 0;
    }catch(const std::exception& e){
        std::cerr<<e.what()<<'\n';
        return 1;
    }
}
