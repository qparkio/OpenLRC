#pragma once

#include "GameProcessCarModelVisual.h"
#include "GameProcessSimplePhysicalResources.h"
#include <memory>

namespace lrc::game {
class GameProcessFoundation;
class GameProcessTextureResources;

//006D56DC/006D59CC cache rows are8 bytes. The pointer is the genuine native
//C03E9CC2 LOD resource; there is no separate CarModel0x18 instance or factory
//reference counter. Each cache Ptr owns one native DObject reference.
struct NativeDynModelEntry {
    std::int32_t resourceId;
    NativeCarModelLodResource* visual;
};
struct DynModelPreparedData {
    std::int32_t canonicalId=-1,endPosition=0;
    std::uint32_t loadFlags=2; //006D581D, never an invented CPU-success flag
    std::string canonicalName;
    CarModelSceneData scene;
};

//Actual DynModelB4B7D9C4 factory009FF5E0. Foundation, shared native scene/
//material/vertex owner and texture owner are borrowed; they outlive every
//factory-held or externally retained DObject, then native process exits.
class GameProcessDynModelResources final {
public:
    GameProcessDynModelResources(GameProcessFoundation&,resources::GameResources&,
        GameProcessCarModelVisual&,GameProcessTextureResources&,
        resources::ManagedTextureManager&);
    ~GameProcessDynModelResources();
    GameProcessDynModelResources(const GameProcessDynModelResources&)=delete;
    GameProcessDynModelResources& operator=(const GameProcessDynModelResources&)=delete;
    void Register(); //rejects before mutation without real renderer/driver/Texture factory
    resources::GameResourceFactory& Factory()noexcept;
    NativeActorSceneResource& View(resources::ResourceHandle)const;
    //Available only after genuine factory publication. Rejects arbitrary,
    //foreign and separately prepared CPU pointers at the SimplePhys boundary.
    GameSimplePhysicalVisualBindings VisualBindings();

    //Separately named data stages: neither inserts cache rows nor returns a
    //ResourceHandle. The outer classC03E9CC2 is checked exactly as serialized.
    std::unique_ptr<DynModelPreparedData> PrepareCpuData(std::int32_t canonicalId,
        resources::ResourcePackInput&);
    NativeCarModelLodResource* PrepareNativeData(const DynModelPreparedData&);
    NativeCarModelLodResource* ClonePreparedData(const NativeCarModelLodResource&);
    //Calls existing genuine0068CC84, actual0xA4 and transform node0xA0.
    //DATA instance only, renderOwnerNULL. Caller destroys through native+20
    //while all actor/allocator owners are still alive.
    NativeActorSceneInstance* CreatePreparedInstance(NativeCarModelLodResource&);
    NativeActorSceneInstance* CreateInstance(resources::ResourceHandle);
    const ScoreNativeTable<NativeDynModelEntry>& CanonicalRows()const noexcept;
    const ScoreNativeTable<NativeDynModelEntry>& InstanceRows()const noexcept;
    void FreeUnused(); //006D54B8, reverse instances then canonical, refs<=1
    void Shutdown(); //drops cache Ptrs, never forces external reference counts
private:
    struct State;
    std::unique_ptr<State> state_;
};
static_assert(sizeof(NativeDynModelEntry)==8);
static_assert(offsetof(NativeDynModelEntry,visual)==4);
}
