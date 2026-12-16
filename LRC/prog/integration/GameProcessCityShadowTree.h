#pragma once
#include "GameProcessCityShadowRenderer.h"
#include "GameProcessCitySceneLoader.h"
#include <memory>
#include <vector>

namespace lrc::game {
//The ONLY member offsets consumed by0066A8A4 and0066D6C8. This shadow-only
//call frame has no ShaderScene/vtable/objects/World interface. Its untouched
//prefix is never passed to any generic scene or renderer method.
struct NativeCityShadowTreeMemberData {
    std::uint8_t unconsumed00[0x3c];
    NativeGameSceneShadowRenderer* renderer; //+3c,one shared manual reference
    std::uint8_t unconsumed40[0x20];
    ScoreNativeTable<NativeGameSceneShadowGeometryCache*> geometry; //+60
    std::uint32_t unconsumed70;
    NativeGameSceneShadowTree* root; //+74,TEMP0x28
    std::int32_t depth; //+78,leaf children when depth==1
};

//Explicit native IGenLoad leaf slots. Unknown slots remain unavailable;
//this is not a full IGenLoad or a cast of foundation::ByteInput's vtable.
struct NativeCityShadowTreeInput;
struct NativeCityShadowTreeInputMethods {
    std::uintptr_t unavailable00;
    void (__thiscall* read)(NativeCityShadowTreeInput*,void*,std::int32_t); //+04
    std::uintptr_t unavailable08,unavailable0c,unavailable10;
    void (__thiscall* seekRelative)(NativeCityShadowTreeInput*,std::int32_t); //+14
};
struct NativeCityShadowTreeInput { const NativeCityShadowTreeInputMethods* methods; };

struct NativeCityShadowTreeDataSummary {
    bool recognized=false;
    std::uint32_t version=0,depth=0;
    std::uint32_t internalNodes=0,leafNodes=0,receiverRows=0,triangleIndices=0;
    std::uint32_t consumedBytes=0,trailingWord=0;
    //Distinct genuine source indices used by the serialized receiver rows.
    std::vector<std::int32_t> sourceIndices;
};

//DATA validation only. Original unknown-version rewind consumes zero bytes.
//Counts/recursion/source/WORD triangle bounds are checked before any native
//allocation or renderer acquisition. This creates no tree/GVD/GPU object.
NativeCityShadowTreeDataSummary InspectNativeCityShadowTreeData(const CityShaderSceneData&);

//Typed original bodies. Input is bounded and the receiver starts empty.
//Only the source getter+04 and GVD factory+00 are used; returned GVDs/VB/IB
//are borrowed WITHOUT AddRef. Required original declaration runtime is sole.
void __fastcall LoadNativeCitySceneShadowTree(NativeCityShadowTreeMemberData*,void*,
    NativeCityShadowTreeInput*,NativeCitySceneObjectGetter*,NativeGameMeshVertexFactory*); //0066A8A4,RET0C
void __fastcall ReadNativeCitySceneShadowTree(NativeCityShadowTreeMemberData*,void*,
    NativeGameSceneShadowTree**,std::uint32_t level,std::uint32_t depth,
    NativeCityShadowTreeInput*,NativeCitySceneObjectGetter*,NativeGameMeshVertexFactory*,
    std::uint32_t version); //0066A9B0,RET1C
//Exact existing0066D6C8 kernel,consuming only the offsets asserted below.
//It destroys descendants and zeros+74 but leaves the allocated root0x28.
//The owning endpoint reclaims that root with its capturedTEMP allocator.
void __fastcall ClearNativeCitySceneShadowTreeMembers(NativeCityShadowTreeMemberData*);

class GameProcessCityShadowTree final {
public:
    explicit GameProcessCityShadowTree(GameProcessCityShadowRenderer&);
    ~GameProcessCityShadowTree();
    GameProcessCityShadowTree(const GameProcessCityShadowTree&)=delete;
    GameProcessCityShadowTree& operator=(const GameProcessCityShadowTree&)=delete;

    //Requires an actual prepared Loader and built GVDs for every referenced
    //source. Borrow its SAME getter/factory/data headers through a shallow
    //call-frame view: no const_cast,no duplicate sources/factory/cache owner.
    //Replacement commits only after the whole original tree succeeds.
    void LoadReceivers(GameProcessCitySceneLoader&);
    void Clear();
    bool Loaded()const noexcept;
    const NativeCityShadowTreeDataSummary& DataSummary()const;
    NativeGameSceneShadowTree* Root()const;
    std::int32_t Depth()const;
    NativeGameSceneShadowRenderer* Renderer()const;
    void ValidateBorrowedScene()const;

    //This owner MUST Clear/die before its Loader is cleared,replaced or
    //destroyed,and before the canonical renderer/declarations/Foundation.
    //Validation rejects a cleared/replaced current source by member/source/
    //cache identities; it does not make a destroyed Loader object safe or
    //promise generation tracking for destroy/recreate with identical addresses.
    //No Queue/Draw/full ShaderScene/World-ready interface is published.
private:
    struct State;
    std::unique_ptr<State> state_;
};
static_assert(sizeof(NativeCityShadowTreeMemberData)==0x7c);
static_assert(offsetof(NativeCityShadowTreeMemberData,renderer)==0x3c);
static_assert(offsetof(NativeCityShadowTreeMemberData,geometry)==0x60);
static_assert(offsetof(NativeCityShadowTreeMemberData,root)==0x74);
static_assert(offsetof(NativeCityShadowTreeMemberData,depth)==0x78);
static_assert(sizeof(NativeCityShadowTreeInputMethods)==0x18);
static_assert(offsetof(NativeCityShadowTreeInputMethods,read)==4);
static_assert(offsetof(NativeCityShadowTreeInputMethods,seekRelative)==0x14);
}
