#pragma once

#include "GameProcessCarDataResources.h"
#include <memory>

namespace lrc::game {
class GameProcessTunerResources;
struct NativeCarEngineResource;
struct NativeCarEngineResourceMethods {
    void (__thiscall* initialize)(NativeCarEngineResource*, const std::int32_t*, std::int32_t); //0055b4b4
    void (__thiscall* destroy)(NativeCarEngineResource*, std::uint32_t); //0055d100
    NativeCarEngineResource* (__thiscall* getResource)(NativeCarEngineResource*); //00546228
};
struct NativeCarEngineResource {
    const NativeCarEngineResourceMethods* methods;
    std::int32_t resourceId, canonicalId;
    NativeCarDataDefinition* definition; //+0c, genuine BLK definition
    std::uint32_t references; //+10 factory refs, separate from borrowed DObjects
    NativeActorReferenceObject* primary; //+14; all 19 installed Engine records use null
    NativeActorReferenceObject* secondary; //+18 genuine PaintModelTuner
};

// Actual CarEngine36DDB891 factory. The real installed descriptors all contain
// [optional-null, vaz_common_engine_tuner]. Nonempty primary graphics refs fail
// explicitly until that real graphics owner is composed. CarShassi/WheelModel
// are not registered by this owner and are never substituted.
class GameProcessCarComponentResources final {
public:
    GameProcessCarComponentResources(GameProcessFoundation&, resources::GameResources&,
        GameProcessTunerResources&);
    ~GameProcessCarComponentResources();
    GameProcessCarComponentResources(const GameProcessCarComponentResources&) = delete;
    GameProcessCarComponentResources& operator=(const GameProcessCarComponentResources&) = delete;
    void Register();
    resources::GameResourceFactory& Factory() noexcept;
    const NativeCarEngineResource& View(resources::ResourceHandle) const;
    void FreeUnused();
    void Shutdown() noexcept; //after physical component borrowers; before tuner owner/allocators
private:
    struct State;
    std::unique_ptr<State> state_;
};

static_assert(sizeof(NativeCarEngineResource) == 0x1c);
static_assert(offsetof(NativeCarEngineResource, definition) == 0x0c);
static_assert(offsetof(NativeCarEngineResource, references) == 0x10);
static_assert(offsetof(NativeCarEngineResource, primary) == offsetof(NativeVehicleFactoryComponent, primary));
static_assert(offsetof(NativeCarEngineResource, secondary) == offsetof(NativeVehicleFactoryComponent, secondary));
}
