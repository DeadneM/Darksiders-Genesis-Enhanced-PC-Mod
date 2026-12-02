#pragma once
#include "HdrGameUiShader.h"
#include "RuntimeSettings.h"
#include "AimShaderCatalog.h"
#include <d3d11.h>
#include <wrl/client.h>
#include <atomic>

namespace dg::hdr::game_ui {
using CreateFn=HRESULT(STDMETHODCALLTYPE*)(ID3D11Device*,const void*,SIZE_T,ID3D11ClassLinkage*,ID3D11PixelShader**);
using SetFn=void(STDMETHODCALLTYPE*)(ID3D11DeviceContext*,ID3D11PixelShader*,ID3D11ClassInstance* const*,UINT);
using LogFn=void(*)(const char*,...);

inline bool pqProfile=false;
inline std::atomic_bool configured{false},transportActive{false},used{false};
inline std::atomic<ID3D11PixelShader*> nativeShader{nullptr};
inline ID3D11PixelShader* correctedShader=nullptr;
inline ID3D11PixelShader* decodedShader=nullptr;
inline std::atomic_bool decodeAvailable{false},decodeEnabled{false};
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
        HRESULT hr=Compile(pqProfile,&bytecode);
        if(SUCCEEDED(hr))hr=create(device,bytecode->GetBufferPointer(),bytecode->GetBufferSize(),nullptr,&correctedShader);
        if(SUCCEEDED(hr)&&correctedShader){
            Microsoft::WRL::ComPtr<ID3DBlob> decodedBytecode;
            if(SUCCEEDED(Compile(pqProfile,&decodedBytecode,true)))
                create(device,decodedBytecode->GetBufferPointer(),decodedBytecode->GetBufferSize(),nullptr,&decodedShader);
            decodeAvailable.store(decodedShader!=nullptr,std::memory_order_release);
            shader->AddRef();
            nativeShader.store(shader,std::memory_order_release);
            if(log)log("HDR game UI: matched native Slate compositor and prepared calibrated shader");
        }else if(log)log("HDR game UI: calibrated shader unavailable (0x%08lX)",static_cast<unsigned long>(hr));
    }
    ReleaseSRWLockExclusive(&createLock);
}

inline bool BindCorrected(ID3D11DeviceContext* context,ID3D11PixelShader* shader,UINT classCount,SetFn set){
    if(!inputsLogged.load(std::memory_order_relaxed)){
        const auto* native=nativeShader.load(std::memory_order_acquire);
        inputContext=shader&&shader==native&&classCount==0?context:nullptr;
    }
    if(classCount||!shader||!transportActive.load(std::memory_order_relaxed)||
       shader!=nativeShader.load(std::memory_order_acquire)||!runtime::Get().hdrCorrectUiColors.load(std::memory_order_relaxed))return false;
    AcquireSRWLockShared(&createLock);
    const bool ready=correctedShader&&configured.load(std::memory_order_relaxed);
    if(ready){
        set(context,decodedShader&&decodeEnabled.load(std::memory_order_relaxed)?decodedShader:correctedShader,nullptr,0);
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
    const bool isComposite=bound&&(bound.Get()==correctedShader||bound.Get()==decodedShader||bound.Get()==nativeShader.load(std::memory_order_relaxed));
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

inline void Shutdown(LogFn log){
    const bool requested=configured.exchange(false,std::memory_order_acq_rel);
    transportActive.store(false,std::memory_order_release);
    AcquireSRWLockExclusive(&createLock);
    if(log&&requested)log("HDR game UI: prepared=%d bound=%d",
        correctedShader?1:0,used.load(std::memory_order_relaxed)?1:0);
    if(auto* shader=nativeShader.exchange(nullptr))shader->Release();
    if(correctedShader){correctedShader->Release();correctedShader=nullptr;}
    if(decodedShader){decodedShader->Release();decodedShader=nullptr;}
    decodeAvailable.store(false,std::memory_order_relaxed);
    decodeEnabled.store(false,std::memory_order_relaxed);
    inputContext=nullptr;
    ReleaseSRWLockExclusive(&createLock);
}
}
