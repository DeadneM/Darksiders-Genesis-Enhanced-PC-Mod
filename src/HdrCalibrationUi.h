#pragma once
#include "HdrSettings.h"
#include "OverlayLayout.h"

namespace dg::overlay::hdr_calibration {
// Reserve the first stop for the existing ScenePeak=0 sentinel. This keeps
// the whole 100..4000 range reachable with the mouse, keyboard or gamepad.
inline constexpr float PeakOffStop=99.f;

inline bool Slider(const char* label,const char* id,float& value,float low,float high,float original,
                   const char* format,const char* hint){
    ImGui::PushID(id);
    const auto& style=ImGui::GetStyle();
    const float gap=style.ItemSpacing.x;
    const float width=ImGui::GetContentRegionAvail().x;
    const float resetWidth=(std::min)(width,ImGui::CalcTextSize("Default").x+2*style.FramePadding.x);
    const float labelWidth=ImGui::CalcTextSize("Menu / HUD white").x;
    const float minSlider=ImGui::GetFontSize()*9.f;
    const bool inlineLabel=width>=labelWidth+minSlider+resetWidth+2*gap;
    const float start=ImGui::GetCursorPosX();
    if(inlineLabel)ImGui::AlignTextToFramePadding();
    layout::Label(label);
    if(ImGui::IsItemHovered(ImGuiHoveredFlags_DelayShort))ImGui::SetTooltip("%s",hint);
    if(inlineLabel)ImGui::SameLine(start+labelWidth+gap);
    const float room=ImGui::GetContentRegionAvail().x;
    const bool inlineReset=room>=minSlider+resetWidth+gap;
    ImGui::SetNextItemWidth((std::max)(1.f,inlineReset?room-resetWidth-gap:room));
    bool changed=ImGui::SliderFloat("##Value",&value,low,high,format,ImGuiSliderFlags_AlwaysClamp);
    if(ImGui::IsItemHovered(ImGuiHoveredFlags_DelayShort))
        ImGui::SetTooltip("%s\nCtrl+click to enter a value.",hint);
    if(inlineReset)ImGui::SameLine();
    if(ImGui::Button("Default",ImVec2(resetWidth,0))){value=original;changed=true;}
    ImGui::PopID();
    return changed;
}

inline bool DrawLevels(hdr::Settings& output,bool sceneReady,bool uiReady){
    ImGui::BeginDisabled(!sceneReady);
    float peak=output.scenePeak>0.f?output.scenePeak:PeakOffStop;
    bool changed=Slider("Peak white","HDRScenePeak",peak,PeakOffStop,4000,PeakOffStop,
        output.scenePeak>0.f?"%.0f nits":"Off","Limits bright highlights. Move fully left to turn the limit off.");
    if(changed)output.scenePeak=peak<=PeakOffStop?0.f:(std::max)(100.f,peak);
    changed|=Slider("Middle gray","HDRSceneGray",output.sceneGray,4,50,18,"%.1f nits",
        "Adjusts midtones in the world.");
    changed|=Slider("Black level","HDRSceneBlack",output.sceneBlack,0,2,0,"%.2f nits",
        "Raises the darkest shadows in the world.");
    ImGui::EndDisabled();
    ImGui::BeginDisabled(!uiReady);
    float white=hdr::Normalize(output).uiBrightness*hdr::UiWhiteNits;
    if(Slider("Menu / HUD white","HDRUIWhite",white,1,hdr::MaxUiWhiteNits,hdr::DefaultUiWhiteNits,
              "%.0f nits","Sets the brightness of white in game menus and the HUD.")){
        output.uiBrightness=white/hdr::UiWhiteNits;
        changed=true;
    }
    ImGui::EndDisabled();
    return changed;
}
}
