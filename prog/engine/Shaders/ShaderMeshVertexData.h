#pragma once
#include "MaterialDescription.h"
#include "../recovery/foundation_dobject.h"

namespace dagor_native::shaders {
// Serialized 12-byte record. Meanings beyond the first type word are not yet
// assigned; construction separately derives its size through 00664CD0.
struct ShaderVertexChannel { std::uint32_t words[3]; };
struct ShaderVertexDataRuntime {
    lrc::foundation::DObjectRegistry& objects;
    lrc::foundation::ContainerAllocator*& temporaryArrays; //009B6A28
};
class GlobalVertexDataSrc final:public lrc::foundation::DObject {
public:
    explicit GlobalVertexDataSrc(ShaderVertexDataRuntime&); //006479B0
    GlobalVertexDataSrc(ShaderVertexDataRuntime&,const ShaderVertexChannel*,std::int32_t count); //00647A18
    ~GlobalVertexDataSrc() noexcept(false) override; //00647074
    const char* ClassName()const override; //00647220
    void Load(lrc::foundation::ByteInput&); //00647B9C
    // Host reservation ownership only; no original deleting-vtable ABI claim.
    void BindHostDeletion(void* context, void (*destroy)(void*, GlobalVertexDataSrc&)) noexcept;

    ShaderValueTable<std::uint8_t> vertices; //+0C
    ShaderValueTable<std::uint16_t> indices16; //+1C
    ShaderValueTable<std::uint32_t> indices32; //+2C
    std::int32_t vertexCount,property40,property44; //+3C,+40,+44
    ShaderValueTable<ShaderVertexChannel> channels; //+48
    std::int32_t property58; //+58
private:
    void DeleteThis() override;
    void* hostDeleteContext_ = nullptr;
    void (*hostDelete_)(void*, GlobalVertexDataSrc&) = nullptr;
};
static_assert(sizeof(ShaderVertexChannel)==12);
}
