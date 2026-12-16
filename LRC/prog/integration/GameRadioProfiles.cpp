#include "GameRadioProfiles.h"
#include "game/GameTrackStorage.h"
#include <cstring>
#include <stdexcept>

namespace lrc::game {
namespace { GameRadioProfileServices* activeRadio = nullptr; }
GameRadioProfileServices::~GameRadioProfileServices() { Deactivate(); }
void GameRadioProfileServices::Activate() {
    if (activeRadio && activeRadio != this) throw std::logic_error("Radio owner already composed");
    activeRadio = this;
}
void GameRadioProfileServices::Deactivate() noexcept { if (activeRadio == this) activeRadio = nullptr; }
GameRadioProfileServices& GameRadioProfileServices::Required() {
    if (!activeRadio) throw std::logic_error("Radio owner is not composed");
    return *activeRadio;
}
void LoadSavedRadio(const foundation::DataBlock& block) {
    auto& state = GameRadioProfileServices::Required().state;
    state.favoriteStation = 0;
    const auto* name = block.GetStr("fav_station", nullptr);
    if (!name) return;
    for (std::int32_t i = 1; i < state.stations.count; ++i) {
        if (_stricmp(track_storage::Text(state.stations.entries[i].name), name) == 0) {
            state.favoriteStation = i;
            return;
        }
    }
}
void SaveSavedRadio(foundation::DataBlock& block) {
    auto& state = GameRadioProfileServices::Required().state;
    const auto index = state.favoriteStation;
    if (index >= 0 && index < state.stations.count)
        block.SetStr("fav_station", track_storage::Text(state.stations.entries[index].name));
}
void StopRadioPlayback() {
    auto& services = GameRadioProfileServices::Required();
    auto& state = services.state;
    if (state.channel) services.audio.stopChannel(state.channel);
    if (state.sound) services.audio.releaseSound(state.sound);
    state.channel = nullptr;
    state.sound = nullptr;
}
void StopGameRadio() {
    StopRadioPlayback();
    GameRadioProfileServices::Required().state.enabled = 0;
}
}
