#include "GameIniFiles.h"
#include "GameFoundationBridge.h"
#include "game/ScoreGameplayNative.h"
#include "game/PlayerTab.h"
#include "game/GamePlayer.h"
#include "game/GameCarPlayer.h"
#include "game/GamePhysicalIniBindings.h"
#include "lifted/Lifted_race.h"

namespace lrc::game {
//004FF458. The original computes a0x2c section address directly from its
//stack IniReader. The reconstructed Engine parser owns semantic sections;
//keep that storage opaque and pass its actual selected section to004B3F10.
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
    auto* controller = &vehicle->controller;
    void* camera;
    __asm {
        mov ecx, section
        mov edx, controller
        push 0
        call lrcFn_004b3f10
        mov camera, eax
    }
    return camera;
}
}
