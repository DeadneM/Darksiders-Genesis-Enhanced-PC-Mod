#include "HdrGameUiShader.h"
#include "HdrPauseExit.h"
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
using UiPixel=std::array<unsigned char,4>;
constexpr UINT Side=33;
using UiGrid=std::array<UiPixel,Side*Side>;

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

    ComPtr<ID3D11Texture2D> MakeTexture(DXGI_FORMAT format,UINT bind,const void* pixels=nullptr,UINT stride=0,bool readback=false,UINT side=1){
        D3D11_TEXTURE2D_DESC d{};
        d.Width=d.Height=side;
        d.MipLevels=d.ArraySize=1;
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
// The Slate pixel shader consumes TEXCOORD0 from v0.xy. With position
// first the fixture sampled a corner, which a 1x1 texture cannot reveal.
struct Pixel { float2 uv:TEXCOORD0; float4 position:SV_POSITION; };
cbuffer Fixture : register(b0) { float2 samplePoint; };
Pixel main(uint index:SV_VertexID) {
    Pixel p;
    p.position=float4(index==1?3.0:-1.0,index==2?-3.0:1.0,0.0,1.0);
    p.uv=samplePoint;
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

    ComPtr<ID3D11PixelShader> CreatePixelShader(bool pq,bool decodeUi=false,bool adjustScene=false,bool pauseExit=false){
        ComPtr<ID3DBlob> code;
        Check(SUCCEEDED(dg::hdr::game_ui::Compile(pq,&code,decodeUi,adjustScene,pauseExit)),"compile game interface pixel shader");
        ComPtr<ID3D11PixelShader> shader;
        Check(SUCCEEDED(device->CreatePixelShader(code->GetBufferPointer(),code->GetBufferSize(),nullptr,&shader)),
            "create game interface pixel shader");
        return shader;
    }

    Pixel Draw(ID3D11PixelShader* shader,const UiPixel& ui,const Pixel& scene,float level,float sceneGain=1,float scenePeak=0,float gray=18,float black=0,const UiGrid* grid=nullptr,
               float release=1.f,float u=.5f,float v=.5f){
        // The game exposes Slate's UI target through a BGRA8 UNORM view.
        const std::array<unsigned char,4> bgra{ui[2],ui[1],ui[0],ui[3]};
        const auto layer=grid?MakeTexture(DXGI_FORMAT_B8G8R8A8_UNORM,D3D11_BIND_SHADER_RESOURCE,grid->data(),4*Side,false,Side):
            MakeTexture(DXGI_FORMAT_B8G8R8A8_UNORM,D3D11_BIND_SHADER_RESOURCE,bgra.data(),4);
        const auto source=MakeTexture(DXGI_FORMAT_R32G32B32A32_FLOAT,D3D11_BIND_SHADER_RESOURCE,scene.data(),16);
        ComPtr<ID3D11ShaderResourceView> uiView,sceneView;
        Check(SUCCEEDED(device->CreateShaderResourceView(layer.Get(),nullptr,&uiView))&&
            SUCCEEDED(device->CreateShaderResourceView(source.Get(),nullptr,&sceneView)),"create fixture input views");

        // Match the original composer constant buffer with UILevel at 0xAC.
        std::array<float,44> cb{};
        cb[0]=u;cb[1]=v;cb.back()=level;
        D3D11_BUFFER_DESC desc{};
        desc.ByteWidth=static_cast<UINT>(sizeof(cb));
        desc.BindFlags=D3D11_BIND_CONSTANT_BUFFER;
        const D3D11_SUBRESOURCE_DATA initial{cb.data(),0,0};
        ComPtr<ID3D11Buffer> constants;
        Check(SUCCEEDED(device->CreateBuffer(&desc,&initial,&constants)),"create fixture UI constants");

        std::array<float,8> gain{sceneGain,scenePeak,gray,black,release};
        desc.ByteWidth=sizeof(gain);
        const D3D11_SUBRESOURCE_DATA gainInitial{gain.data(),0,0};
        ComPtr<ID3D11Buffer> gainBuffer;
        Check(SUCCEEDED(device->CreateBuffer(&desc,&gainInitial,&gainBuffer)),"create fixture scene gain");
        ID3D11Buffer* buffers[]={constants.Get(),gainBuffer.Get()};
        ID3D11ShaderResourceView* views[]={uiView.Get(),sceneView.Get()};
        ID3D11SamplerState* samplers[]={sampler.Get(),sampler.Get()};
        ID3D11RenderTargetView* rtv=target.Get();
        const D3D11_VIEWPORT viewport{0,0,1,1,0,1};
        context->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
        context->VSSetShader(vertexShader.Get(),nullptr,0);
        context->VSSetConstantBuffers(0,1,buffers);
        context->PSSetShader(shader,nullptr,0);
        context->PSSetShaderResources(0,2,views);
        context->PSSetSamplers(0,2,samplers);
        context->PSSetConstantBuffers(0,2,buffers);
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
    dg::hdr::game_ui::PauseExit exitWindow;
    exitWindow.Observe(false,100);
    Check(exitWindow.Release(100)==0,"normal gameplay has no pause cleanup");
    exitWindow.Observe(true,150);
    Check(exitWindow.Release(160)==0,"the open menu remains intact");
    exitWindow.Observe(false,200);
    exitWindow.Observe(false,220);
    Check(exitWindow.Release(199)==0&&exitWindow.Release(200)==0,"start at the native frame");
    Check(exitWindow.Release(280)==.5f&&exitWindow.Release(360)==1,"one smooth fade per unpause");
    Check(exitWindow.Release(550)==1&&exitWindow.Release(770)==1,"no rebound at 350 ms or at the end of the recorded exit");
    Check(exitWindow.Release(200+exitWindow.DurationMs)==0,"release is bounded");
    exitWindow.Observe(true,1100);
    exitWindow.Observe(false,1200);
    exitWindow.Observe(true,1310);
    Check(exitWindow.Release(1310)==0,"reopening the menu cancels cleanup immediately");
    exitWindow.Observe(false,1400);
    exitWindow.Reset();
    Check(exitWindow.Release(1500)==0,"resetting the HDR surface cancels pending cleanup");
    RenderFixture render;
    for(bool pq:{false,true}){
        auto shader=render.CreatePixelShader(pq);
        const auto white=dg::hdr::UiWhiteNits;
        const float background=Encode(200,pq);
        const Pixel scene{background,background,background,1};
        Check(render.Draw(shader.Get(),{0,0,0,0},scene,4)==scene,"clear interface preserves the exact HDR scene pixel");
        auto decode=render.CreatePixelShader(pq,true);
        Check(render.Draw(decode.Get(),{0,0,0,0},scene,1)==scene,"sRGB decoding leaves uncovered scene pixels exact");
        const auto gray=render.Draw(decode.Get(),{128,128,128,255},scene,1);
        const double linearGray=std::pow((128.0/255+.055)/1.055,2.4);
        Check(std::abs(gray[0]-Encode(white*linearGray,pq))<.002f,"sRGB gray is decoded exactly once");
        const auto whiteEdge=render.Draw(decode.Get(),{128,128,128,128},scene,1);
        Check(std::abs(whiteEdge[0]-Encode((200.0*127+white*128)/255,pq))<.002f,
            "sRGB decoding preserves the coverage and color of a white edge");
        const auto brightest=render.Draw(decode.Get(),{255,255,255,255},scene,dg::hdr::MaxUiGain);
        Check(std::abs(brightest[0]-Encode(2000,pq))<.003f,"UI white reaches 2000 nits");
        auto sceneShader=render.CreatePixelShader(pq,true,true);
        auto exitShader=render.CreatePixelShader(pq,true,true,true);
        UiGrid layer{};
        const UiPixel matte{0,0,0,192};
        const auto drawGrid=[&](ID3D11PixelShader* ps,float gain=1.f){
            return render.Draw(ps,{},scene,1,gain,0,18,0,&layer);
        };
        const auto drawPanel=[&](){
            for(UINT row=0;row<Side;++row)for(UINT col=11;col<=21;++col)
                layer[row*Side+col]=matte;
        };
        drawPanel();
        Check(drawGrid(exitShader.Get())==scene,"exit restores the scene underneath a localized black panel");
        const auto at=[&](ID3D11PixelShader* ps,float release,UINT col=16,UINT row=16){
            return render.Draw(ps,{},scene,1,1,0,18,0,&layer,release,(col+.5f)/Side,(row+.5f)/Side);
        };
        Check(at(exitShader.Get(),0)==drawGrid(sceneShader.Get()),"first exit frame retains the native panel");
        Check(std::abs(at(exitShader.Get(),.5f)[0]-Encode(200.0*159/255,pq))<.002f,"half release blends linearly with the scene");
        Check(std::abs(drawGrid(exitShader.Get(),2)[0]-Encode(400,pq))<.002f,"cleanup retains live exposure");
        Check(std::abs(drawGrid(sceneShader.Get())[0]-Encode(200.0*63/255,pq))<.002f,"open menu keeps its black panel");
        layer.fill({0,0,0,64});
        drawPanel();
        Check(std::abs(drawGrid(exitShader.Get())[0]-Encode(200.0*191/255,pq))<.002f,"keep the shared screen fade underneath the panel");
        layer.fill(matte);
        Check(drawGrid(exitShader.Get())==drawGrid(sceneShader.Get()),"a full-screen dark fade remains intact");
        layer.fill({0,0,0,255});
        Check(drawGrid(exitShader.Get())==drawGrid(sceneShader.Get()),"a black loading frame remains intact");
        // The last two opacity steps of the BGRA8 layer still darken HDR pixels.
        for(const auto alpha:std::array<unsigned char,2>{1,2}){
            layer.fill({});
            for(UINT row=0;row<Side;++row)for(UINT col=10;col<=22;++col)
                layer[row*Side+col]={0,0,0,alpha};
            Check(at(sceneShader.Get(),1)[0]<scene[0],"faint panel is measurable before cleanup");
            Check(at(exitShader.Get(),1)==scene,"last opacity steps of a closing panel clear completely");
            layer.fill({0,0,0,alpha});
            Check(at(exitShader.Get(),1)==at(sceneShader.Get(),1),"faint full-screen fade remains intact");
        }
        layer.fill({});
        layer[layer.size()/2]=matte;
        Check(drawGrid(exitShader.Get())==drawGrid(sceneShader.Get()),"a small dark HUD element remains intact");
        drawPanel();
        layer[layer.size()/2]={0,32,220,255};
        Check(drawGrid(exitShader.Get())==drawGrid(sceneShader.Get()),"colored UI over the panel remains intact");
        // Full-height textured strip, nonuniform coverage and residual type,
        // followed by a solid rectangle as seen late in the recorded exit.
        layer.fill({});
        for(UINT row=0;row<Side;++row)for(UINT col=10;col<=22;++col){
            layer[row*Side+col]={8,12,16,static_cast<unsigned char>(164+(row+col)%80)};
        }
        layer[16*Side+16]={40,35,29,235};
        layer[16*Side+18]={0,0,0,255};
        layer[19*Side+16]={0,0,0,128};
        layer[16*Side+3]=matte;
        for(UINT col:{10u,16u,18u,22u})
            Check(at(exitShader.Get(),1,col)==scene,"no dark outlines or glyph-shaped holes on the scene");
        Check(at(exitShader.Get(),1,3)==at(sceneShader.Get(),1,3),"a dark icon outside the panel survives");
        for(UINT col:{9u,23u}){
            layer[16*Side+col]={0,0,0,24};
            Check(at(exitShader.Get(),0,col)==at(sceneShader.Get(),1,col),"the open panel keeps its edge");
            Check(at(exitShader.Get(),1,col)==scene,"a partial edge touching the panel clears on either side");
            layer[16*Side+col]={24,24,24,24};
            Check(at(exitShader.Get(),1,col)==at(sceneShader.Get(),1,col),"bright foreground on the edge survives");
        }
        layer[17*Side+9]=matte;
        layer[17*Side+10]={};
        Check(at(exitShader.Get(),1,9,17)==at(sceneShader.Get(),1,9,17),"a gap prevents removal of an adjacent HUD mark");
        layer[16*Side+16]={0,16,96,112};
        Check(at(exitShader.Get(),1)==at(sceneShader.Get(),1),"bright translucent HUD foreground survives");
        for(auto& pixel:layer)if(pixel[3])pixel={0,0,0,255};
        Check(at(exitShader.Get(),exitWindow.Release(1500))==at(sceneShader.Get(),1),"surface reset leaves the panel intact");
        exitWindow.Observe(true,1600);
        exitWindow.Observe(false,1700);
        Check(at(exitShader.Get(),exitWindow.Release(2250))==scene,"solid black tail stays clear after 550 ms");
        exitWindow.Reset();
        // A tapered border reaches the upper probe on the right, the lower
        // one on the left. Its outer columns outlive the panel art on exit.
        layer.fill({});
        drawPanel();
        for(UINT n=1;n<=6;++n){
            for(UINT row=0;row<Side;++row){
                if(row<=18)layer[row*Side+21+n]=matte;
                if(row>=14)layer[row*Side+11-n]=matte;
            }
            for(UINT col:{11-n,21+n}){
                const auto original=at(sceneShader.Get(),1,col);
                Check(original[0]<scene[0],"edge darkens the scene before release");
                Check(at(exitShader.Get(),0,col)==original,"open menu keeps both tapered edges");
                Check(at(exitShader.Get(),1,col)==(n<=5?scene:original),"clear only the connected five-texel rim");
            }
        }
        layer[16*Side+23]={};
        Check(at(exitShader.Get(),1,26)==at(sceneShader.Get(),1,26),"do not jump an interior gap to reach the panel");
        layer[16*Side+6]={72,72,72,72};
        Check(at(exitShader.Get(),1,6)==at(sceneShader.Get(),1,6),"bright HUD pixels survive on the extended rim");
        layer.fill({});
        for(UINT row=10;row<=22;++row)for(UINT col=10;col<=22;++col)layer[row*Side+col]=matte;
        Check(at(exitShader.Get(),1)==at(sceneShader.Get(),1),"a shorter black HUD block is not a pause panel");
        Check(render.Draw(exitShader.Get(),{24,16,80,0},scene,1)==scene,"zero coverage ignores stale color");
        const auto dim=render.Draw(sceneShader.Get(),{0,0,0,0},scene,1,.5f);
        const auto bright=render.Draw(sceneShader.Get(),{0,0,0,0},scene,1,2.f);
        Check(std::abs(dim[0]-Encode(100,pq))<.002f&&std::abs(bright[0]-Encode(400,pq))<.002f,
            "scene exposure changes untouched scene pixels in both HDR formats");
        const auto limited=render.Draw(sceneShader.Get(),{0,0,0,0},scene,1,1,100);
        Check(std::abs(limited[0]-Encode(75.0+25.0*125.0/150.0,pq))<.002f,
            "soft highlight limit approaches the requested peak");
        const auto belowKnee=render.Draw(sceneShader.Get(),{0,0,0,0},scene,1,1,400);
        Check(std::abs(belowKnee[0]-scene[0])<.002f,"peak limit leaves midtones below its knee alone");
        const float middle=Encode(18,pq);
        const Pixel middleScene{middle,middle,middle,1};
        const auto middleAdjusted=render.Draw(sceneShader.Get(),{0,0,0,0},middleScene,1,1,0,32,.5f);
        Check(std::abs(middleAdjusted[0]-Encode(32,pq))<.002f,"middle gray reaches its calibration target");
        const Pixel blackScene{Encode(0,pq),Encode(0,pq),Encode(0,pq),1};
        const auto raisedBlack=render.Draw(sceneShader.Get(),{0,0,0,0},blackScene,1,1,0,18,.5f);
        Check(std::abs(raisedBlack[0]-Encode(.5,pq))<.002f,"scene black reaches its calibration floor");
        const auto exposedWhite=render.Draw(sceneShader.Get(),{255,255,255,255},scene,1,2.f,100);
        Check(std::abs(exposedWhite[0]-Encode(white,pq))<.002f,"scene exposure preserves opaque UI white");
        const auto first=render.Draw(shader.Get(),{255,255,255,255},scene,1);
        const auto second=render.Draw(shader.Get(),{255,255,255,255},scene,2);
        Check(std::abs(first[0]-Encode(white,pq))<.002f&&std::abs(second[0]-Encode(2*white,pq))<.002f,
            "game UI constant changes reference-white luminance in each output format");
        const auto red=render.Draw(shader.Get(),{255,0,0,255},scene,1);
        Check(std::abs(red[0]-Encode(white*(pq?.627404:1),pq))<.002f&&
            std::abs(red[1]-Encode(white*(pq?.069097:0),pq))<.002f&&
            std::abs(red[2]-Encode(white*(pq?.016391:0),pq))<.002f,
            "calibration maps a primary into the negotiated output primaries");
        const auto partial=render.Draw(shader.Get(),{128,128,128,128},scene,1);
        const double premultiplied=128.0/255.0;
        const auto expected=Encode(200.0*(1.0-128.0/255)+white*premultiplied,pq);
        Check(std::abs(partial[0]-expected)<.009f,"premultiplied linear UI from a UNORM view blends with partial coverage");
        const auto zero=render.Draw(shader.Get(),{0,0,0,128},scene,0);
        Check(std::isfinite(zero[0])&&std::abs(zero[0]-Encode(200.0*(1.0-128.0/255),pq))<.002f,
            "a zero legacy gain is safe over semi-transparent black");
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
