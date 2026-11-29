#include "ConfigStore.h"
#include "RuntimeSettings.h"
#include <windows.h>
#include <cstdio>
#include <cwchar>
#include <map>
#include <string>
struct CaseLess {bool operator()(const std::wstring& a,const std::wstring& b)const{return _wcsicmp(a.c_str(),b.c_str())<0;}};
using Section=std::map<std::wstring,std::wstring,CaseLess>;
using Ini=std::map<std::wstring,Section,CaseLess>;
Ini ReadIni(const wchar_t* path){
    wchar_t sections[8192]{},entries[16384]{};
    Ini result;
    if(!GetPrivateProfileSectionNamesW(sections,8192,path))return result;
    for(const wchar_t* section=sections;*section;section+=std::wcslen(section)+1){
        GetPrivateProfileSectionW(section,entries,16384,path);
        auto& values=result[section];
        for(const wchar_t* item=entries;*item;item+=std::wcslen(item)+1){
            const wchar_t* equals=std::wcschr(item,L'=');
            if(equals)values.emplace(std::wstring(item,equals),equals+1);
        }
    }
    return result;
}
int main(int argc,char** argv){
    unsigned failed=0;
    auto check=[&](bool value,const char* label){if(!value){++failed;std::printf("FAIL %s\n",label);}};
    if(argc!=2)return 1;
    wchar_t source[32768]{};
    if(!MultiByteToWideChar(CP_UTF8,0,argv[1],-1,source,32768))return 1;
    const auto shipped=ReadIni(source);check(shipped.size()==13&&shipped.count(L"PostProcess")==1&&shipped.count(L"RenderQuality")==1&&shipped.count(L"HDR")==1,"shipped profile includes the Native postprocess section");
    wchar_t directory[MAX_PATH]{},path[MAX_PATH]{};
    if(!GetTempPathW(MAX_PATH,directory)||!GetTempFileNameW(directory,L"DGP",0,path))return 1;
    if(!DeleteFileW(path))return 1; // only this test's empty file, to exercise missing-INI generation
    dg::config::Store generated;generated.SetPath(path);
    check(generated.Load(),"missing INI generated from compiled defaults");
    check(!generated.horseAirSummonEnabled&&!dg::runtime::Get().horseAirSummonEnabled.load(),"air summon is opt-in for new and existing profiles");
    check(generated.coreLevelDisplayFixEnabled&&dg::runtime::Get().coreLevelDisplayFixEnabled.load(),"core UI repair defaults ON in store and runtime");
    check(!generated.temporalAA.enabled&&generated.temporalAA.frameWeight==.08f&&generated.temporalAA.sharpen==1,
        "TAA customization defaults OFF with editable trial values, preserving native output");
    check(generated.temporalAA.motionBlurAmount==-1&&generated.temporalAA.colorFringeAmount==-1,
        "new image filters default OFF in existing and generated configurations");
    for(size_t i=0;i<dg::postprocess::Count;++i)check(generated.postProcess[i]==-1,"new postprocess entries default Native");
    check(dg::runtime::Get().postProcessMask.load()==0,"Native catalog has no active per-frame work");
    for(float v:generated.renderQuality)check(v==-1,"restart rendering choices default Native");
    check(generated.hdrOutput.mode==-1&&generated.hdrOutput.uiBrightness==-1&&
        generated.hdrOutput.uiComposition==-1&&generated.hdrOutput.correctUiColors,
        "HDR defaults to Native with calibration ready when an HDR profile is selected");
    check(generated.updaterAutoCheck,"approved defaults check the selected update channel at startup");
    check(generated.tps3DAimEnabled&&dg::runtime::Get().tps3DAimEnabled.load(),"missing option enables 3D aiming by default");
    check(generated.molochBossCrashFixEnabled&&dg::runtime::Get().molochBossCrashFixEnabled.load(),"captured subtitle crash guard defaults ON in store and runtime");
    check(generated.tpsLensFocusEnabled&&dg::runtime::Get().tpsLensFocusEnabled.load(),"TPS lens experiment defaults ON in store and runtime");
    check(!generated.nativeBlur.disabled&&!generated.tpsBlur.disabled&&generated.nativeBlur.custom&&generated.tpsBlur.custom&&
        dg::runtime::Get().nativeBlur.Get().custom&&!dg::runtime::Get().tpsBlur.Get().disabled,
        "approved custom blur controls reach both view profiles");
    check(generated.mountedJumpEnabled&&generated.mountedHolstersEnabled&&generated.bonusMountSkinsEnabled,"approved horse defaults enabled");
    check(!generated.progressionSkinsEnabled&&!generated.leviathanVisualEnabled&&generated.leviathanVisualMode==0,"progression/Leviathan remain native");
    check(generated.weaponSheathingEnabled&&!generated.sheathNeverEnabled&&!generated.sheathWarNeverEnabled&&generated.sheathDelaySeconds==10&&generated.sheathWarDelaySeconds==10,"approved automatic sheathing and delays");
    check(generated.heavyLandingRecoveryEnabled&&generated.recoveryDashTailEnabled&&generated.recoveryChestTailEnabled,"approved experimental recoveries enabled");
    check(generated.tpsAimAssistEnabled&&generated.tpsAimAssistGlobal==50&&generated.mouseReticleHideMode==1&&generated.thirdPersonCoopFovDegrees==80&&generated.interactionHudScale==.5f,"approved aim, reticle, FOV and HUD defaults");
    check(!generated.ultimateDecreaseEnabled&&!generated.finiteStandardAmmoEnabled&&!generated.grappleRangeEnabled&&!generated.reduceHotstreakEnabled&&!generated.potionRechargeEnabled&&!generated.unlimitedGlideEnabled&&!generated.unlimitedHorseSprintEnabled,"approved optional gameplay modifiers remain off");
    check(generated.hotstreakChargeMultiplier==1&&generated.wrathChargeMultiplier==1&&generated.ultimateChargeMultiplier==1&&generated.ultimateDurationMultiplier==1&&generated.synergyChargeMultiplier==1&&generated.grappleRangeMultiplier==1&&generated.ammoConsumptionDivisor==1&&generated.hotstreakDecreaseDivisor==1&&generated.potionRechargeMultiplier==1,"all nine chosen gains, rates and divisors are neutral");
    check(generated.pistolRightModel==0&&generated.pistolLeftModel==0&&generated.strifeBladeVisibility==0&&generated.warArmAppearance==0,"models stay native after a full reset");
    for(const auto& slots:generated.wrathSlots)for(const auto value:slots)check(value==0,"all power slots stay native");
    check(generated.sheathKeyboardKey=='L'&&generated.sheathPadButtonA==256&&generated.sheathPadButtonB==64&&generated.aimPadButtonA==0x0002&&generated.aimPadButtonB==0,"approved sheathing chord and D-pad down manual aim shortcut");
    check(generated.hotkeys[0]==dg::config::Action::RefillAllGauges&&generated.hotkeys[1]==dg::config::Action::RefillAmmo&&generated.hotkeys[2]==dg::config::Action::RefillHotstreak&&generated.hotkeys[3]==dg::config::Action::RefillPotions&&generated.hotkeys[11]==dg::config::Action::ToggleHUD,"F1-F4 and F12 match approval");
    for(unsigned i=4;i<11;++i)check(generated.hotkeys[i]==dg::config::Action::None,"F5-F11 unbound");
    for(const auto key:generated.cameraKeys)check(key==0,"native camera shortcuts unbound");
    const auto actual=ReadIni(path);
    size_t keys=0;
    check(actual.size()==shipped.size(),"generated and shipped sections match");
    for(const auto& [section,values]:shipped){
        const auto sectionIt=actual.find(section);
        check(sectionIt!=actual.end(),"compiled defaults retain section");
        if(sectionIt==actual.end())continue;
        check(values.size()==sectionIt->second.size(),"compiled/shipped key counts match");
        for(const auto& [key,value]:values){
            ++keys;const auto item=sectionIt->second.find(key);
            const bool same=item!=sectionIt->second.end()&&_wcsicmp(item->second.c_str(),value.c_str())==0;
            if(!same)std::wprintf(L"Mismatch [%ls] %ls expected=%ls\n",section.c_str(),key.c_str(),value.c_str());
            check(same,"compiled default matches actual shipped INI");
        }
    }
    check(keys>100,"complete profile parity checked");
    auto& rt=dg::runtime::Get();
    check(rt.reduceAmmoEnabled.load()&&!rt.unlimitedAmmoEnabled.load(),"runtime receives requested ammo defaults");
    check(rt.wrathChargeMultiplier.load()==1&&rt.ultimateChargeMultiplier.load()==1&&rt.synergyChargeMultiplier.load()==1,"approved resource gains are neutral");
    check(rt.tpsUltimateDistanceMultiplier.load()==0.30f&&rt.tpsUltimateHeightOffset.load()==80,"runtime receives Ultimate camera defaults");
    check(rt.tpsHorseDistanceMultiplier.load()==0.25f&&rt.tpsHorseHeightOffset.load()==40,"runtime receives user-chosen Horse camera defaults");
    WritePrivateProfileStringW(L"Updater",L"AutoCheckUpdates",L"0",path);
    WritePrivateProfileStringW(L"Features",L"NativeCustomDOF",L"0",path);
    WritePrivateProfileStringW(L"Features",L"MountedJump",L"0",path);
    WritePrivateProfileStringW(L"Features",L"WeaponSheathing",L"0",path);
    WritePrivateProfileStringW(L"Overlay",L"MenuKey",L"VK_C0",path);
    WritePrivateProfileStringW(L"Updater",L"Beta",L"0",path);
    WritePrivateProfileStringW(L"Updater",L"AutoCheckUpdates",L"0",path);
    WritePrivateProfileStringW(L"Features",L"ReduceAmmoConsumption",L"0",path);
    WritePrivateProfileStringW(L"Features",L"TPSLensFocus",L"0",path);
    WritePrivateProfileStringW(L"Features",L"DisableNativeDOF",L"1",path);
    WritePrivateProfileStringW(L"Features",L"TPSCustomDOF",L"1",path);
    WritePrivateProfileStringW(L"Values",L"TPSDOFDistanceMeters",L"17.250",path);
    WritePrivateProfileStringW(L"Values",L"TPSDOFAmount",L"1.125",path);
    WritePrivateProfileStringW(L"Values",L"TPSUltimateDistanceMultiplier",L"0.900",path);
    WritePrivateProfileStringW(L"Values",L"TPSUltimateHeightOffset",L"123.000",path);
    WritePrivateProfileStringW(L"Values",L"WrathChargeMultiplier",L"2.000",path);
    WritePrivateProfileStringW(L"Hotkeys",L"F9",L"FOV",path);
    dg::config::Store personal;personal.SetPath(path);check(personal.Load(),"explicit older personal profile loads");
    check(!personal.mountedJumpEnabled&&!personal.weaponSheathingEnabled,"explicit personal OFF survives approved ON defaults");
    check(personal.menuKey==0xC0&&!personal.updaterBeta&&!personal.reduceAmmoEnabled,"explicit older toggles/menu retained");
    check(!personal.updaterAutoCheck&&!personal.updaterBeta,"explicit auto-check OFF loads independently of the selected stable channel");
    check(personal.tpsUltimateDistanceMultiplier==0.9f&&personal.tpsUltimateHeightOffset==123&&personal.wrathChargeMultiplier==2,"explicit personal values retained");
    check(personal.hotkeys[8]==dg::config::Action::FOV,"explicit older hotkey retained");
    check(!personal.tpsLensFocusEnabled&&!rt.tpsLensFocusEnabled.load(),"explicit lens OFF survives load and runtime publication");
    check(personal.nativeBlur.disabled&&!personal.tpsBlur.disabled&&personal.tpsBlur.custom&&!personal.nativeBlur.custom&&
        rt.nativeBlur.Get().disabled&&rt.tpsBlur.Get().custom&&rt.tpsBlur.Get().distanceMeters==17.25f&&rt.tpsBlur.Get().amount==1.125f,
        "separate native suppression and TPS numeric controls reach the runtime independently");
    personal.cameraKeys={VK_UP,VK_DOWN,VK_PRIOR,VK_NEXT,VK_HOME,VK_END,VK_LEFT,VK_RIGHT};
    const auto originalBindings=personal.cameraKeys;
    for(size_t i=0;i<personal.cameraKeys.size();++i){
        personal.cameraKeys=originalBindings;personal.cameraKeys[i]=0;
        check(personal.SaveNow(),"cleared camera binding saves");
        dg::config::Store cleared;cleared.SetPath(path);
        check(cleared.Load(),"cleared camera binding reloads");
        auto expected=originalBindings;expected[i]=0;
        check(cleared.cameraKeys==expected,"each explicit None, including Zoom In, stays unbound without changing other bindings");
    }
    personal.cameraKeys=originalBindings;
    check(generated.menuKey==VK_INSERT,"Insert is the authoritative menu default");
    personal.tps3DAimEnabled=false;personal.tpsAimPitchOffsetDegrees=17.5f;check(personal.SaveNow(),"simple aim option and independent shot angle save");
    dg::config::Store reloaded;reloaded.SetPath(path);check(reloaded.Load()&&!reloaded.tps3DAimEnabled&&!rt.tps3DAimEnabled.load()&&reloaded.tpsAimPitchOffsetDegrees==17.5f&&rt.tpsAimPitchOffsetDegrees.load()==17.5f,"explicit simple aim and manual shot angle survive reload and runtime publication");
    check(!reloaded.updaterAutoCheck&&!reloaded.updaterBeta,"explicit auto-check OFF and stable channel survive save and reload");
    check(reloaded.nativeBlur.disabled&&reloaded.tpsBlur.custom&&reloaded.tpsBlur.distanceMeters==17.25f&&reloaded.tpsBlur.amount==1.125f&&
        !reloaded.nativeBlur.custom&&!reloaded.tpsBlur.disabled,
        "both view profiles survive save/reload independently of lens focus and bindings");
    personal.tpsMousePrimaryButton=VK_XBUTTON1;personal.tpsMouseSecondaryButton=VK_MBUTTON;
    personal.tpsFirePrimaryMask=0x4000;personal.tpsFireSecondaryMask=0x8000;
    personal.tpsWheelPadMask=0x0020;personal.tpsGrenadeButtonMask=0x0040;
    personal.horsePadButtonA=0x0001;personal.horsePadButtonB=0x0002;
    personal.Save();
    check(rt.tpsMousePrimaryButton.load()==VK_XBUTTON1&&rt.tpsMouseSecondaryButton.load()==VK_MBUTTON,
        "native callbacks receive rebound mouse controls");
    check(rt.tpsFirePrimaryMask.load()==0x4000&&rt.tpsFireSecondaryMask.load()==0x8000&&
        rt.tpsWheelPadMask.load()==0x0020&&rt.tpsGrenadeButtonMask.load()==0x0040&&
        rt.horsePadButtonA.load()==0x0001&&rt.horsePadButtonB.load()==0x0002,
        "native callbacks receive all rebound controller controls");
    personal.ResetTpsCameraValues();
    check(personal.nativeBlur.disabled&&personal.tpsBlur.custom&&personal.tpsBlur.distanceMeters==17.25f,"TPS geometry reset preserves separate rendering preferences");
    check(personal.tpsLensFocusEnabled&&rt.tpsLensFocusEnabled.load(),"TPS camera reset restores the lens option default");
    check(personal.tpsUltimateDistanceMultiplier==0.30f&&personal.tpsUltimateHeightOffset==80,"camera reset uses requested Ultimate defaults");
    personal.ResetDefaults(false);check(personal.SaveNow(),"full compiled defaults reset saves");
    check(personal.updaterAutoCheck,"full defaults reset restores startup update checks");
    check(!personal.nativeBlur.disabled&&personal.nativeBlur.custom&&personal.tpsBlur.custom&&!rt.nativeBlur.Get().disabled&&rt.tpsBlur.Get().custom&&
        personal.tpsBlur.distanceMeters==250.0f&&personal.nativeBlur.distanceMeters==10.0f&&personal.nativeBlur.amount==0.5f&&personal.tpsBlur.amount==0.5f,
        "full defaults restore both approved custom view profiles");
    const auto reset=ReadIni(path);
    for(const auto& [section,values]:shipped){
        const auto sectionIt=reset.find(section);check(sectionIt!=reset.end(),"reset section retained");
        if(sectionIt==reset.end())continue;
        for(const auto& [key,value]:values){const auto item=sectionIt->second.find(key);
            check(item!=sectionIt->second.end()&&_wcsicmp(item->second.c_str(),value.c_str())==0,"reset reproduces shipped user defaults");}
    }
    WritePrivateProfileStringW(L"Values",L"NativeDOFDistanceMeters",L"-2",path);
    WritePrivateProfileStringW(L"Values",L"TPSDOFDistanceMeters",L"9999",path);
    WritePrivateProfileStringW(L"Values",L"NativeDOFAmount",L"nan",path);
    WritePrivateProfileStringW(L"Values",L"TPSDOFAmount",L"9",path);
    dg::config::Store bounded;bounded.SetPath(path);check(bounded.Load(),"out-of-range blur profile loads safely");
    check(bounded.nativeBlur.distanceMeters==0&&bounded.tpsBlur.distanceMeters==dg::camera_blur::MaxDistanceMeters&&bounded.nativeBlur.amount==0.5f&&bounded.tpsBlur.amount==5,
        "distance and amount reject NaN and clamp each independent view to its documented bounds");
    bounded.nativeBlur.distanceMeters=1250.5f;bounded.tpsBlur.distanceMeters=5000.0f;
    check(bounded.SaveNow(),"long native and TPS distances save");
    dg::config::Store longDistance;longDistance.SetPath(path);
    check(longDistance.Load()&&longDistance.nativeBlur.distanceMeters==1250.5f&&longDistance.tpsBlur.distanceMeters==5000.0f&&
        rt.nativeBlur.Get().distanceMeters==1250.5f&&rt.tpsBlur.Get().distanceMeters==5000.0f,
        "distances beyond one kilometre survive save/reload and reach both runtime profiles");
    check(generated.effectAppearances[0]==0,"old and missing profiles keep native Caltrops appearance");
    for(unsigned family=0;family<dg::effect_appearance::FamilyCount;++family){
        check(generated.effectAppearances[family]==0,"each new appearance defaults to Native");
        longDistance.effectAppearances[family]=1;
    }
    check(longDistance.SaveNow(),"all appearance families save together");
    dg::config::Store allEffects;allEffects.SetPath(path);check(allEffects.Load(),"all appearance families reload");
    for(unsigned family=0;family<dg::effect_appearance::FamilyCount;++family)
        check(allEffects.effectAppearances[family]==1&&rt.effectAppearances[family].load()==1,"every independent appearance reaches runtime");
    longDistance.effectAppearances[0]=4;check(longDistance.SaveNow(),"Caltrops appearance saves independently");
    dg::config::Store appearance;appearance.SetPath(path);
    check(appearance.Load()&&appearance.effectAppearances[0]==4&&rt.effectAppearances[0].load()==4,"selected visual survives reload and reaches runtime");
    const auto dashSurface=unsigned(dg::effect_appearance::Family::DashSurface);
    const auto legacyStrife=unsigned(dg::effect_appearance::Family::OtherStrifeFx);
    check(generated.effectAppearances[dashSurface]==0,"new shared dash surface option defaults Native");
    appearance.effectAppearances[dashSurface]=7;appearance.effectAppearances[legacyStrife]=1;
    check(appearance.SaveNow(),"water selection and old hide setting save independently");
    dg::config::Store surfaceReload;surfaceReload.SetPath(path);
    check(surfaceReload.Load()&&surfaceReload.effectAppearances[dashSurface]==7&&surfaceReload.effectAppearances[legacyStrife]==1&&rt.effectAppearances[dashSurface].load()==7,"new surface selection survives reload without changing the old hide request");
    WritePrivateProfileStringW(L"Values",L"DashSurfaceAppearance",nullptr,path);
    check(surfaceReload.Load()&&surfaceReload.effectAppearances[dashSurface]==0&&surfaceReload.effectAppearances[legacyStrife]==1,"old INI gains Native surface default and preserves its broad hide");
    WritePrivateProfileStringW(L"Values",L"CaltropsAppearance",L"99",path);
    check(appearance.Load()&&appearance.effectAppearances[0]==0&&rt.effectAppearances[0].load()==0,"unsupported appearance safely restores Native");
    for(unsigned hero=0;hero<2;++hero){
        check(generated.shieldTransforms[hero].size==1&&generated.leviathanTransforms[hero].size==1&&generated.shieldTransforms[hero].z==0,"missing transform profiles preserve native defaults");
        appearance.shieldTransforms[hero]={float(hero+2),10.f*hero,-20.f*hero,30.f*hero};
        appearance.leviathanTransforms[hero]={.5f+float(hero),-10.f*hero,20.f*hero,-30.f*hero};
    }
    check(appearance.SaveNow(),"independent hero/effect profiles save");
    dg::config::Store transforms;transforms.SetPath(path);check(transforms.Load(),"transform profiles reload");
    for(unsigned hero=0;hero<2;++hero){
        check(transforms.shieldTransforms[hero].size==float(hero+2)&&transforms.leviathanTransforms[hero].size==.5f+float(hero)&&
              rt.shieldTransforms[hero].Load().z==30.f*hero&&rt.leviathanTransforms[hero].Load().z==-30.f*hero,"profiles remain independent and reach the runtime");
    }
    WritePrivateProfileStringW(L"Values",L"ShieldStrifeSize",L"nan",path);WritePrivateProfileStringW(L"Values",L"LeviathanWarZ",L"9999",path);
    check(transforms.Load()&&transforms.shieldTransforms[0].size==1&&transforms.leviathanTransforms[1].z==500,"invalid manual profile values fall back or clamp safely");
    WritePrivateProfileStringW(L"Features",L"MolochBossCrashFix",nullptr,path);
    WritePrivateProfileStringW(L"Features",L"RenderCrashGuard",L"0",path);
    dg::config::Store renamed;renamed.SetPath(path);
    check(renamed.Load()&&!renamed.molochBossCrashFixEnabled,"legacy explicit OFF migrates without overriding a personal choice");
    check(renamed.SaveNow()&&GetPrivateProfileIntW(L"Features",L"MolochBossCrashFix",-1,path)==0&&
        GetPrivateProfileIntW(L"Features",L"RenderCrashGuard",-1,path)==UINT(-1),"new crash-fix key saves before retiring the old key");
    WritePrivateProfileStringW(L"Features",L"RenderCrashGuard",L"0",path);
    WritePrivateProfileStringW(L"Features",L"MolochBossCrashFix",L"1",path);
    check(renamed.Load()&&renamed.molochBossCrashFixEnabled,"new key wins if both names exist");
    WritePrivateProfileStringW(L"Features",L"MolochBossCrashFix",nullptr,path);
    WritePrivateProfileStringW(L"Features",L"RenderCrashGuard",nullptr,path);
    check(renamed.Load()&&renamed.molochBossCrashFixEnabled&&dg::runtime::Get().molochBossCrashFixEnabled.load(),"missing crash-fix keys default ON in ASI store and runtime");
    WritePrivateProfileStringW(L"Features",L"AirDashRework",nullptr,path);
    check(renamed.Load()&&renamed.airDashReworkEnabled&&dg::runtime::Get().airDashReworkEnabled.load(),"existing INI defaults the new air dash checkbox to ON");
    renamed.airDashReworkEnabled=false;
    check(renamed.SaveNow()&&renamed.Load()&&!renamed.airDashReworkEnabled&&!dg::runtime::Get().airDashReworkEnabled.load(),"air dash OFF persists and reaches gameplay");
    WritePrivateProfileStringW(L"Features",L"CustomizeTemporalAA",L"1",path);
    WritePrivateProfileStringW(L"Values",L"TemporalAAFrameWeight",L"nan",path);
    WritePrivateProfileStringW(L"Values",L"TonemapperSharpen",L"99",path);
    check(renamed.Load()&&renamed.temporalAA.enabled&&renamed.temporalAA.frameWeight==.08f&&renamed.temporalAA.sharpen==10,
        "TAA reads reject NaN and bound sharpness");
    renamed.temporalAA={true,.125f,.5f};
    check(renamed.SaveNow()&&renamed.Load()&&renamed.temporalAA.enabled&&renamed.temporalAA.frameWeight==.125f&&renamed.temporalAA.sharpen==.5f,
        "TAA customization round-trips without a runtime gameplay setting");
    renamed.ResetDefaults(false);
    check(!renamed.temporalAA.enabled&&renamed.temporalAA.frameWeight==.08f&&renamed.temporalAA.sharpen==1,
        "factory defaults restore native TAA ownership");
    renamed.temporalAA.motionBlurAmount=.35f;renamed.temporalAA.colorFringeAmount=2.5f;
    check(renamed.SaveNow()&&renamed.Load()&&renamed.temporalAA.motionBlurAmount==.35f&&renamed.temporalAA.colorFringeAmount==2.5f&&!renamed.temporalAA.enabled,
        "adjustable image amounts persist without enabling TAA customization");
    renamed.temporalAA.motionBlurAmount=-1;
    check(renamed.SaveNow()&&renamed.Load()&&renamed.temporalAA.motionBlurAmount==-1&&renamed.temporalAA.colorFringeAmount==2.5f,
        "native mode and explicit amount remain independently configurable");
    // Existing profiles may contain only the two Disable* flags.
    WritePrivateProfileStringW(L"Values",L"MotionBlurAmount",nullptr,path);
    WritePrivateProfileStringW(L"Values",L"ColorFringeMax",nullptr,path);
    WritePrivateProfileStringW(L"Values",L"ColorFringeAmount",nullptr,path);
    WritePrivateProfileStringW(L"Features",L"DisableMotionBlur",L"1",path);
    WritePrivateProfileStringW(L"Features",L"DisableColorFringe",L"0",path);
    check(renamed.Load()&&renamed.temporalAA.motionBlurAmount==0&&renamed.temporalAA.colorFringeAmount==-1,
        "legacy disable flags migrate to zero/native without changing the selected effect");
    WritePrivateProfileStringW(L"Values",L"MotionBlurAmount",L"0.400",path);
    check(renamed.Load()&&renamed.temporalAA.motionBlurAmount==.4f,"explicit amount takes priority over a stale legacy flag");
    WritePrivateProfileStringW(L"Values",L"ColorFringeAmount",nullptr,path);
    WritePrivateProfileStringW(L"Values",L"ColorFringeMax",L"2.500",path);
    check(renamed.Load()&&renamed.temporalAA.colorFringeAmount==2.5f&&dg::runtime::Get().chromaticIntensity.load()==2.5f,
        "old V1.174 maximum migrates to actual intensity and is published atomically");
    WritePrivateProfileStringW(L"Values",L"ColorFringeAmount",L"0.750",path);
    check(renamed.Load()&&renamed.temporalAA.colorFringeAmount==.75f&&dg::runtime::Get().chromaticIntensity.load()==.75f,
        "new intensity key wins over old cap without a delayed refresh");
    WritePrivateProfileStringW(L"Values",L"ColorFringeAmount",L"-1",path);
    check(renamed.Load()&&renamed.temporalAA.colorFringeAmount==-1&&dg::runtime::Get().chromaticIntensity.load()==-1,
        "explicit Native overrides an old positive cap");
    renamed.temporalAA.motionBlurAmount=0;renamed.temporalAA.colorFringeAmount=0;
    check(renamed.SaveNow()&&GetPrivateProfileIntW(L"Features",L"DisableMotionBlur",-1,path)==1&&GetPrivateProfileIntW(L"Features",L"DisableColorFringe",-1,path)==1,
        "zero keeps old binaries' disable flags compatible for rollback");
    renamed.ResetDefaults(false);
    check(renamed.temporalAA.motionBlurAmount==-1&&renamed.temporalAA.colorFringeAmount==-1,"factory reset returns both effects to native");
    renamed.postProcess[0]=2.5f;renamed.postProcess[4]=0;
    check(renamed.SaveNow()&&renamed.Load()&&renamed.postProcess[0]==2.5f&&renamed.postProcess[4]==0,
        "postprocess custom and zero values persist independently");
    check((dg::runtime::Get().postProcessMask.load()&0x11)==0x11&&dg::runtime::Get().postProcess[0].load()==2.5f,
        "postprocess snapshot publishes exact active values without a timer");
    renamed.postProcess[0]=-1;renamed.postProcess[4]=-1;
    check(renamed.SaveNow()&&renamed.Load()&&dg::runtime::Get().postProcessMask.load()==0,"Native restores the inactive fast path");
    renamed.renderQuality[0]=16;renamed.renderQuality[1]=75;renamed.renderQuality[6]=0;
    check(renamed.SaveNow()&&renamed.Load()&&renamed.renderQuality[0]==16&&renamed.renderQuality[1]==75&&renamed.renderQuality[6]==0,
        "rendering preferences preserve custom, fractional-domain and off values");
    check(dg::runtime::Get().renderResolution.load()==75&&dg::runtime::Get().renderReflections.load()==0,
        "internal resolution and zero SSR publish live values after reload");
    renamed.renderQuality=dg::render_quality::NativeValues();
    check(renamed.SaveNow()&&renamed.Load()&&renamed.renderQuality==dg::render_quality::NativeValues(),"Native rendering preference roundtrip");
    WritePrivateProfileStringW(L"HDR",L"OutputMode",L"1",path);
    WritePrivateProfileStringW(L"HDR",L"UIBrightness",L"1.25",path);
    WritePrivateProfileStringW(L"HDR",L"UIComposition",L"0",path);
    WritePrivateProfileStringW(L"HDR",L"BackBuffer",L"2",path);
    WritePrivateProfileStringW(L"HDR",L"DXGISignaling",L"0",path);
    WritePrivateProfileStringW(L"HDR",L"CustomMetadata",L"1",path);
    WritePrivateProfileStringW(L"HDR",L"PeakNits",L"800",path);
    check(renamed.Load()&&renamed.hdrOutput.mode==1&&renamed.hdrOutput.buffer==2&&
        renamed.hdrOutput.uiBrightness==1.25f&&renamed.hdrOutput.uiComposition==0&&!renamed.hdrOutput.dxgiSignaling&&
        renamed.hdrOutput.customMetadata&&renamed.hdrOutput.peakNits==800,
        "HDR10 INI restores interface, profile, buffer and metadata");
    check(dg::runtime::Get().hdrUiBrightness.load()==1.25f,"HDR interface level publishes to the render thread");
    renamed.showStrifeStowedBlades=true;
    check(renamed.SaveNow()&&renamed.Load()&&renamed.hdrOutput.mode==1&&renamed.hdrOutput.uiBrightness==1.25f&&
        renamed.hdrOutput.uiComposition==0&&renamed.hdrOutput.buffer==2&&renamed.hdrOutput.customMetadata&&renamed.hdrOutput.peakNits==800,
        "HDR10 preferences survive a full save and load");
    check(renamed.showStrifeStowedBlades&&dg::runtime::Get().showStrifeStowedBlades.load(),
        "stowed blade setting still roundtrips into runtime");
    renamed.hdrOutput.correctUiColors=false;
    check(renamed.SaveNow()&&renamed.Load()&&!renamed.hdrOutput.correctUiColors&&
        !dg::runtime::Get().hdrCorrectUiColors.load(),"game UI calibration opt-out persists live");
    renamed.hdrOutput.mode=-1;
    check(renamed.SaveNow()&&renamed.Load()&&dg::runtime::Get().hdrUiBrightness.load()==1.25f,
        "a pending Native profile leaves the live brightness of an already launched HDR session alone");
    renamed.hdrOutput={};check(renamed.SaveNow()&&renamed.Load()&&renamed.hdrOutput.mode==-1&&renamed.hdrOutput.uiBrightness==-1,"HDR Native roundtrip");
    renamed.coreLevelDisplayFixEnabled=false;
    check(renamed.SaveNow()&&renamed.Load()&&!renamed.coreLevelDisplayFixEnabled&&!dg::runtime::Get().coreLevelDisplayFixEnabled.load(),"core UI repair OFF persists and reaches runtime");
    renamed.horseAirSummonEnabled=true;
    check(renamed.SaveNow()&&renamed.Load()&&renamed.horseAirSummonEnabled&&dg::runtime::Get().horseAirSummonEnabled.load(),"air summon ON persists independently of the existing area mode");
    renamed.ResetDefaults(false);
    check(!renamed.horseAirSummonEnabled&&renamed.horseAreaMode==2,"reset restores native airborne summon and approved zone default");
    WritePrivateProfileStringW(nullptr,nullptr,nullptr,path);DeleteFileW(path);
    std::printf("User defaults: %zu keys checked, %u failures\n",keys,failed);return failed?1:0;
}
