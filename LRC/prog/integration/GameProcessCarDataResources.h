#pragma once

#include "game/GameVehicleResourceTypes.h"
#include "recovery/game_resources.h"
#include <memory>

namespace lrc::game {
class GameProcessFoundation;
struct NativeCarDataDefinition;
struct NativeCarDataResource;
struct NativeCarDataDefinitionMethods {
    std::uint8_t (__thiscall* read)(NativeCarDataDefinition*, foundation::ByteInput*); //005460a4
    void (__thiscall* destroy)(NativeCarDataDefinition*, std::uint32_t); //00545fd0
};
struct NativeCarDataDefinition {
    const NativeCarDataDefinitionMethods* methods;
    std::int32_t canonicalId;
    std::uint32_t instances;
    NativeScoreProfileBlock* block; //+0c, existing typed ProfileObject bridge
};
struct NativeCarDataResourceMethods {
    void (__thiscall* initialize)(NativeCarDataResource*, const std::int32_t*, std::int32_t); //0070310c RET08
    void (__thiscall* destroy)(NativeCarDataResource*, std::uint32_t); //00546008
    NativeCarDataResource* (__thiscall* getResource)(NativeCarDataResource*); //00546228 returns this
};
struct NativeCarDataResource {
    const NativeCarDataResourceMethods* methods;
    std::int32_t resourceId;
    std::int32_t canonicalId;
    NativeCarDataDefinition* definition; //+0c, the real factory component definition
    std::uint32_t references; //+10, resource factory references, NOT DObject references
};

// Four genuine leaf families share the native0054c244/0054c478 BLK factory:
// CarControl30AB8CDB, CarDamageEFB31867, CarGearboxA7F945E5, CarPhysics9E4FD91D.
// GameResources borrows the registered factories. This owner never constructs
// a substitute Car/CarModel, changes the catalog or fabricates graphics refs.
class GameProcessCarDataResources final {
public:
    GameProcessCarDataResources(GameProcessFoundation&, resources::GameResources&);
    ~GameProcessCarDataResources();
    GameProcessCarDataResources(const GameProcessCarDataResources&) = delete;
    GameProcessCarDataResources& operator=(const GameProcessCarDataResources&) = delete;
    void Register();
    resources::GameResourceFactory& Factory(std::uint32_t classId);
    const NativeCarDataResource& View(resources::ResourceHandle) const;
    void FreeUnused();
    void Shutdown() noexcept; //after physical-car/component borrowers are gone
private:
    struct State;
    std::unique_ptr<State> state_;
};

static_assert(sizeof(NativeCarDataDefinition) == 0x10);
static_assert(offsetof(NativeCarDataDefinition, block) == 0x0c);
static_assert(sizeof(NativeCarDataResource) == 0x14);
static_assert(offsetof(NativeCarDataResource, definition) == 0x0c);
static_assert(offsetof(NativeCarDataResource, references) == 0x10);
static_assert(offsetof(NativeCarDataDefinition, block) == offsetof(NativeVehicleFactoryBlockOwner, block));
static_assert(offsetof(NativeCarDataResource, definition) == offsetof(NativeVehicleFactoryComponent, definition));
}
