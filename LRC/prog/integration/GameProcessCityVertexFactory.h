#pragma once

#include "GameNativeVertexData.h"
#include "GameShaderMeshBridge.h"
#include <memory>

namespace lrc::game {
class GameProcessFoundation;
class GameProcessCitySceneData;

enum class NativeCityVertexFactoryKind { FilenameScene, BinaryScene };

// EXACT LoadCB+1C..6B suffix, not the complete 0x6C LoadCB/IGenLoad.
// Only its genuine one-slot GlobalGVD factory interface is published.
struct NativeCityVertexFactoryMemberData {
    NativeGameMeshVertexFactory factory; //+00, full LoadCB+1C
    ScoreNativeTable<NativeGameShaderMaterial*> materialReferences; //+04, full+20
    ScoreNativeTable<NativeGameGlobalVertexDataSource*> sources; //+14, full+30
    ScoreNativeTable<NativeGameGlobalVertexData*> vertexData; //+24, full+40
    ScoreNativeTable<std::uint8_t> scratch; //+34, full+50
    void* borrowedStream; //+44, full+60; never closed by this suffix owner
    const char* diagnosticFilename; //+48, full+64, borrowed
    NativeGameMaterialElementProgress* progress; //+4C, full+68, borrowed
};

// Native callbacks 0065C714 / 00896468: thiscall RET8, borrowed return.
// The binary form additionally PreLoads the TRUE vertex/index resources.
NativeGameGlobalVertexData* __fastcall AcquireNativeFilenameCityVertexData(
    NativeGameMeshVertexFactory*,void*,NativeGameGlobalVertexDataSource*,std::int32_t);
NativeGameGlobalVertexData* __fastcall AcquireNativeBinaryCityVertexData(
    NativeGameMeshVertexFactory*,void*,NativeGameGlobalVertexDataSource*,std::int32_t);
const NativeGameMeshVertexFactoryMethods& NativeCityVertexFactoryMethods(NativeCityVertexFactoryKind);

// Constructor/destructor MEMBER portion of 0065F7F4/00898170 and0065C2E0.
// No missing IGenLoad slots, file reads/closes, full deleting destructor or
// global RSCN material pool are supplied by these explicit suffix helpers.
void InitializeNativeCityVertexFactoryMembers(NativeCityVertexFactoryMemberData&,
    GameFoundationBridge&,NativeGameMaterialElementProgress&,NativeCityVertexFactoryKind,
    const char* diagnosticFilename,void* borrowedStream=nullptr);
void ClearNativeCityVertexFactoryMembers(NativeCityVertexFactoryMemberData&);

class GameProcessCityVertexFactory final {
public:
    GameProcessCityVertexFactory(GameProcessFoundation&,GameNativeVertexDataServices&,
        NativeGameMaterialElementProgress&,NativeCityVertexFactoryKind);
    ~GameProcessCityVertexFactory();
    GameProcessCityVertexFactory(const GameProcessCityVertexFactory&)=delete;
    GameProcessCityVertexFactory& operator=(const GameProcessCityVertexFactory&)=delete;

    // DATA only: retain actual source refs and prepare parallel NULL cache
    // slots. The source DATA owner may then Clear; this owner keeps its refs.
    void PrepareSources(NativeGameGlobalVertexDataSource*const*,std::size_t count,
        const char* diagnosticFilename);
    void PrepareSources(GameProcessCitySceneData&,const char* diagnosticFilename);
    bool Prepared() const noexcept;
    NativeGameMeshVertexFactory& Factory();
    NativeGameGlobalVertexData* Acquire(NativeGameGlobalVertexDataSource&,std::int32_t);
    NativeGameGlobalVertexData* Acquire(std::int32_t);
    const NativeCityVertexFactoryMemberData& Members() const;
    NativeGameGlobalVertexData* Cached(std::int32_t) const;
    void Clear();

    // Clear before the canonical Actor/vertex/driver/Foundation owners/exits.
    // Acquired meshes retain their own GVD refs. Original Upload errors can
    // leave a partial cached GVD; discard/Clear this factory after ANY such
    // failure, never continue with that cached partial object as GPU success.
private:
    struct State;
    std::unique_ptr<State> state_;
};
}
static_assert(sizeof(lrc::game::NativeCityVertexFactoryMemberData)==0x50);
static_assert(offsetof(lrc::game::NativeCityVertexFactoryMemberData,factory)==0);
static_assert(offsetof(lrc::game::NativeCityVertexFactoryMemberData,sources)==0x14);
static_assert(offsetof(lrc::game::NativeCityVertexFactoryMemberData,vertexData)==0x24);
static_assert(offsetof(lrc::game::NativeCityVertexFactoryMemberData,scratch)==0x34);
static_assert(offsetof(lrc::game::NativeCityVertexFactoryMemberData,borrowedStream)==0x44);
static_assert(offsetof(lrc::game::NativeCityVertexFactoryMemberData,diagnosticFilename)==0x48);
static_assert(offsetof(lrc::game::NativeCityVertexFactoryMemberData,progress)==0x4C);
