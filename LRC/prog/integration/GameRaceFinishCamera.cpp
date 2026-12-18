#include "GameIniFiles.h"
#include "GameFoundationBridge.h"
#include "game/ScoreGameplayNative.h"
#include "game/PlayerTab.h"
#include "game/GamePlayer.h"
#include "game/GameCarPlayer.h"
#include "game/GamePhysicalIniBindings.h"
#include "GameRaceCameraFactory.h"

namespace lrc::game {
// The parser owns the selected section for the duration of camera setup.
extern "C" void* __fastcall lrcTrackFinishCamera(const NativeScoreRaceGroup* track, void*) {
    if (track->configPath.count <= 1) return nullptr;
    const char* filename = track->configPath.characters ? track->configPath.characters : "";
    foundation::IniReader reader;
    GameIniFiles files(GameFoundationBridge::Required().Files());
    reader.LoadFileAndSelect(filename, nullptr, files);
    if (!reader.SelectSection("finishcam")) return nullptr;
    PhysicalIniBorrow borrow(reader);
    const auto* section = PhysicalIniSelectedSection(borrow.NativeAddress());
    auto* player = lrc_score_players::getLocalPlayer();
    auto* vehicle = PhysicalPlayerVehicle(player);
    if (!vehicle) return nullptr;
    return createRaceCamera(section, &vehicle->controller, 0);
}
}
