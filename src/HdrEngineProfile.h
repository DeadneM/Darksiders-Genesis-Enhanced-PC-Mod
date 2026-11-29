#pragma once
#include "BuildInfo.h"
#include "HdrSettings.h"
#include "NativeMemoryReader.h"
#include <MinHook.h>
#include <intrin.h>
#include <atomic>
#include <cstdio>

namespace dg::hdr {
// Retail UE 4.22 int registration stores the interface and its two shadow
// values (game +0 / render +4). Set uses the engine's own thread propagation.
namespace engine_profile {
using LogFn=void(*)(const char*);
using BootFn=void(*)();
using SetFn=void(*)(void*,const wchar_t*,unsigned);
inline constexpr uintptr_t OutputVar=0x39CB5B0, GamutVar=0x39CB440, EnabledVar=0x39CB5C8;
inline constexpr uintptr_t IntVtable=0x2822458, IntSetter=0x81E5F0;
inline constexpr unsigned SetByCode=0x08000000;
inline uintptr_t base=0;
inline BootFn original=nullptr;
inline LogFn logger=nullptr;
inline Settings startup{};
inline std::atomic_bool supported{false}, attempted{false}, applied{false}, pqReady{false};
inline volatile char* renderCapability=nullptr;
inline constexpr uintptr_t UiCompositeVar=0x3A29470, GameThreadId=0x3852AC0;

struct LiveChoice {
    int mode=-1,composition=-1;
    bool operator==(const LiveChoice&) const=default;
};
inline bool liveVerified=false;
inline std::atomic_bool liveSurfaceActive{false};
inline std::atomic<LiveChoice> requestedLive{LiveChoice{}},appliedLive{LiveChoice{}};
inline LiveChoice lastLiveAttempt{};
inline bool LiveReady(){
    return liveSurfaceActive.load(std::memory_order_acquire)&&liveVerified;
}
inline bool StageLive(const Settings& choice){
    if(!LiveReady()||!SameManagedSurface(choice,startup))return false;
    const LiveChoice request{choice.mode,UiCompositionRequest(choice)};
    if(requestedLive.load(std::memory_order_relaxed)==request)return false;
    requestedLive.store(request,std::memory_order_release);
    return true;
}

// Match both the D3D11 capability writer and its consumer in post-processing.
inline volatile char* FindRenderCapability() {
    constexpr unsigned char writer[]={0x88,0x05,0xA0,0x2F,0xCC,0x02};
    constexpr unsigned char reader[]={0x80,0x3D,0x94,0x1E,0xA8,0x02,0x00,0x74,0x0E};
    if(std::memcmp(reinterpret_cast<const void*>(base+0xD4E3EF),writer,sizeof(writer))||
       std::memcmp(reinterpret_cast<const void*>(base+0xF8F4FA),reader,sizeof(reader)))return nullptr;
    auto* address=reinterpret_cast<char*>(base+0x3A11395);
    MEMORY_BASIC_INFORMATION memory{};
    if(!VirtualQuery(address,&memory,sizeof(memory))||memory.State!=MEM_COMMIT||
       memory.AllocationBase!=reinterpret_cast<void*>(base)||memory.Type!=MEM_IMAGE||
       (memory.Protect!=PAGE_READWRITE&&memory.Protect!=PAGE_WRITECOPY))return nullptr;
    return address;
}

inline int ReadRenderCapability() {
    if(!supported.load(std::memory_order_acquire)||!renderCapability)return -1;
    const auto value=*renderCapability;
    return value==0||value==1?value:-1;
}

inline bool EnableRenderCapability() {
    if(ReadRenderCapability()<0)return false;
    _InterlockedCompareExchange8(renderCapability,1,0);
    return *renderCapability==1;
}

struct Variable {uintptr_t object=0, values=0;};

inline bool Resolve(uintptr_t slot, Variable& var) {
    native_objects::MemoryReader reader;
    uintptr_t vtable=0;
    return reader.Read(base,slot,var.object) && reader.Read(var.object,0,vtable) &&
        vtable==base+IntVtable && reader.Read(base,slot+8,var.values) && var.values==var.object+0x38;
}

inline EngineProfile Read(bool render) {
    EngineProfile profile{};
    if(!supported.load(std::memory_order_acquire))return profile;
    native_objects::MemoryReader reader;
    Variable output{}, gamut{}, enabled{};
    const size_t offset=render?4:0;
    if(Resolve(OutputVar,output))reader.Read(output.values,offset,profile.outputDevice);
    if(Resolve(GamutVar,gamut))reader.Read(gamut.values,offset,profile.gamut);
    if(Resolve(EnabledVar,enabled))reader.Read(enabled.values,offset,profile.enabled);
    return profile;
}

// The cooked Windows profile wins over both Engine.ini sections in this
// build. Use the same typed int setter and priority as native engine code.
inline void ApplyOnGameThread(bool startupBoundary=false) {
    if(!supported.load(std::memory_order_acquire) || startup.mode<0 || !CompatibleBuffer(startup) || attempted.load(std::memory_order_relaxed))return;
    const bool waitingForPq=ManagedPq(startup)&&!pqReady.load(std::memory_order_acquire);
    if(waitingForPq&&!startupBoundary)return;
    const int liveMode=requestedLive.load(std::memory_order_acquire).mode;
    const int mode=waitingForPq?0:liveMode>0?liveMode:startup.mode;
    native_objects::MemoryReader reader;
    Variable output{}, gamut{}, enabled{};
    if(!Resolve(OutputVar,output) || !Resolve(GamutVar,gamut) || !Resolve(EnabledVar,enabled))return;
    const auto before=Read(false);
    unsigned outputFlags=0,gamutFlags=0;
    const bool matchingStartup=before.enabled==(startup.mode>0?1:0);
    if(startupBoundary&&!matchingStartup)return;
    if(!waitingForPq&&attempted.exchange(true))return;
    const bool allowed=reader.Read(output.object,0x18,outputFlags) && reader.Read(gamut.object,0x18,gamutFlags) &&
        (outputFlags&0xFF000000)<=SetByCode && (gamutFlags&0xFF000000)<=SetByCode;
    if(matchingStartup&&allowed){
        const wchar_t deviceValue[]={wchar_t(L'0'+OutputDevice(mode)),0};
        const wchar_t gamutValue[]={wchar_t(L'0'+Gamut(mode)),0};
        const auto set=reinterpret_cast<SetFn>(base+IntSetter);
        set(reinterpret_cast<void*>(output.object),deviceValue,SetByCode);
        set(reinterpret_cast<void*>(gamut.object),gamutValue,SetByCode);
    }
    const auto after=Read(false);
    applied.store(after.Matches(mode),std::memory_order_release);
    if(logger){
        char line[256]{};
        sprintf_s(line,"HDR %s startup profile=%d written=%d engine enabled=%d output=%d gamut=%d previous=%d/%d waitingForPq=%d",
            build::Version,startup.mode,matchingStartup&&allowed?1:0,after.enabled,after.outputDevice,after.gamut,
            before.outputDevice,before.gamut,waitingForPq);
        logger(line);
    }
}

inline int ReadUiComposition(bool render){
    if(!liveVerified)return -1;
    Variable var{};
    int value=-1;
    native_objects::MemoryReader reader;
    if(Resolve(UiCompositeVar,var))reader.Read(var.values,render?4:0,value);
    return value;
}

inline void ApplyLiveOnGameThread(){
    if(!LiveReady())return;
    const auto wanted=requestedLive.load(std::memory_order_acquire);
    if(wanted.mode<=0||wanted==appliedLive.load(std::memory_order_relaxed))return;
    native_objects::MemoryReader reader;
    DWORD gameThread=0;
    if(!reader.Read(base,GameThreadId,gameThread)||!gameThread||gameThread!=GetCurrentThreadId())return;
    if(wanted==lastLiveAttempt)return;
    const auto engine=Read(false);
    const int currentMode=engine.Mode();
    if(currentMode<=0||PQ(currentMode)!=PQ(startup.mode))return;
    Variable device{},composition{};
    if(!Resolve(OutputVar,device)||!Resolve(UiCompositeVar,composition))return;
    const auto set=reinterpret_cast<SetFn>(base+IntSetter);
    const auto write=[&](const Variable& var,int value){
        unsigned flags=0;
        if(!reader.Read(var.object,0x18,flags)||(flags&0x0C)||(flags&0xFF000000)>SetByCode)return;
        const wchar_t text[]={wchar_t(L'0'+value),0};
        set(reinterpret_cast<void*>(var.object),text,SetByCode);
    };
    if(engine.outputDevice!=OutputDevice(wanted.mode))write(device,OutputDevice(wanted.mode));
    if(wanted.composition>=0&&ReadUiComposition(false)!=wanted.composition)
        write(composition,wanted.composition);
    const LiveChoice actual{Read(false).Mode(),ReadUiComposition(false)};
    lastLiveAttempt=wanted;
    appliedLive.store(actual,std::memory_order_release);
    if(logger){
        char line[160]{};
        sprintf_s(line,"HDR live game state: requested=%d/%d applied=%d/%d",
            wanted.mode,wanted.composition,actual.mode,actual.composition);
        logger(line);
    }
}

inline void SetPqReady(bool ready){
    pqReady.store(ready,std::memory_order_release);
    attempted.store(false,std::memory_order_release);
    ApplyOnGameThread(!ready);
}

inline void AfterStartupCVars() {
    original();
    ApplyOnGameThread(true);
}

inline void Initialize(Settings requested,bool exact,LogFn log) {
    if(!exact)return;
    base=reinterpret_cast<uintptr_t>(GetModuleHandleW(nullptr));
    logger=log;
    startup=Normalize(requested);
    constexpr unsigned char setter[]={0x48,0x89,0x6C,0x24,0x10,0x48,0x89,0x74,0x24,0x18,0x57,0x48,0x83,0xEC,0x20};
    if(!base || std::memcmp(reinterpret_cast<void*>(base+IntSetter),setter,sizeof(setter)) ||
        *reinterpret_cast<const uintptr_t*>(base+IntVtable+0x60)!=base+IntSetter)return;
    if(startup.mode>0&&startup.dxgiSignaling){
        renderCapability=FindRenderCapability();
        constexpr unsigned char gameThreadWrite[]={0xFF,0x15,0x65,0xE3,0x34,0x02,0x89,0x05,0x4F,0x16,0x60,0x03};
        constexpr unsigned char gameThreadRead[]={0xFF,0x15,0x7A,0x9F,0x2A,0x01,0x3B,0x05,0x64,0xD2,0x55,0x02};
        constexpr unsigned char uiObject[]={0x48,0x89,0x05,0x02,0x0A,0x86,0x03};
        constexpr unsigned char uiValue[]={0x48,0x89,0x05,0xEC,0x09,0x86,0x03};
        constexpr unsigned char uiConsumer[]={0x83,0x78,0x04,0,0x74,0x0E,0xE8,0xEA,0x27,0xE9,0xFF};
        liveVerified=renderCapability&&!std::memcmp(reinterpret_cast<void*>(base+0x251465),gameThreadWrite,sizeof(gameThreadWrite))&&
            !std::memcmp(reinterpret_cast<void*>(base+0x12F5850),gameThreadRead,sizeof(gameThreadRead))&&
            !std::memcmp(reinterpret_cast<void*>(base+0x1C8A67),uiObject,sizeof(uiObject))&&
            !std::memcmp(reinterpret_cast<void*>(base+0x1C8A85),uiValue,sizeof(uiValue))&&
            !std::memcmp(reinterpret_cast<void*>(base+0x146300B),uiConsumer,sizeof(uiConsumer));
    }
    supported.store(true,std::memory_order_release);
    if(startup.mode<0||!CompatibleBuffer(startup)||ManagedPq(startup))return;
    constexpr unsigned char boot[]={0x48,0x83,0xEC,0x58,0x48,0xC7,0x44,0x24,0x20,0xFE,0xFF,0xFF,0xFF,0x48,0x8D,0x4C,0x24,0x28};
    auto* entry=reinterpret_cast<void*>(base+0x8BB4A0);
    if(std::memcmp(entry,boot,sizeof(boot)))return;
    const auto result=MH_Initialize();
    if(result!=MH_OK&&result!=MH_ERROR_ALREADY_INITIALIZED)return;
    if(MH_CreateHook(entry,reinterpret_cast<void*>(&AfterStartupCVars),reinterpret_cast<void**>(&original))!=MH_OK)return;
    if(MH_EnableHook(entry)!=MH_OK){MH_RemoveHook(entry);original=nullptr;}
}
}
}
