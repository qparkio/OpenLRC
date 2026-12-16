// ============================================================================
// LRC Engine - Fullscreen Video & Cutscene Player Implementation
// Original File: LRC\prog\movie.cpp
// Virtual Address Range: 0x00438DA1 - 0x0043948D
// ============================================================================

#include "movie.h"
#include <cstdio>
#include <cstring>
#include <chrono>
#include <thread>

static bool s_moviePlaying = false;
static bool s_movieStopRequested = false;

bool movie_init()
{
    return true;
}

void movie_close()
{
    movie_stop();
}

bool movie_is_playing()
{
    return s_moviePlaying;
}

void movie_stop()
{
    if (s_moviePlaying) {
        s_movieStopRequested = true;
    }
}

// VA: 0x00438DA4 - playMovie
bool playMovie(const char* movieName, bool canSkip)
{
    if (!movieName || !movieName[0]) {
        return false;
    }

    s_moviePlaying = true;
    s_movieStopRequested = false;

    // Check for accompanying audio track (movieName + ".audio.ogg")
    std::string audioTrack = std::string(movieName) + ".audio.ogg";
    (void)audioTrack;

    // In original Dagor Engine binary:
    // 1. Opens Bink Video file via BinkOpen() or Dagor video stream
    // 2. Loads accompanying sound track via FMOD:
    //    fmod_sys->playSound(FMOD_CHANNEL_FREE, snd, false, &chn) == FMOD_OK
    //    chn->setPaused(false) == FMOD_OK
    // 3. Playback loop:
    //    - Decodes video frame
    //    - Updates video texture on screen
    //    - If canSkip: polls keyboard for ESC/SPACE/ENTER or gamepad buttons
    //    - Loops until Bink video reaches last frame or skip requested
    // 4. Closes Bink handle and stops FMOD audio channel

    MSG msg;
    while (s_moviePlaying && !s_movieStopRequested) {
        // Windows message pump during video playback
        while (PeekMessageA(&msg, NULL, 0, 0, PM_REMOVE)) {
            if (msg.message == WM_QUIT) {
                s_moviePlaying = false;
                PostQuitMessage(static_cast<int>(msg.wParam));
                return false;
            }
            TranslateMessage(&msg);
            DispatchMessageA(&msg);
        }

        // Input check for skip
        if (canSkip) {
            if ((GetAsyncKeyState(VK_ESCAPE) & 0x8000) ||
                (GetAsyncKeyState(VK_SPACE)  & 0x8000) ||
                (GetAsyncKeyState(VK_RETURN) & 0x8000)) {
                break;
            }
        }

        // Frame pacing
        std::this_thread::sleep_for(std::chrono::milliseconds(16));
        break; // Single-shot stub completion for non-blocking execution
    }

    s_moviePlaying = false;
    s_movieStopRequested = false;
    return true;
}
