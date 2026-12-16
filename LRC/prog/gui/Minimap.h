// ============================================================================
// LRC Engine - Minimap Radar & HUD Subsystem
// Original File: LRC\prog\gui\Minimap.h
// Virtual Address Range: 0x005385B8 - 0x0053E9F0
// ============================================================================

#pragma once

#ifndef NOMINMAX
#define NOMINMAX
#endif

#include <windows.h>
#include <cstdint>
#include <string>
#include <vector>
#include "dagor_types.h"
#include "dagor_math.h"
#include "../Traffic/TrafficImpl.h"

// ----------------------------------------------------------------------------
// Minimap Checkpoint Icon Record
// ----------------------------------------------------------------------------
struct MinimapCheckpoint {
    Point3   pos;
    uint32_t color;
    bool     passed;
    bool     isFinish;

    MinimapCheckpoint()
        : pos(0.0f, 0.0f, 0.0f)
        , color(0xFFFFFF00)
        , passed(false)
        , isFinish(false)
    {}
};

// ----------------------------------------------------------------------------
// Minimap Visual Component (VA: 0x0053A4A5 - 0x0053D2D2)
// ----------------------------------------------------------------------------
class MinimapVisual {
public:
    std::string m_texFilename;
    Point3      m_worldMin;
    Point3      m_worldMax;
    float       m_minScale;
    float       m_maxScale;
    float       m_currentScale;
    Point3      m_playerPos;
    float       m_playerHeading;
    bool        m_visible;
    bool        m_rotateWithPlayer;
    uint32_t    m_playerColor;

    Tab<TrafficMinimapMarker>  m_trafficMarkers;
    std::vector<MinimapCheckpoint> m_checkpoints;

    MinimapVisual();
    virtual ~MinimapVisual();

    virtual bool init(const char* blkFileName = nullptr);
    virtual void close();
    virtual void update(float dt, const Point3& playerPos, float heading, float speedKmh);
    virtual void render();

    void setPlayerColor(uint32_t color) { m_playerColor = color; }
    void setRotateWithPlayer(bool rotate) { m_rotateWithPlayer = rotate; }
    void addCheckpoint(const Point3& pos, bool isFinish = false);
    void clearCheckpoints() { m_checkpoints.clear(); }
    void setCheckpointPassed(size_t index, bool passed);

    Point3 worldToMinimap(const Point3& worldPos) const;
};

// ----------------------------------------------------------------------------
// GameGui Helper API (VA: 0x0053927B)
// ----------------------------------------------------------------------------
namespace GameGui {
    void quitDlg();
    void quitRace();
    uint32_t getPlayerGUIColor();
    void showPlaylist();
    void setupControls();
    void setupSound();
    void replayRace();
    bool isSoundOn();
}

// Global Minimap API
bool minimap_init(const char* cfgPath = nullptr);
void minimap_close();
void minimap_update(float dt, const Point3& playerPos, float heading, float speedKmh);
void minimap_render();
MinimapVisual* get_minimap();
