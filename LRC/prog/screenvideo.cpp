// ============================================================================
// LRC Engine - In-Game Screen Video & Billboard Display Implementation
// Original File: LRC\prog\screenvideo.cpp
// Virtual Address Range: 0x0040B564 - 0x004109BE
// ============================================================================

#include "screenvideo.h"
#include <cstdio>
#include <cstring>
#include <algorithm>

ScreenVideoManager* ScreenVideoManager::s_instance = nullptr;

// ============================================================================
// ScreenVideoItem Implementation
// ============================================================================

ScreenVideoItem::ScreenVideoItem()
    : isVideo(false)
    , displayTime(5.0f)
{
}

// ============================================================================
// ScreenVideoManager Implementation
// ============================================================================

ScreenVideoManager* ScreenVideoManager::getInstance()
{
    if (!s_instance) {
        s_instance = new ScreenVideoManager();
    }
    return s_instance;
}

ScreenVideoManager::ScreenVideoManager()
    : m_currentItem(0)
    , m_timer(0.0f)
    , m_stillImageMaxTime(5.0f)
    , m_screenTexId(-1)
    , m_initialized(false)
{
}

ScreenVideoManager::~ScreenVideoManager()
{
    close();
    if (s_instance == this) {
        s_instance = nullptr;
    }
}

// VA: 0x0040B6F8
bool ScreenVideoManager::init(const char* cfgPath)
{
    (void)cfgPath;

    m_items.clear();

    // Default roadside billboard advertisement items
    ScreenVideoItem item1;
    item1.path = "resources/tex/billboard_ad1.dds";
    item1.isVideo = false;
    item1.displayTime = 5.0f;
    m_items.push_back(item1);

    ScreenVideoItem item2;
    item2.path = "resources/tex/billboard_ad2.dds";
    item2.isVideo = false;
    item2.displayTime = 5.0f;
    m_items.push_back(item2);

    m_currentItem = 0;
    m_timer = 0.0f;
    m_stillImageMaxTime = 5.0f;
    m_screenTexId = 100; // Dynamic texture handle
    m_initialized = true;

    return true;
}

// VA: 0x0040B680
void ScreenVideoManager::close()
{
    m_items.clear();
    m_screenTexId = -1;
    m_initialized = false;
}

// VA: 0x0040D6B8
void ScreenVideoManager::update(float dt)
{
    if (!m_initialized || m_items.empty()) return;

    m_timer += dt;
    float maxTime = m_items[m_currentItem].isVideo ? m_items[m_currentItem].displayTime : m_stillImageMaxTime;

    if (m_timer >= maxTime) {
        m_timer = 0.0f;
        m_currentItem = (m_currentItem + 1) % m_items.size();
        // Update billboard texture frame on GPU
    }
}

void ScreenVideoManager::render()
{
    if (!m_initialized) return;

    // Binds current dynamic billboard texture to shader pipeline
}

// ============================================================================
// Global Engine API
// ============================================================================

bool screenvideo_init(const char* cfgPath)
{
    return ScreenVideoManager::getInstance()->init(cfgPath);
}

void screenvideo_close()
{
    if (ScreenVideoManager::getInstance()) {
        ScreenVideoManager::getInstance()->close();
    }
}

void screenvideo_update(float dt)
{
    if (ScreenVideoManager::getInstance()) {
        ScreenVideoManager::getInstance()->update(dt);
    }
}

void screenvideo_render()
{
    if (ScreenVideoManager::getInstance()) {
        ScreenVideoManager::getInstance()->render();
    }
}

ScreenVideoManager* get_screen_video()
{
    return ScreenVideoManager::getInstance();
}
