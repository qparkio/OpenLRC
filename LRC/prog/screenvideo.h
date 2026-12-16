// ============================================================================
// LRC Engine - In-Game Screen Video & Billboard Display Subsystem
// Original File: LRC\prog\screenvideo.h
// Virtual Address Range: 0x0040B564 - 0x004109BE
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
// Billboard Display Screen Item (Video sequence or still image slide)
// ----------------------------------------------------------------------------
struct ScreenVideoItem {
    std::string path;
    bool        isVideo;
    float       displayTime;

    ScreenVideoItem();
};

// ----------------------------------------------------------------------------
// ScreenVideoManager - Billboard Video Texture Updater
// ----------------------------------------------------------------------------
class ScreenVideoManager {
public:
    static ScreenVideoManager* getInstance();

    std::vector<ScreenVideoItem> m_items;
    int                          m_currentItem;
    float                        m_timer;
    float                        m_stillImageMaxTime;
    int                          m_screenTexId;
    bool                         m_initialized;

    ScreenVideoManager();
    ~ScreenVideoManager();

    bool init(const char* cfgPath = "resources/game/screenvideo.blk");
    void close();

    void update(float dt);
    void render();

    int getTextureId() const { return m_screenTexId; }

private:
    static ScreenVideoManager* s_instance;
};

// ----------------------------------------------------------------------------
// Global Engine API Declarations
// ----------------------------------------------------------------------------
bool screenvideo_init(const char* cfgPath = "resources/game/screenvideo.blk");
void screenvideo_close();
void screenvideo_update(float dt);
void screenvideo_render();
ScreenVideoManager* get_screen_video();
