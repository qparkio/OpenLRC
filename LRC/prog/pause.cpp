// ============================================================================
// LRC Engine - In-Game Pause Implementation
// Original File: LRC\prog\pause.cpp
// Virtual Address Range: 0x00413A91 - 0x004154A2
// ============================================================================

#include "pause.h"
#include <cstdio>

static bool s_isPaused = false;
static bool s_soundsMuted = false;

namespace game_pause {

bool is_paused()
{
    return s_isPaused;
}

// VA: 0x004149B0 / 0x00414DF0 - mute_sounds
void mute_sounds(bool mute)
{
    s_soundsMuted = mute;
    // In original binary:
    // fmod_eventsys->getCategory("master", &cat) == FMOD_OK
    // grp->setVolume(mute ? 0.0f : 1.0f) == FMOD_OK
    // fmod_sys->getMasterChannelGroup(&grp) == FMOD_OK
}

void set_paused(bool paused)
{
    if (s_isPaused != paused) {
        s_isPaused = paused;
        mute_sounds(paused);
    }
}

void toggle_pause()
{
    set_paused(!s_isPaused);
}

void update(float dt)
{
    (void)dt;
}

} // namespace game_pause
