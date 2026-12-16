// ============================================================================
// LRC Engine - Loading Progress Bar Implementation
// Original File: LRC\prog\progress.cpp
// Virtual Address Range: 0x00437BBF - 0x00438DA1
// ============================================================================

#include "progress.h"
#include <cstdio>
#include <cstring>
#include <algorithm>

static std::string        s_sceneName;
static std::vector<float> s_progPoints;
static int                s_curPoint = 0;
static float              s_currentPercent = 0.0f;
static bool               s_active = false;

namespace progressbar {

// VA: 0x00438570 - start_progress_bar
void start_progress_bar(const char* sceneName, int numPoints)
{
    s_sceneName = sceneName ? sceneName : "";
    int n = (numPoints > 0) ? numPoints : 10;

    s_progPoints.resize(n);
    for (int i = 0; i < n; ++i) {
        s_progPoints[i] = static_cast<float>(i + 1) / static_cast<float>(n);
    }

    s_curPoint = 0;
    s_currentPercent = 0.0f;
    s_active = true;
}

// VA: 0x00438A10 - progress_point
void progress_point(int ptIndex)
{
    if (!s_active) return;

    if (ptIndex >= 0) {
        s_curPoint = ptIndex;
    } else {
        s_curPoint++;
    }

    if (s_curPoint < static_cast<int>(s_progPoints.size())) {
        s_currentPercent = s_progPoints[s_curPoint];
    } else {
        s_currentPercent = 1.0f;
    }

    // In Dagor Engine:
    // Redraws splash loading screen, updates GUI progress bar gauge and processes windows messages
}

void set_progress(float percent)
{
    s_currentPercent = std::clamp(percent, 0.0f, 1.0f);
}

void end_progress_bar()
{
    s_currentPercent = 1.0f;
    s_active = false;
    s_progPoints.clear();
}

float get_progress()
{
    return s_currentPercent;
}

bool is_active()
{
    return s_active;
}

} // namespace progressbar
