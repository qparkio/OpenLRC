#pragma once
#include "GameState.h"
#include "GameLensFlareData.h"
#include "game/ScoreNativeStorage.h"
#include <cstddef>
#include <cstdint>

namespace lrc::game {
namespace race_render {
struct CameraBinding {
    unsigned char prefix[0x10];
    void* gate;
    void* active;
};
struct CameraCatalog {
    unsigned char prefix[0x30];
    ScoreNativeTable<CameraBinding*> bindings;
    void* gate;
};
static_assert(offsetof(CameraCatalog, gate) == 0x40);
}

inline void resetRaceResources() {
    lens::ReleaseQueries();
}

// Camera bindings retain their active stage until detached from the gate.
inline void __fastcall bindRaceCameraGate(void* owner, void*, void* gate) {
    auto& catalog = *static_cast<race_render::CameraCatalog*>(owner);
    catalog.gate = gate;
    for (int i = 0; i < catalog.bindings.count; ++i) {
        auto& binding = *catalog.bindings.entries[i];
        binding.gate = gate;
        if (!gate) binding.active = nullptr;
    }
}
} // namespace lrc::game
