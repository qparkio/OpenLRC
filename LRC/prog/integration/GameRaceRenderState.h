#pragma once
#include "GameState.h"
#include "game/ScoreNativeStorage.h"
#include <cstddef>
#include <cstdint>

namespace lrc::game {
namespace race_render {
struct ResetClient {
    unsigned char prefix[0x14];
    void* resource;
    unsigned char tail[0x18];
};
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
static_assert(sizeof(ResetClient) == 0x30);
static_assert(offsetof(CameraCatalog, gate) == 0x40);
}

inline void resetRaceResources() {
    auto& clients = raceRenderModules.get<ScoreNativeTable<race_render::ResetClient>, 0xe8>();
    for (int i = 0; i < clients.count; ++i) {
        auto& resource = clients.entries[i].resource;
        if (!resource) continue;
        auto* renderer = raceEditor.get<void***, 0x300c>();
        using Reset = void (__thiscall*)(void*, unsigned, void**, unsigned, unsigned);
        reinterpret_cast<Reset>((*renderer)[9])(renderer, 6, &resource, 0, 0);
    }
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
