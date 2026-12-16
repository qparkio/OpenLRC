// ============================================================================
// LRC Engine - Minimap Radar & HUD Implementation
// Original File: LRC\prog\gui\Minimap.cpp
// Virtual Address Range: 0x005385B8 - 0x0053E9F0
// ============================================================================

#include "Minimap.h"
#include <cstdio>
#include <cstring>
#include <cmath>
#include <algorithm>

// Singleton Minimap instance
static MinimapVisual* g_minimap = nullptr;

// ============================================================================
// MinimapVisual Implementation
// ============================================================================

MinimapVisual::MinimapVisual()
    : m_worldMin(-2000.0f, -100.0f, -2000.0f)
    , m_worldMax( 2000.0f,  100.0f,  2000.0f)
    , m_minScale(150.0f)
    , m_maxScale(450.0f)
    , m_currentScale(250.0f)
    , m_playerHeading(0.0f)
    , m_visible(true)
    , m_rotateWithPlayer(true)
    , m_playerColor(0xFF00FF00) // Green
{
    m_playerPos = Point3(0.0f, 0.0f, 0.0f);
}

MinimapVisual::~MinimapVisual()
{
    close();
}

bool MinimapVisual::init(const char* blkFileName)
{
    if (blkFileName) {
        m_texFilename = blkFileName;
    } else {
        m_texFilename = "resources/gui/scripts/race/minimap.tga";
    }

    m_currentScale = m_minScale;
    return true;
}

void MinimapVisual::close()
{
    m_trafficMarkers.clear();
    m_checkpoints.clear();
}

void MinimapVisual::update(float dt, const Point3& playerPos, float heading, float speedKmh)
{
    (void)dt;
    m_playerPos = playerPos;
    m_playerHeading = heading;

    // Dynamically adjust zoom / scale based on speed (closer when slow, wider when fast)
    float speedRatio = std::clamp(speedKmh / 200.0f, 0.0f, 1.0f);
    float targetScale = m_minScale + (m_maxScale - m_minScale) * speedRatio;
    m_currentScale += (targetScale - m_currentScale) * 0.1f;

    // Fetch live traffic markers from the Traffic subsystem (VA: 0x00405D48 integration)
    traffic_get_minimap_markers(m_trafficMarkers);
}

Point3 MinimapVisual::worldToMinimap(const Point3& worldPos) const
{
    float dx = worldPos.x - m_playerPos.x;
    float dz = worldPos.z - m_playerPos.z;

    if (m_rotateWithPlayer) {
        float cosA = std::cos(-m_playerHeading);
        float sinA = std::sin(-m_playerHeading);
        float rx = dx * cosA - dz * sinA;
        float rz = dx * sinA + dz * cosA;
        dx = rx;
        dz = rz;
    }

    float normX = dx / m_currentScale;
    float normZ = dz / m_currentScale;
    return Point3(normX, 0.0f, normZ);
}

void MinimapVisual::render()
{
    if (!m_visible) return;

    // Draw background radar disc and track overlay
    // (Rendering commands in engine pipeline)

    // Render checkpoints
    for (size_t i = 0; i < m_checkpoints.size(); ++i) {
        const auto& cp = m_checkpoints[i];
        if (!cp.passed) {
            Point3 screenPos = worldToMinimap(cp.pos);
            (void)screenPos;
        }
    }

    // Render traffic dots (queried from TrafficImpl)
    for (size_t i = 0; i < m_trafficMarkers.size(); ++i) {
        const auto& marker = m_trafficMarkers[i];
        Point3 carPos = marker.tm.m[3];
        Point3 screenPos = worldToMinimap(carPos);
        (void)screenPos;
    }

    // Render player icon at center
    (void)m_playerColor;
}

void MinimapVisual::addCheckpoint(const Point3& pos, bool isFinish)
{
    MinimapCheckpoint cp;
    cp.pos = pos;
    cp.isFinish = isFinish;
    cp.color = isFinish ? 0xFFFF0000 : 0xFFFFFF00;
    cp.passed = false;
    m_checkpoints.push_back(cp);
}

void MinimapVisual::setCheckpointPassed(size_t index, bool passed)
{
    if (index < m_checkpoints.size()) {
        m_checkpoints[index].passed = passed;
    }
}

// ============================================================================
// GameGui Helper API Implementation
// ============================================================================

namespace GameGui {

void quitDlg()
{
}

void quitRace()
{
}

uint32_t getPlayerGUIColor()
{
    return 0xFF00FF00;
}

void showPlaylist()
{
}

void setupControls()
{
}

void setupSound()
{
}

void replayRace()
{
}

bool isSoundOn()
{
    return true;
}

} // namespace GameGui

// ============================================================================
// Global Minimap API
// ============================================================================

bool minimap_init(const char* cfgPath)
{
    if (!g_minimap) {
        g_minimap = new MinimapVisual();
    }
    return g_minimap->init(cfgPath);
}

void minimap_close()
{
    if (g_minimap) {
        delete g_minimap;
        g_minimap = nullptr;
    }
}

void minimap_update(float dt, const Point3& playerPos, float heading, float speedKmh)
{
    if (g_minimap) {
        g_minimap->update(dt, playerPos, heading, speedKmh);
    }
}

void minimap_render()
{
    if (g_minimap) {
        g_minimap->render();
    }
}

MinimapVisual* get_minimap()
{
    return g_minimap;
}
