#pragma once

#include "GameActorEngine.h"
#include "recovery/game_resources.h"
#include <memory>
#include <string>
#include <vector>

namespace lrc::game {
class GameProcessFoundation;
struct NativeSimplePhysicalDefinition;
struct NativeSimplePhysicalResource;
struct NativeSimplePhysicalDefinitionMethods {
    std::uint8_t (__thiscall* read)(NativeSimplePhysicalDefinition*, foundation::ByteInput*); //005460a4
    void (__thiscall* destroy)(NativeSimplePhysicalDefinition*, std::uint32_t); //00545fd0
};
struct NativeSimplePhysicalDefinition {
    const NativeSimplePhysicalDefinitionMethods* methods; //009d91c0
    std::int32_t canonicalId;
    std::uint32_t instances;
    NativeScoreProfileBlock* block; //+0c, opaque ProfileObject bridge, original0x30 reservation
};
struct NativeSimplePhysicalResourceMethods {
    void (__thiscall* initialize)(NativeSimplePhysicalResource*, const std::int32_t*, std::int32_t); //00546fdc
    void (__thiscall* destroy)(NativeSimplePhysicalResource*, std::uint32_t); //00546e6c
    NativeSimplePhysicalResource* (__thiscall* getResource)(NativeSimplePhysicalResource*); //00546228
};
struct NativeSimplePhysicalResource {
    const NativeSimplePhysicalResourceMethods* methods; //009d921c
    std::int32_t resourceId, canonicalId;
    NativeSimplePhysicalDefinition* definition; //+0c
    std::uint32_t references; //+10, factory acquisitions, not DObject refs
    NativeActorSceneResource* visual; //+14, separately retained real DObject
};

// The actual DynModel owner validates this handle and returns its own genuine
// native scene resource. A semantic Engine object or CPU decoded model must
// never be returned here. The callback owner outlives all resource instances.
struct GameSimplePhysicalVisualBindings {
    void* context;
    NativeActorSceneResource& (*requireOwnedVisual)(void*, resources::ResourceHandle);
};
struct SimplePhysicalReferenceData {
    std::int32_t resourceId;
    std::uint32_t classId;
    std::string name;
};

// Explicit CPU preparation. Owns a native definition and its existing BLK bridge; reference rows
// describe actual catalog entries but do not acquire/return graphics handles.
// This object must be destroyed while the Foundation/Profile bridge is alive.
class SimplePhysicalPreparedData final {
public:
    ~SimplePhysicalPreparedData();
    SimplePhysicalPreparedData(const SimplePhysicalPreparedData&) = delete;
    SimplePhysicalPreparedData& operator=(const SimplePhysicalPreparedData&) = delete;
    const NativeSimplePhysicalDefinition& Definition() const noexcept;
    const foundation::DataBlock& Properties() const;
    std::int32_t resourceId, canonicalId, endPosition;
    std::vector<SimplePhysicalReferenceData> references;
private:
    friend class GameProcessSimplePhysicalResources;
    explicit SimplePhysicalPreparedData(NativeSimplePhysicalDefinition*) noexcept;
    NativeSimplePhysicalDefinition* definition_;
};

// Original SimplePhysObject83A18609 factory009d91f8. It is independent of the
// drivable Car0B801831 family and does not own World/currentVehicle cells.
// SceneVehicleResource005489ec subsequently needs native0xa4 SceneInstance,
// BasePhysObj/body/ground construction and real physical virtual dispatch.
// Those are separate owners; this factory never fabricates a physical object.
class GameProcessSimplePhysicalResources final {
public:
    GameProcessSimplePhysicalResources(GameProcessFoundation&, resources::GameResources&);
    ~GameProcessSimplePhysicalResources();
    GameProcessSimplePhysicalResources(const GameProcessSimplePhysicalResources&) = delete;
    GameProcessSimplePhysicalResources& operator=(const GameProcessSimplePhysicalResources&) = delete;
    void BindVisualOwner(GameSimplePhysicalVisualBindings);
    bool VisualOwnerBound() const noexcept;
    void Register(); //rejects before registration without genuine visual owner
    resources::GameResourceFactory& Factory() noexcept;
    std::unique_ptr<SimplePhysicalPreparedData> PrepareCpuData(std::int32_t resourceId,
        std::int32_t canonicalId, resources::ResourcePackInput&,
        const std::int32_t* referenceIds, std::int32_t referenceCount);
    const NativeSimplePhysicalDefinition& Definition(std::int32_t canonicalId) const;
    const NativeSimplePhysicalResource& View(resources::ResourceHandle) const;
    std::size_t DefinitionCount() const noexcept;
    std::size_t InstanceCount() const noexcept;
    void FreeUnused(); //0054652c, separate canonical and factory ref lifetimes
    void Shutdown(); //requires released resource borrowers; before visual owner
private:
    struct State;
    std::unique_ptr<State> state_;
};
}

static_assert(sizeof(lrc::game::NativeSimplePhysicalDefinition) == 0x10);
static_assert(offsetof(lrc::game::NativeSimplePhysicalDefinition, block) == 0x0c);
static_assert(sizeof(lrc::game::NativeSimplePhysicalResource) == 0x18);
static_assert(offsetof(lrc::game::NativeSimplePhysicalResource, definition) == 0x0c);
static_assert(offsetof(lrc::game::NativeSimplePhysicalResource, references) == 0x10);
static_assert(offsetof(lrc::game::NativeSimplePhysicalResource, visual) == 0x14);
static_assert(sizeof(lrc::game::NativeSimplePhysicalResourceMethods) == 0x0c);
