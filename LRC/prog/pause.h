// ============================================================================
// LRC Engine - In-Game Pause Subsystem
// Original File: LRC\prog\pause.h
// Virtual Address Range: 0x00413A91 - 0x004154A2
// ============================================================================

#pragma once

#ifndef NOMINMAX
#define NOMINMAX
#endif

#include <windows.h>
#include <cstdint>

// ----------------------------------------------------------------------------
// Game Pause & Audio Muting API
// ----------------------------------------------------------------------------
namespace game_pause {
    bool is_paused();
    void set_paused(bool paused);
    void toggle_pause();

    void mute_sounds(bool mute);
    void update(float dt);
}
