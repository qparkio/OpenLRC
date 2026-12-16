#include "ShaderMeshTangentBasis.h"
#include "ShaderMeshTangentArithmetic.h"
namespace dagor_native::shaders {
namespace {
using tangent_detail::Extended;
struct WidePoint {Extended x,y,z;};
Extended Spill(Extended value){return Extended(tangent_detail::Store(value));}
ShaderMeshPoint3 Store(WidePoint value){return {tangent_detail::Store(value.x),tangent_detail::Store(value.y),tangent_detail::Store(value.z)};}
WidePoint Normalize(const ShaderMeshPoint3& value){
    const Extended x=value.x,y=value.y,z=value.z;const auto length=tangent_detail::Root((x*x+y*y)+z*z);
    // FCOM/SAHF/JE also takes the zero branch for an unordered length.
    if(tangent_detail::ZeroOrUnordered(length))return {0,0,0};
    return {x/length,y/length,z/length};
}
}
void ComputeShaderMeshTangentBasis(const ShaderMeshPoint3& normal,const ShaderMeshPoint3& p0,const ShaderMeshPoint3& p1,const ShaderMeshPoint3& p2,const ShaderMeshTexCoord& uv0,const ShaderMeshTexCoord& uv1,const ShaderMeshTexCoord& uv2,ShaderMeshPoint3& tangent,ShaderMeshPoint3& bitangent) {
    const WidePoint a{Extended(p1.x)-p0.x,Extended(p1.y)-p0.y,Extended(p1.z)-p0.z};
    const WidePoint b{Extended(p2.x)-p0.x,Extended(p2.y)-p0.y,Extended(p2.z)-p0.z};
    const auto duA=Spill(Extended(uv1.u)-uv0.u),duB=Spill(Extended(uv2.u)-uv0.u);
    const auto dvA=Extended(uv1.v)-uv0.v,dvB=Extended(uv2.v)-uv0.v;
    tangent=Store({a.x*dvB-b.x*dvA,a.y*dvB-b.y*dvA,a.z*dvB-b.z*dvA});
    bitangent=Store({b.x*duA-Spill(a.x)*duB,Spill(b.y)*duA-Spill(a.y)*duB,b.z*duA-Spill(a.z)*duB});
    tangent=Store(Normalize(tangent));const auto normalized=Normalize(bitangent);bitangent=Store(normalized);
    const auto crossX=Extended(tangent.y)*normalized.z+(-normalized.y)*tangent.z;
    const auto crossY=normalized.x*tangent.z+(-normalized.z)*tangent.x;
    const auto crossZ=normalized.y*tangent.x+(-normalized.x)*tangent.y;
    const auto handedness=(crossX*normal.x+crossY*normal.y)+crossZ*normal.z;
    // The carry branch includes unordered, and flips both stored vectors.
    if(tangent_detail::NegativeOrUnordered(handedness)){tangent={-tangent.x,-tangent.y,-tangent.z};bitangent={-bitangent.x,-bitangent.y,-bitangent.z};}
}
}
