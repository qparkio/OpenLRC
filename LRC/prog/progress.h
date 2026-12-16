// ============================================================================
// LRC Engine - Loading Progress Bar Subsystem
// Original File: LRC\prog\progress.h
// Virtual Address Range: 0x00437BBF - 0x00438DA1
// ============================================================================

#pragma once

#ifndef NOMINMAX
#define NOMINMAX
#endif

#include <windows.h>
#include <cstdint>
#include <string>
#include <vector>

// ----------------------------------------------------------------------------
// Loading Progress Bar API
// ----------------------------------------------------------------------------
namespace progressbar {
    // Starts progress bar for specified scene loading (VA: 0x00438570)
    void start_progress_bar(const char* sceneName, int numPoints = 10);

    // Advances to next progress checkpoint (VA: 0x00438A10)
    void progress_point(int ptIndex = -1);

    // Explicit progress percentage setter
    void set_progress(float percent);

    // Finishes progress bar and hides loading screen
    void end_progress_bar();

    float get_progress();
    bool  is_active();
}
