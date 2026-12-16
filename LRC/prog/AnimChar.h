// ============================================================================
// LRC Engine - Spectator & Character Skeletal Animation Subsystem
// Original File: LRC\prog\AnimChar.h
// Virtual Address Range: 0x00423EDE - 0x004278AE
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

// ----------------------------------------------------------------------------
// Character Animation States
// ----------------------------------------------------------------------------
enum AnimCharState {
    ANIM_CHAR_IDLE  = 0,
    ANIM_CHAR_CHEER = 1,
    ANIM_CHAR_CLAP  = 2,
    ANIM_CHAR_WAVE  = 3
};

// ----------------------------------------------------------------------------
// Spectator / Pedestrian World Instance
// ----------------------------------------------------------------------------
struct SpectatorInstance {
    Point3        pos;
    Point3        heading;
    std::string   charClass;
    AnimCharState state;
    float         animTime;
    float         animSpeed;
    bool          active;

    SpectatorInstance();
};

// ----------------------------------------------------------------------------
// AnimCharManager - Gaijin AnimChar2 Spectators Manager
// ----------------------------------------------------------------------------
class AnimCharManager {
public:
    static AnimCharManager* getInstance();

    std::vector<SpectatorInstance> m_characters;
    bool                           m_initialized;

    AnimCharManager();
    ~AnimCharManager();

    bool init(const char* cfgPath = "resources/Spectators/classes.cfg");
    void close();

    int  addChar(const Point3& pos, const Point3& heading, const char* charClass = "spectator_m");
    void removeChar(int index);
    void clearChars();

    void update(float dt);
    void render(const Point3& cameraPos);

private:
    static AnimCharManager* s_instance;
};

// ----------------------------------------------------------------------------
// Global Engine API Declarations
// ----------------------------------------------------------------------------
bool animchar_init(const char* cfgPath = "resources/Spectators/classes.cfg");
void animchar_close();
int  animchar_add(const Point3& pos, const Point3& heading, const char* charClass = "spectator_m");
void animchar_update(float dt);
void animchar_render(const Point3& cameraPos);
AnimCharManager* get_animchar();
