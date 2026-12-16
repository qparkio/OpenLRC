// ============================================================================
// LRC Engine - Spectator & Character Skeletal Animation Implementation
// Original File: LRC\prog\AnimChar.cpp
// Virtual Address Range: 0x00423EDE - 0x004278AE
// ============================================================================

#include "AnimChar.h"
#include <cstdio>
#include <cstring>
#include <cmath>
#include <algorithm>

AnimCharManager* AnimCharManager::s_instance = nullptr;

// ============================================================================
// SpectatorInstance Implementation
// ============================================================================

SpectatorInstance::SpectatorInstance()
    : pos(0.0f, 0.0f, 0.0f)
    , heading(0.0f, 0.0f, 1.0f)
    , charClass("spectator_m")
    , state(ANIM_CHAR_IDLE)
    , animTime(0.0f)
    , animSpeed(1.0f)
    , active(false)
{
}

// ============================================================================
// AnimCharManager Implementation
// ============================================================================

AnimCharManager* AnimCharManager::getInstance()
{
    if (!s_instance) {
        s_instance = new AnimCharManager();
    }
    return s_instance;
}

AnimCharManager::AnimCharManager()
    : m_initialized(false)
{
}

AnimCharManager::~AnimCharManager()
{
    close();
    if (s_instance == this) {
        s_instance = nullptr;
    }
}

bool AnimCharManager::init(const char* cfgPath)
{
    (void)cfgPath;
    m_characters.clear();
    m_initialized = true;
    return true;
}

void AnimCharManager::close()
{
    clearChars();
    m_initialized = false;
}

// VA: 0x00427270 - addChar
int AnimCharManager::addChar(const Point3& pos, const Point3& heading, const char* charClass)
{
    if (!m_initialized) return -1;

    SpectatorInstance inst;
    inst.pos = pos;
    inst.heading = heading;
    inst.charClass = charClass ? charClass : "spectator_m";
    inst.state = ANIM_CHAR_IDLE;
    inst.animTime = 0.0f;
    inst.animSpeed = 1.0f;
    inst.active = true;

    m_characters.push_back(inst);
    return static_cast<int>(m_characters.size()) - 1;
}

void AnimCharManager::removeChar(int index)
{
    if (index >= 0 && index < static_cast<int>(m_characters.size())) {
        m_characters[index].active = false;
    }
}

void AnimCharManager::clearChars()
{
    m_characters.clear();
}

void AnimCharManager::update(float dt)
{
    if (!m_initialized) return;

    for (size_t i = 0; i < m_characters.size(); ++i) {
        SpectatorInstance& ch = m_characters[i];
        if (!ch.active) continue;

        ch.animTime += dt * ch.animSpeed;
    }
}

void AnimCharManager::render(const Point3& cameraPos)
{
    if (!m_initialized) return;

    for (size_t i = 0; i < m_characters.size(); ++i) {
        const SpectatorInstance& ch = m_characters[i];
        if (!ch.active) continue;

        float distSq = (ch.pos - cameraPos).lengthSq();
        if (distSq > (150.0f * 150.0f)) {
            continue; // Distance culling
        }

        // In Dagor Engine:
        // Evaluates bone pose using Gaijin anim_v20 AnimChar2 skeletal graph,
        // submits skinning matrix palette to hardware vertex shaders
    }
}

// ============================================================================
// Global Engine API
// ============================================================================

bool animchar_init(const char* cfgPath)
{
    return AnimCharManager::getInstance()->init(cfgPath);
}

void animchar_close()
{
    if (AnimCharManager::getInstance()) {
        AnimCharManager::getInstance()->close();
    }
}

int animchar_add(const Point3& pos, const Point3& heading, const char* charClass)
{
    return AnimCharManager::getInstance() ? AnimCharManager::getInstance()->addChar(pos, heading, charClass) : -1;
}

void animchar_update(float dt)
{
    if (AnimCharManager::getInstance()) {
        AnimCharManager::getInstance()->update(dt);
    }
}

void animchar_render(const Point3& cameraPos)
{
    if (AnimCharManager::getInstance()) {
        AnimCharManager::getInstance()->render(cameraPos);
    }
}

AnimCharManager* get_animchar()
{
    return AnimCharManager::getInstance();
}
