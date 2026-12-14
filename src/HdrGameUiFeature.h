#pragma once
#include "HdrGameUiShader.h"
#include "HdrPauseExit.h"
#include "RuntimeSettings.h"
#include "AimShaderCatalog.h"
#include <d3d11.h>
#include <wrl/client.h>
#include <array>
#include <atomic>

namespace dg::hdr::game_ui {
using CreateFn=HRESULT(STDMETHODCALLTYPE*)(ID3D11Device*,const void*,SIZE_T,ID3D11ClassLinkage*,ID3D11PixelShader**);
using SetFn=void(STDMETHODCALLTYPE*)(ID3D11DeviceContext*,ID3D11PixelShader*,ID3D11ClassInstance* const*,UINT);
using LogFn=void(*)(const char*,...);

inline bool pqProfile=false;
inline std::atomic_bool configured{false},used{false};
inline std::atomic<ID3D11PixelShader*> nativeShader{nullptr};
inline ID3D11PixelShader* correctedShader=nullptr;
inline Microsoft::WRL::ComPtr<ID3D11PixelShader> sceneShader,pauseExitShader;
inline Microsoft::WRL::ComPtr<ID3D11Buffer> sceneConstants;
// b1.c0 retains the original scene levels. Only the pause shader reads c1.x.
using SceneConstants=std::array<float,8>;
struct SceneLevels {float gain=1,peak=0,gray=18,black=0; bool operator==(const SceneLevels&) const=default;};
inline std::atomic<SceneLevels> sceneLevels{SceneLevels{}};
inline std::atomic_bool sceneReady{false};
inline thread_local ID3D11DeviceContext* correctedContext=nullptr;
inline std::atomic_bool inputsLogged{false};
inline thread_local ID3D11DeviceContext* inputContext=nullptr;
inline SRWLOCK createLock=SRWLOCK_INIT;

inline void Configure(const Settings& s,bool exact){
    pqProfile=PQ(s.mode);
    configured.store(exact&&s.mode>0&&s.dxgiSignaling&&CompatibleBuffer(s),std::memory_order_release);
}

inline void Observe(ID3D11Device* device,const void* code,size_t length,
    ID3D11PixelShader* shader,CreateFn create,LogFn log){
    if(!configured.load(std::memory_order_acquire)||nativeShader.load(std::memory_order_relaxed)||
       length!=(pqProfile?2524u:2244u))return;
    const std::span<const uint8_t> bytes{static_cast<const uint8_t*>(code),length};
    if(aim_shader_catalog::BytecodeCRC32(bytes)!=(pqProfile?0x14C532E6u:0x645078BAu)||
       aim_shader_catalog::Fingerprint(bytes)!=(pqProfile?0xEB55DF2B81EAF16Aull:0x65ED30D3922F65EEull))return;

    AcquireSRWLockExclusive(&createLock);
    if(configured.load(std::memory_order_relaxed)&&!nativeShader.load(std::memory_order_relaxed)){
        Microsoft::WRL::ComPtr<ID3DBlob> bytecode;
        HRESULT hr=Compile(pqProfile,&bytecode,true);
        if(SUCCEEDED(hr))hr=create(device,bytecode->GetBufferPointer(),bytecode->GetBufferSize(),nullptr,&correctedShader);
        if(SUCCEEDED(hr)&&correctedShader){
            Microsoft::WRL::ComPtr<ID3DBlob> sceneCode;
            if(SUCCEEDED(Compile(pqProfile,sceneCode.GetAddressOf(),true,true))&&
               SUCCEEDED(create(device,sceneCode->GetBufferPointer(),sceneCode->GetBufferSize(),nullptr,sceneShader.GetAddressOf()))){
                D3D11_BUFFER_DESC desc{};
                desc.ByteWidth=sizeof(SceneConstants);
                desc.BindFlags=D3D11_BIND_CONSTANT_BUFFER;
                sceneReady.store(SUCCEEDED(device->CreateBuffer(&desc,nullptr,sceneConstants.GetAddressOf())),std::memory_order_release);
                // Optional variant, using the same two input views and calibration constants.
                Microsoft::WRL::ComPtr<ID3DBlob> exitCode;
                if(sceneReady.load(std::memory_order_relaxed)&&
                   SUCCEEDED(Compile(pqProfile,exitCode.GetAddressOf(),true,true,true)))
                    create(device,exitCode->GetBufferPointer(),exitCode->GetBufferSize(),nullptr,pauseExitShader.GetAddressOf());
                if(log)log("HDR pause menu cleanup ready=%d",pauseExitShader?1:0);
            }
            shader->AddRef();
            nativeShader.store(shader,std::memory_order_release);
            if(log)log("HDR game UI: matched native Slate compositor and prepared calibrated shader");
        }else if(log)log("HDR game UI: calibrated shader unavailable (0x%08lX)",static_cast<unsigned long>(hr));
    }
    ReleaseSRWLockExclusive(&createLock);
}

inline bool BindCorrected(ID3D11DeviceContext* context,ID3D11PixelShader* shader,UINT classCount,SetFn set){
    correctedContext=nullptr;
    if(!inputsLogged.load(std::memory_order_relaxed)){
        const auto* native=nativeShader.load(std::memory_order_acquire);
        inputContext=shader&&shader==native&&classCount==0?context:nullptr;
    }
    if(classCount||!shader||!transportActive.load(std::memory_order_relaxed)||
       shader!=nativeShader.load(std::memory_order_acquire)||!runtime::Get().hdrCorrectUiColors.load(std::memory_order_relaxed))return false;
    AcquireSRWLockShared(&createLock);
    const bool ready=correctedShader&&configured.load(std::memory_order_relaxed);
    if(ready){
        set(context,correctedShader,nullptr,0);
        correctedContext=context;
        if(!used.load(std::memory_order_relaxed))used.store(true,std::memory_order_relaxed);
    }
    ReleaseSRWLockShared(&createLock);
    return ready;
}

inline void InspectInputs(ID3D11DeviceContext* context,LogFn log){
    if(!context||context!=inputContext||!log||inputsLogged.load(std::memory_order_relaxed))return;
    if(context->GetType()!=D3D11_DEVICE_CONTEXT_IMMEDIATE)return;
    Microsoft::WRL::ComPtr<ID3D11PixelShader> bound;
    context->PSGetShader(bound.GetAddressOf(),nullptr,nullptr);
    AcquireSRWLockShared(&createLock);
    const bool isComposite=bound&&(bound.Get()==correctedShader||bound.Get()==nativeShader.load(std::memory_order_relaxed));
    ReleaseSRWLockShared(&createLock);
    if(!isComposite){inputContext=nullptr;return;}

    ID3D11ShaderResourceView* views[2]{};
    context->PSGetShaderResources(0,2,views);
    Microsoft::WRL::ComPtr<ID3D11ShaderResourceView> ui,scene;
    ui.Attach(views[0]);
    scene.Attach(views[1]);
    if(!ui||!scene)return;
    D3D11_SHADER_RESOURCE_VIEW_DESC uiDesc{},sceneDesc{};
    ui->GetDesc(&uiDesc);
    scene->GetDesc(&sceneDesc);
    if(!inputsLogged.exchange(true,std::memory_order_relaxed))
        log("HDR Slate inputs: UI view format=%u, scene view format=%u",
            static_cast<unsigned>(uiDesc.Format),static_cast<unsigned>(sceneDesc.Format));
    inputContext=nullptr;
}

template<class Draw>
inline void DrawWithSceneExposure(ID3D11DeviceContext* context,SetFn set,Draw draw){
    if(!context||context!=correctedContext||!set||!sceneReady.load(std::memory_order_acquire)||
       !transportActive.load(std::memory_order_relaxed)){
        draw();return;
    }
    const float release=pauseExit.Release(GetTickCount64());
    const auto levels=sceneLevels.load(std::memory_order_relaxed);
    if((release==0.f&&levels==SceneLevels{})||
       context->GetType()!=D3D11_DEVICE_CONTEXT_IMMEDIATE){
        draw();return;
    }

    Microsoft::WRL::ComPtr<ID3D11PixelShader> bound,shader;
    Microsoft::WRL::ComPtr<ID3D11Buffer> constants,previous;
    context->PSGetShader(bound.GetAddressOf(),nullptr,nullptr);
    AcquireSRWLockShared(&createLock);
    if(bound&&bound.Get()==correctedShader){
        if(release>0.f&&pauseExitShader)shader=pauseExitShader;
        else if(levels!=SceneLevels{})shader=sceneShader;
        constants=sceneConstants;
    }
    ReleaseSRWLockShared(&createLock);
    if(!shader||!constants){draw();return;}

    const SceneConstants data{levels.gain,levels.peak,levels.gray,levels.black,release};
    context->PSGetConstantBuffers(1,1,previous.GetAddressOf());
    static SceneConstants uploaded{};
    if(uploaded!=data){
        context->UpdateSubresource(constants.Get(),0,nullptr,data.data(),0,0);
        uploaded=data;
    }
    ID3D11Buffer* slot=constants.Get();
    context->PSSetConstantBuffers(1,1,&slot);
    set(context,shader.Get(),nullptr,0);
    draw();
    set(context,bound.Get(),nullptr,0);
    slot=previous.Get();
    context->PSSetConstantBuffers(1,1,&slot);
}

inline void Shutdown(LogFn log){
    const bool requested=configured.exchange(false,std::memory_order_acq_rel);
    transportActive.store(false,std::memory_order_release);
    pauseExit.Reset();
    AcquireSRWLockExclusive(&createLock);
    if(log&&requested)log("HDR game UI: prepared=%d bound=%d",
        correctedShader?1:0,used.load(std::memory_order_relaxed)?1:0);
    if(auto* shader=nativeShader.exchange(nullptr))shader->Release();
    if(correctedShader){correctedShader->Release();correctedShader=nullptr;}
    sceneReady.store(false,std::memory_order_release);
    sceneShader.Reset();
    pauseExitShader.Reset();
    sceneConstants.Reset();

    inputContext=nullptr;
    ReleaseSRWLockExclusive(&createLock);
}
}
