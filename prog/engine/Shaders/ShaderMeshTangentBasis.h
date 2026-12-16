#pragma once
namespace dagor_native::shaders {
struct ShaderMeshPoint3 {float x,y,z;};
struct ShaderMeshTexCoord {float u,v;};
void ComputeShaderMeshTangentBasis(const ShaderMeshPoint3& normal,const ShaderMeshPoint3& p0,const ShaderMeshPoint3& p1,const ShaderMeshPoint3& p2,const ShaderMeshTexCoord& uv0,const ShaderMeshTexCoord& uv1,const ShaderMeshTexCoord& uv2,ShaderMeshPoint3& tangent,ShaderMeshPoint3& bitangent); //0069E060
}
