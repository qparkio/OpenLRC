#pragma once

#include "GameProcessCarModelScene.h"
#include "game/GameGarageVisualServices.h"
#include <memory>

namespace lrc::game {
class GameProcessFoundation;

// Explicit preparation result. It contains actual serialized CPU data and a
// real ProfileObject block; it is NOT a resource handle or a native visual.
class CarModelPreparedData final {
public:
    ~CarModelPreparedData();
    CarModelPreparedData(const CarModelPreparedData&) = delete;
    CarModelPreparedData& operator=(const CarModelPreparedData&) = delete;
    std::uint32_t classId = 0, loadFlags = 0, extraWord = 0;
    std::int32_t canonicalId = -1, endPosition = 0;
    std::string canonicalName;
    CarModelSceneData scene;
    NativeScoreProfileBlock* properties = nullptr; //genuine existing0x30 bridge
    const foundation::DataBlock& Properties() const;
private:
    friend class GameProcessCarModelResources;
    friend struct CarModelFactoryContext;
    CarModelPreparedData() = default;
    bool ownsProperties_ = true;
};

// Mandatory graphics boundary. Implementations must construct the original
// registered0x60 DynPaintResource with its real LOD/node/material/vertex owners.
// An empty visual, semantic DObject overlay, nil texture or omitted paint/tuner
// initialization is not an implementation. No default/success callback exists.
class GameCarModelVisualBackend {
public:
    virtual ~GameCarModelVisualBackend() = default;
    //Fresh native DObject, refcount0. Copy/own every CPU source needed after
    //canonical data eviction. Flags1 retains native input; otherwise build GPU.
    virtual NativeGarageVisualResource* BuildVisual(const CarModelPreparedData&) = 0;
    //0055BA28: genuine native texture refs, shader modifications, paint masks,
    //tuner attachment/finalization and properties0041C360. The reference array
    //is the real GRP descriptor, including optional -1 entries, in native order.
    virtual void InitializeVisual(NativeGarageVisualResource&, const CarModelPreparedData&,
        resources::GameResources&, const std::int32_t*, std::int32_t) = 0;
};

struct NativeCarModelDefinition;
struct NativeCarModelResource;
struct NativeCarModelDefinitionMethods {
    std::uint8_t (__thiscall* read)(NativeCarModelDefinition*, resources::ResourcePackInput*); //0055b5f0
    void (__thiscall* destroy)(NativeCarModelDefinition*, std::uint32_t); //0054bb3c
};
struct NativeCarModelDefinition {
    const NativeCarModelDefinitionMethods* methods;
    std::int32_t canonicalId;
    std::uint32_t instances;
    NativeScoreProfileBlock* block; //+0c
    NativeGarageVisualResource* visual; //+10 actual native DObject, never instance
    std::uint32_t extraWord; //+14
};
struct NativeCarModelResourceMethods {
    void (__thiscall* initialize)(NativeCarModelResource*, const std::int32_t*, std::int32_t); //0055ba28
    void (__thiscall* destroy)(NativeCarModelResource*, std::uint32_t); //0054bc00
    NativeGarageVisualResource* (__thiscall* getResource)(NativeCarModelResource*); //004566d0
};
struct NativeCarModelResource {
    const NativeCarModelResourceMethods* methods;
    std::int32_t resourceId, canonicalId;
    NativeCarModelDefinition* definition; //+0c
    std::uint32_t references; //+10 factory refs, separate from visual DObject refs
    NativeGarageVisualResource* visual; //+14, accessor MOV EAX,[ECX+14];RET
};

class GameProcessCarModelResources final {
public:
    GameProcessCarModelResources(GameProcessFoundation&, resources::GameResources&,
        std::uint8_t& constructing00932a5c, std::uint8_t& halfLods00932a60);
    ~GameProcessCarModelResources();
    GameProcessCarModelResources(const GameProcessCarModelResources&) = delete;
    GameProcessCarModelResources& operator=(const GameProcessCarModelResources&) = delete;
    //Borrowed backend outlives all its native visuals, including extra DObject
    //references held after the canonical/instance factory refs are released.
    void BindVisualBackend(GameCarModelVisualBackend&);
    void Register(); //throws before publishing factories if genuine backend absent
    bool GraphicsBound() const noexcept;
    resources::GameResourceFactory& Factory(std::uint32_t classId);
    //Read-only CPU preparation is separately named and never enables Acquire.
    std::unique_ptr<CarModelPreparedData> PrepareCpuData(std::uint32_t classId,
        std::int32_t canonicalId, resources::ResourcePackInput&);
    const NativeCarModelResource& View(resources::ResourceHandle) const;
    void FreeUnused();
    void Shutdown(); //requires released factory borrowers; no forced refcount zero
private:
    struct State;
    std::unique_ptr<State> state_;
};

static_assert(sizeof(NativeCarModelDefinition) == 0x18);
static_assert(offsetof(NativeCarModelDefinition, visual) == 0x10);
static_assert(sizeof(NativeCarModelResource) == 0x18);
static_assert(offsetof(NativeCarModelResource, visual) == 0x14);
}
