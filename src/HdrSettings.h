#pragma once
#include <algorithm>
#include <cmath>
namespace dg::hdr {
inline constexpr float UiWhiteNits=160.f;
inline constexpr float DefaultUiWhiteNits=400.f;
inline constexpr float MaxUiWhiteNits=2000.f;
inline constexpr float DefaultUiGain=DefaultUiWhiteNits/UiWhiteNits;
inline constexpr float MaxUiGain=MaxUiWhiteNits/UiWhiteNits;
inline constexpr float MinimumUiGain=1.f/UiWhiteNits;
// -1 Native, 0 SDR, 1/2 HDR10 1000/2000 nits, 3/4 scRGB 1000/2000 nits.
struct Settings {
    int mode=-1;
    float uiBrightness=-1;
    int buffer=0;
    bool dxgiSignaling=true,customMetadata=false;
    float peakNits=1000,minNits=.001f,maxCLL=1000,maxFALL=400;
    int uiComposition=-1;
    bool correctUiColors=true;
    float sceneExposure=0,scenePeak=0,sceneGray=18,sceneBlack=0;
};
inline constexpr bool PQ(int mode){return mode==1||mode==2;}
// Buffer choices: match the profile, native, RGB10, or float16.
inline constexpr bool CompatibleBuffer(const Settings& s){
    return s.mode<=0||s.buffer<2||s.buffer==(PQ(s.mode)?2:3);
}
inline constexpr bool ManagedPq(const Settings& s){
    return PQ(s.mode)&&s.dxgiSignaling&&CompatibleBuffer(s);
}
inline constexpr bool ViewportFullscreen(bool requested,bool acceptedModHdr10){
    return requested&&!acceptedModHdr10;
}
inline constexpr int UiCompositionRequest(const Settings& s){
    if(s.uiComposition>=0)return s.uiComposition;
    return s.dxgiSignaling||s.uiBrightness>=0?1:-1;
}
inline constexpr int RequestedBuffer(const Settings& s){
    return s.buffer?s.buffer:PQ(s.mode)?2:3;
}
inline constexpr bool SameManagedSurface(const Settings& choice,const Settings& session){
    return choice.mode>0&&session.mode>0&&PQ(choice.mode)==PQ(session.mode)&&choice.dxgiSignaling&&
        session.dxgiSignaling&&CompatibleBuffer(choice)&&CompatibleBuffer(session)&&
        RequestedBuffer(choice)==RequestedBuffer(session);
}
inline constexpr bool NeedsRestart(const Settings& chosen,const Settings& session,bool liveAvailable){
    if(liveAvailable&&SameManagedSurface(chosen,session))return false;
    if(chosen.mode!=session.mode)return true;
    if(chosen.mode<=0)return false;
    if(RequestedBuffer(chosen)!=RequestedBuffer(session)||chosen.dxgiSignaling!=session.dxgiSignaling||
       UiCompositionRequest(chosen)!=UiCompositionRequest(session))return true;
    if(!PQ(chosen.mode)||!chosen.dxgiSignaling)return false;
    if(chosen.customMetadata!=session.customMetadata)return true;
    return chosen.customMetadata&&(chosen.peakNits!=session.peakNits||chosen.minNits!=session.minNits||
        chosen.maxCLL!=session.maxCLL||chosen.maxFALL!=session.maxFALL);
}
inline constexpr int OutputDevice(int mode){return mode>0?mode+2:0;}
inline constexpr int Gamut(int mode){return PQ(mode)?2:0;}
struct EngineProfile {
    int enabled=-1, outputDevice=-1, gamut=-1;

    constexpr bool Matches(int mode) const {
        return mode>0&&mode<=4&&enabled==1&&outputDevice==OutputDevice(mode)&&gamut==Gamut(mode);
    }
    constexpr int Mode() const{
        if(outputDevice<3||outputDevice>6)return -1;
        const int mode=outputDevice-2;
        return Matches(mode)?mode:-1;
    }
};
inline float Bound(float v,float low,float high,float fallback){return std::isfinite(v)?std::clamp(v,low,high):std::clamp(fallback,low,high);}
inline Settings Normalize(Settings s){
    if(s.mode < -1 || s.mode > 4)s.mode=-1;
    s.uiBrightness=std::isfinite(s.uiBrightness)&&s.uiBrightness>=0?std::clamp(s.uiBrightness,MinimumUiGain,MaxUiGain):s.mode>0?DefaultUiGain:-1.0f;
    if(s.buffer<0||s.buffer>3)s.buffer=0;
    if(s.uiComposition < -1 || s.uiComposition > 1)s.uiComposition=-1;
    s.peakNits=Bound(s.peakNits,80,10000,1000);
    s.minNits=Bound(s.minNits,0,20,.001f);
    s.maxCLL=Bound(s.maxCLL,1,10000,1000);
    s.maxFALL=Bound(s.maxFALL,1,s.maxCLL,400);
    s.sceneExposure=Bound(s.sceneExposure,-2,2,0);
    s.scenePeak=Bound(s.scenePeak,0,4000,0);
    s.sceneGray=Bound(s.sceneGray,4,50,18);
    s.sceneBlack=Bound(s.sceneBlack,0,2,0);
    return s;
}
}
