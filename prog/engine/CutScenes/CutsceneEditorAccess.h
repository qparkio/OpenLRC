#pragma once

#include "RecoveredTracks.h"
#include "../core/GuiShortcuts.h"
#include "../ScriptSys/ScriptRuntime.h"
#include "../recovery/foundation_diagnostics.h"

namespace lrc::cutscene {

struct EditorShowGlobals {
    input::GuiShortcutSet*& shortcuts; // 009B8910
    lua_State*& state;                 // 009B88F0, reread after enabling
    input::GuiShortcutRuntime& input;
};
void ShowCutsceneEditor(EditorShowGlobals&); // 00803250

class ActorIndexLookup {
public:
    virtual ~ActorIndexLookup() = default;
    // Native actor-list virtual +1C; it may replace the global actor registry.
    virtual std::int32_t findIndex(ActorRegistry&, const char* name) = 0;
};
class HostActorIndexLookup final : public ActorIndexLookup {
public:
    std::int32_t findIndex(ActorRegistry&, const char*) override;
};
SceneActor* LookupGlobalSceneActor(const char* name, ActorRegistry*& current,
    ActorIndexLookup&, foundation::EngineDiagnostics&); // 00809C44

} // namespace lrc::cutscene
