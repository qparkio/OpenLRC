#pragma once
#include "GameActorEngine.h"
#include "GameFoundationBridge.h"
#include "Shaders/ShaderMeshDeclarations.h"

namespace lrc::game {
struct NativeGameGlobalVertexData;
struct NativeGameGlobalVertexDataSource;

// Both original tables have seven slots. The collector table at009f282c
// belongs to a separate 0x24-byte Channels owner, after the GVD table.
struct NativeGameVertexDataMethods {
    NativeActorReferenceMethods reference;
    std::uint32_t (__thiscall* query18)(NativeActorReferenceObject*,std::uint32_t);
};
struct NativeGameGlobalVertexData {
    NativeActorReferenceObject reference;
    dagor_native::dx9::VertexBufferRecord* vertices; //+0c, owned driver resource
    dagor_native::dx9::IndexBufferRecord* indices; //+10, owned driver resource
    std::int32_t declaration; //+14, declaration INDEX, ctor=-1
};
struct NativeGameGlobalVertexDataSource {
    NativeActorReferenceObject reference;
    ScoreNativeTable<std::uint8_t> vertices; //+0c
    ScoreNativeTable<std::uint16_t> indices16; //+1c
    ScoreNativeTable<std::uint32_t> indices32; //+2c
    std::int32_t vertexCount,property40,property44; //+3c/+40/+44
    ScoreNativeTable<dagor_native::shaders::ShaderVertexChannel> channels; //+48, stride12
    std::int32_t stride; //+58
};
// Borrowed IGenLoad::read slot. This prefix makes no claim about its unused
// first slot and never overlays foundation::ByteInput's host vtable.
struct NativeGameVertexDataInput;
struct NativeGameVertexDataInputMethods {
    std::uintptr_t unknown00;
    void (__thiscall* read)(NativeGameVertexDataInput*,void*,std::int32_t);
};
struct NativeGameVertexDataInput { const NativeGameVertexDataInputMethods* methods; };
struct NativeGameMaterialElementProgress; //same optional source/line step callback

struct NativeGameVertexDataState {
    std::int32_t& serializedCount; //009ba3e8, original read scratch
};
class GameNativeVertexDataServices {
public:
    GameNativeVertexDataServices(NativeGameVertexDataState,GameFoundationBridge&,
        GameActorEngineServices&,dagor_native::shaders::ShaderMeshDeclarationRuntime&) noexcept;
    ~GameNativeVertexDataServices();
    void Activate();
    void Deactivate() noexcept;
    static GameNativeVertexDataServices& Required();
    NativeGameVertexDataState state;
    GameFoundationBridge& foundation;
    GameActorEngineServices& actors; //same native DObject registry009a10ec
    dagor_native::shaders::ShaderMeshDeclarationRuntime& declarations;
};

const NativeGameVertexDataMethods& NativeGameGlobalVertexDataMethods(); //009f2810
const NativeGameVertexDataMethods& NativeGameGlobalVertexDataSourceMethods(); //009f27f4
NativeGameGlobalVertexData* __fastcall ConstructGameGlobalVertexData(NativeGameGlobalVertexData*); //00647230
void __fastcall ReleaseGameGlobalVertexData(NativeGameGlobalVertexData*); //00647178
void __fastcall DestroyGameGlobalVertexData(NativeGameGlobalVertexData*,void*,std::uint32_t); //00647158,RET04
void __fastcall UploadGameGlobalVertexData(NativeGameGlobalVertexData*,void*,
    NativeGameGlobalVertexDataSource*,NativeGameMaterialElementProgress*); //00647254,RET08
NativeGameGlobalVertexDataSource* __fastcall ConstructGameGlobalVertexDataSourceAt(
    NativeGameGlobalVertexDataSource*); //006479b0
NativeGameGlobalVertexDataSource* __fastcall ConstructGameGlobalVertexDataSourceWithChannels(
    NativeGameGlobalVertexDataSource*,void*,const dagor_native::shaders::ShaderVertexChannel*,std::int32_t); //00647a18,RET08
void __fastcall ReleaseGameGlobalVertexDataSource(NativeGameGlobalVertexDataSource*); //00647074
void __fastcall DestroyGameGlobalVertexDataSource(NativeGameGlobalVertexDataSource*,void*,std::uint32_t); //00647054,RET04
void __fastcall LoadNativeGameGlobalVertexDataSource(NativeGameGlobalVertexDataSource*,void*,
    NativeGameVertexDataInput*); //00647b9c,RET04
void LoadGameGlobalVertexDataSource(NativeGameGlobalVertexDataSource&,foundation::ByteInput&);
}
static_assert(sizeof(lrc::game::NativeGameVertexDataMethods)==0x1c);
static_assert(offsetof(lrc::game::NativeGameVertexDataMethods,query18)==0x18);
static_assert(sizeof(lrc::game::NativeGameGlobalVertexData)==0x18);
static_assert(offsetof(lrc::game::NativeGameGlobalVertexData,vertices)==0x0c);
static_assert(offsetof(lrc::game::NativeGameGlobalVertexData,declaration)==0x14);
static_assert(sizeof(lrc::game::NativeGameGlobalVertexDataSource)==0x5c);
static_assert(offsetof(lrc::game::NativeGameGlobalVertexDataSource,vertices)==0x0c);
static_assert(offsetof(lrc::game::NativeGameGlobalVertexDataSource,indices16)==0x1c);
static_assert(offsetof(lrc::game::NativeGameGlobalVertexDataSource,indices32)==0x2c);
static_assert(offsetof(lrc::game::NativeGameGlobalVertexDataSource,vertexCount)==0x3c);
static_assert(offsetof(lrc::game::NativeGameGlobalVertexDataSource,channels)==0x48);
static_assert(offsetof(lrc::game::NativeGameGlobalVertexDataSource,stride)==0x58);
static_assert(sizeof(lrc::game::NativeGameVertexDataInputMethods)==8);
static_assert(offsetof(lrc::game::NativeGameVertexDataInputMethods,read)==4);
