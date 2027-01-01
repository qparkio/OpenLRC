#pragma once
#include "game/ScoreNativeStorage.h"
#include <cstdint>
#include <memory>

namespace lrc::foundation { class DataBlock; }
namespace lrc::resources {
class EffectPrototypeRegistry;
class GameResources;
}
namespace lrc::physics { class CollisionFxInterface; }

namespace lrc::game {
class GameSceneEffectResources;
struct NativeGameSceneDiagnosticObject;
struct NativeGameSceneDiagnosticObjectMethods {
    void (__thiscall* destroy)(NativeGameSceneDiagnosticObject*, std::uint32_t);
    NativeGameSceneDiagnosticObject* (__thiscall* clone)(NativeGameSceneDiagnosticObject*);
    void (__thiscall* load)(NativeGameSceneDiagnosticObject*, const void*, int, void*);
    void (__thiscall* setParameter)(NativeGameSceneDiagnosticObject*, std::uint32_t, const void*);
    std::uintptr_t original10To14[2];
    void (__thiscall* advance)(NativeGameSceneDiagnosticObject*,float);
    void (__thiscall* draw)(NativeGameSceneDiagnosticObject*,std::int32_t);
};
struct NativeGameSceneDiagnosticObject {
    const NativeGameSceneDiagnosticObjectMethods* methods;
};
struct NativeGameSceneDiagnosticEnvironment {
    using Destroy = void (__thiscall*)(NativeGameSceneDiagnosticEnvironment*, std::uint32_t);
    Destroy* methods;
    ScoreNativeTable<NativeGameSceneDiagnosticObject*> objects;
};
static_assert(sizeof(NativeGameSceneDiagnosticEnvironment) == 0x14);
static_assert(offsetof(NativeGameSceneDiagnosticObjectMethods, advance) == 0x18);
static_assert(offsetof(NativeGameSceneDiagnosticObjectMethods, draw) == 0x1c);

void ReleaseSceneDiagnosticEffects(void*& owner);
void ConstructSceneDiagnosticEffects(void* storage, const foundation::DataBlock&,
    resources::GameResources&, void*& owner);

class GameEffectPlugins {
public:
    explicit GameEffectPlugins(GameSceneEffectResources&);
    ~GameEffectPlugins();
    void Load(resources::EffectPrototypeRegistry&, const char* mask);
    void Bind(resources::EffectPrototypeRegistry&, physics::CollisionFxInterface&);
    void Clear();
private:
    struct State;
    std::unique_ptr<State> state_;
};
}
