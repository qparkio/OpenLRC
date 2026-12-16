#pragma once
#include "ShaderMeshDeclarations.h"

namespace dagor_native::shaders {
class ShaderMeshProgress {
public:virtual ~ShaderMeshProgress()=default;
    virtual void Step(const char*,std::int32_t)=0;
};
struct ShaderMeshGpuRuntime {
    lrc::foundation::DObjectRegistry& objects;
    ShaderMeshDeclarationRuntime& declarations;
};
class GlobalVertexData final:public lrc::foundation::DObject {
public:
    explicit GlobalVertexData(ShaderMeshGpuRuntime&); //00647230
    ~GlobalVertexData() noexcept(false) override; //00647178
    const char* ClassName()const override; //00647228
    void Upload(GlobalVertexDataSrc&,ShaderMeshProgress*); //00647254
    dx9::VertexBufferRecord* vertices;
    dx9::IndexBufferRecord* indices;
    std::int32_t declarationIndex;
private:
    ShaderMeshGpuRuntime& runtime_;
};
}
