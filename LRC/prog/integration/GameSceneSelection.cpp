#include "GameSceneSelection.h"
#include "GameStartupSettings.h"
#include "GameFoundationBridge.h"
#include "GameIniFiles.h"
#include "game/TrackInfo.h"
#include "game/GameTrackStorage.h"

namespace lrc::game {
void __fastcall ResolveConfiguredScene(NativeScoreString* output) {
    GameIniFiles files(GameFoundationBridge::Required().Files());
    foundation::IniReader settings;
    LoadSettingsSection(settings, files, "general");
    ResolveNativeSceneConfiguration(ReadSceneName(settings), output, 0);
}

void __fastcall ResolveNativeSceneConfiguration(const char* scene,
    NativeScoreString* output, std::uint8_t forceDefault) {
    if (forceDefault) {
        lrc_score_host::assignString(output, "levels/moscow.cfg");
        return;
    }
    auto& firstCatalog = NativeTrackCatalog();
    if (!firstCatalog.getGroup(firstCatalog.selectedGroupIndex)) {
        GameIniFiles files(GameFoundationBridge::Required().Files());
        foundation::IniReader scenes;
        scenes.LoadFileAndSelect("scenes.cfg", "adrenalin", files);
        const auto* configured = scenes.GetString(scene, nullptr);
        lrc_score_host::assignString(output, configured ? configured : "levels/moscow.cfg");
        return;
    }
    // Native repeats both the singleton getter and selected-group lookup.
    auto& secondCatalog = NativeTrackCatalog();
    const auto* selected = secondCatalog.getGroup(secondCatalog.selectedGroupIndex);
    lrc_score_host::assignString(output, track_storage::Text(selected->configPath));
}
}
