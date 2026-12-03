#pragma once
#include "HdrSettings.h"
#include <d3dcompiler.h>
#include <string>
#include <string_view>

namespace dg::hdr {
inline HRESULT CompileColorShader(std::string_view body,bool pq,const char* name,ID3DBlob** bytecode){
    static constexpr char color[]=R"HLSL(
float3 ToBt2020(float3 rgb){
    return mul(float3x3(0.627404,0.329283,0.043313,0.069097,0.919540,0.011363,
        0.016391,0.088013,0.895596),rgb);
}
float3 EncodePq(float3 nits){
    const float3 p=pow(max(nits,0.0)/10000.0,0.1593017578125);
    return pow((0.8359375+18.8515625*p)/(1.0+18.6875*p),78.84375);
}
float3 DecodePq(float3 encoded){
    const float3 p=pow(saturate(encoded),1.0/78.84375);
    return 10000.0*pow(max(p-0.8359375,0.0)/(18.8515625-18.6875*p),1.0/0.1593017578125);
}
)HLSL";
    std::string source(color);
    source+=body;
    const std::string white=std::to_string(static_cast<unsigned>(UiWhiteNits));
    const std::string maxWhite=std::to_string(static_cast<unsigned>(MaxUiWhiteNits));
    const D3D_SHADER_MACRO macros[]={{"HDR10",pq?"1":"0"},{"UI_WHITE_NITS",white.c_str()},
        {"UI_MAX_WHITE_NITS",maxWhite.c_str()},{nullptr,nullptr}};
    return D3DCompile(source.data(),source.size(),name,macros,nullptr,"main","ps_4_0",
        D3DCOMPILE_OPTIMIZATION_LEVEL3,0,bytecode,nullptr);
}
}
