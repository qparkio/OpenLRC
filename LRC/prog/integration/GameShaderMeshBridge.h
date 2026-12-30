#pragma once
#include "game/ScoreNativeStorage.h"
#include "GameShaderMaterialBridge.h"
#include "Shaders/ShaderMeshDeclarations.h"
#include "GameShaderMeshPackingBindings.h"
#include "Shaders/ShaderMeshPackingValues.h"

namespace lrc::game {
// The original allocation is 0x24. Its two arrays retain native allocator
// and DObject tokens. They must not be reinterpreted as semantic Engine arrays.
struct NativeGameGlobalVertexData;
struct NativeGameGlobalVertexDataSource;
struct NativeGameShaderMeshDataEntry {
    NativeGameShaderMaterial* material;
    std::uint32_t flags;
    NativeGameGlobalVertexDataSource* source;
    std::int32_t sourceIndex,sequence,firstVertex,vertexCount,firstFace,faceCount;
};
struct NativeGameShaderMeshData {
    ScoreNativeTable<NativeGameShaderMeshDataEntry> first,second;
};
struct NativeGameMeshColorTransform;
struct NativeGameMeshColorTransformMethods {
    // One hidden result pointer and four by-value color words, native RET14.
    std::array<float,4>* (__thiscall* transform)(NativeGameMeshColorTransform*,
        std::array<float,4>* output,std::array<float,4> color);
};
struct NativeGameMeshColorTransform {
    const NativeGameMeshColorTransformMethods* methods;
};
struct NativeGameMeshVertexFactory;
struct NativeGameMeshVertexFactoryMethods {
    NativeGameGlobalVertexData* (__thiscall* acquire)(NativeGameMeshVertexFactory*,
        NativeGameGlobalVertexDataSource*,std::int32_t sourceIndex);
};
struct NativeGameMeshVertexFactory {
    const NativeGameMeshVertexFactoryMethods* methods;
};
// Cache entries borrow the uploaded data, whose references are held by geometry rows.
struct GameMeshVertexCache {
    NativeGameMeshVertexFactory factory{};
    struct Entry {
        NativeGameGlobalVertexData* vertices;
        NativeGameGlobalVertexDataSource* source;
    };
    ScoreNativeTable<Entry> cache{};
    ~GameMeshVertexCache() { cache.release(); }
    GameMeshVertexCache() = default;
    GameMeshVertexCache(const GameMeshVertexCache&) = delete;
    GameMeshVertexCache& operator=(const GameMeshVertexCache&) = delete;
};
static_assert(sizeof(GameMeshVertexCache) == 0x14);
NativeGameGlobalVertexData* __fastcall AcquireGameMeshVertices(NativeGameMeshVertexFactory*, void*,
    NativeGameGlobalVertexDataSource*, int sourceIndex); //0041B278

struct NativeGameShaderGeometry {
    NativeGameShaderElement* element;
    NativeGameShaderMaterial* material;
    NativeGameGlobalVertexData* vertexData;
    std::int32_t sequence,firstVertex,vertexCount,firstFace,faceCount;
};
struct NativeGameShaderMesh {
    ScoreNativeTable<NativeGameShaderGeometry> first, second;
    std::uint32_t totalFaces;
};
class GameShaderMeshServices {
public:
    GameShaderMeshServices(GameFoundationBridge& foundation,
        dagor_native::shaders::ShaderMeshDeclarationRuntime& declarations,
        dagor_native::shaders::ShaderMeshPackingValueState& packingValues,
        const dagor_native::shaders::ShaderMeshInputFace*& sortFaces,
        NativeGameMeshColorTransform& defaultColorTransform,std::uint32_t (&classWords)[2]) noexcept
        : foundation(foundation), declarations(declarations),packingValues(packingValues),sortFaces(sortFaces),
          defaultColorTransform(defaultColorTransform),classWords(classWords) {}
    ~GameShaderMeshServices();
    void Activate();
    void Deactivate() noexcept;
    static GameShaderMeshServices& Required();
    GameFoundationBridge& foundation;
    dagor_native::shaders::ShaderMeshDeclarationRuntime& declarations;
    dagor_native::shaders::ShaderMeshPackingValueState& packingValues;
    const dagor_native::shaders::ShaderMeshInputFace*& sortFaces; //009a1530, borrowed sort context
    NativeGameMeshColorTransform& defaultColorTransform; //00934788, original identity color callback
    std::uint32_t (&classWords)[2]; //00934780/784, original CRT0/1
};
void InitializeGameShaderMeshClassState(); //0064dc38, original color callback table009f27f0
NativeGameShaderMeshData* __fastcall ConstructGameShaderMeshData(NativeGameShaderMeshData*); //00647d78
void __fastcall DestroyGameShaderMeshData(NativeGameShaderMeshData*); //00647e68
void __fastcall BuildGameShaderMeshData(NativeGameShaderMeshData*,void*,NativeGameMeshPacking*,
    NativeGameShaderMaterial*const*,std::int32_t,const NativeGameMaterialOverrides*,
    NativeGameMeshColorTransform*,std::uint8_t allow32BitIndices); //00647fe0,RET18
void __fastcall DestroyGameShaderMesh(NativeGameShaderMesh*); //0064c2d4
void __fastcall BuildGameShaderMesh(NativeGameShaderMesh*,void*,const NativeGameShaderMeshData*,
    const NativeGameMaterialOverrides*,const void* unusedArgument,NativeGameMaterialElementProgress*); //0064c4a8,RET10
void __fastcall BuildGameShaderMeshWithFactory(NativeGameShaderMesh*,void*,const NativeGameShaderMeshData*,
    const NativeGameMaterialOverrides*,const void* unusedArgument,NativeGameMeshVertexFactory*,
    NativeGameMaterialElementProgress*); //0064c4c4,RET14
void __fastcall SubmitFirstGameShaderMesh(NativeGameShaderMesh*); //0064ce00
void __fastcall SubmitSecondGameShaderMesh(NativeGameShaderMesh*); //0064d084
}
static_assert(sizeof(lrc::game::NativeGameShaderMesh) == 0x24);
static_assert(sizeof(lrc::game::NativeGameShaderGeometry) == 0x20);
static_assert(sizeof(lrc::game::NativeGameShaderMeshDataEntry) == 0x24);
static_assert(sizeof(lrc::game::NativeGameShaderMeshData) == 0x20);
static_assert(offsetof(lrc::game::NativeGameShaderMesh,second) == 0x10);
