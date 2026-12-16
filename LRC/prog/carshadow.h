// ============================================================================
// LRC Engine - Dynamic Vehicle Shadow & Underglow Neon Subsystem
// Original File: LRC\prog\carshadow.h
// Virtual Address Range: 0x0042B755 - 0x0042E701
// ============================================================================

#pragma once

#ifndef NOMINMAX
#define NOMINMAX
#endif

#include <windows.h>
#include <cstdint>
#include <string>
#include "dagor_types.h"
#include "dagor_math.h"

// ----------------------------------------------------------------------------
// Car Shadow Configuration (VA: 0x0042C73A - 0x0042C824)
// ----------------------------------------------------------------------------
struct CarShadowConfig {
    bool        enable;
    float       ground_offset;
    std::string shadow_texture;
    std::string gradient_texture;
    std::string neon_texture;

    CarShadowConfig();
    bool load(const char* cfgPath = "resources/game/fx.cfg");
};

// ----------------------------------------------------------------------------
// CarShadowRenderer - Real-time Vehicle Shadow & Neon Projection (VA: 0x0042B9B0)
// ----------------------------------------------------------------------------
class CarShadowRenderer {
public:
    static CarShadowRenderer* getInstance();

    CarShadowConfig m_config;
    bool            m_initialized;

    CarShadowRenderer();
    ~CarShadowRenderer();

    bool init();
    void close();

    void renderShadow(const TMatrix& carTm, float width, float length,
                      float groundHeight, const Point3& groundNormal, float alpha = 1.0f);

    void renderNeon(const TMatrix& carTm, float width, float length,
                    float groundHeight, uint32_t neonColor, float intensity = 1.0f);

private:
    static CarShadowRenderer* s_instance;
};

// ----------------------------------------------------------------------------
// Global Car Shadow API
// ----------------------------------------------------------------------------
bool carshadow_init();
void carshadow_close();
void carshadow_render(const TMatrix& carTm, float width, float length,
                      float groundHeight, const Point3& groundNormal, float alpha = 1.0f);
void carshadow_render_neon(const TMatrix& carTm, float width, float length,
                           float groundHeight, uint32_t neonColor, float intensity = 1.0f);
CarShadowRenderer* get_carshadow();
