#include "CutsceneEditorAccess.h"

namespace lrc::cutscene {

void ShowCutsceneEditor(EditorShowGlobals& globals) {
    input::EnableGuiShortcutSet(globals.shortcuts, globals.input);
    dagor::script::callTableFunctionIfPresent(globals.state, "csedit", "Show");
}

std::int32_t HostActorIndexLookup::findIndex(ActorRegistry& registry, const char* name) {
    // The native list inherits its name lookup. The host registry exposes a
    // pointer lookup instead; this representation adapter recovers its index.
    const auto* actor = registry.find(name);
    if (!actor) return -1;
    for (std::size_t index = 0; index < registry.size(); ++index) {
        if (registry.at(static_cast<int>(index)) == actor)
            return static_cast<std::int32_t>(index);
    }
    return -1;
}

SceneActor* LookupGlobalSceneActor(const char* name, ActorRegistry*& current,
    ActorIndexLookup& lookup, foundation::EngineDiagnostics& diagnostics) {
    if (!current) {
        diagnostics.SetContext("../..\\prog/engine/CutScenes\\CutSceneActorList.cpp", 69);
        diagnostics.FatalWithShutdown("no actor list!");
    }
    // Fatal may return after its callback installed a registry. The original
    // neither returns null nor performs a second null check on that path.
    const auto index = lookup.findIndex(*current, name);
    return current->at(index);
}

} // namespace lrc::cutscene
