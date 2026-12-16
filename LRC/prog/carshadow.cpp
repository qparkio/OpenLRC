// ============================================================================
// LRC Engine - Dynamic Vehicle Shadow & Underglow Neon Subsystem Implementation
// Original File: LRC\prog\carshadow.cpp
// Virtual Address Range: 0x0042B755 - 0x0042E701
// ============================================================================

#include "carshadow.h"
#include <cstdio>
#include <cstring>
#include <cmath>
#include <algorithm>

CarShadowRenderer* CarShadowRenderer::s_instance = nullptr;

// ============================================================================
// CarShadowConfig Implementation
// ============================================================================

CarShadowConfig::CarShadowConfig()
    : enable(true)
    , ground_offset(0.02f)
    , shadow_texture("resources/tex/fx/carshadow.dds")
    , gradient_texture("resources/tex/fx/shadow_gradient.dds")
    , neon_texture("resources/tex/fx/neon_glow.dds")
{
}

bool CarShadowConfig::load(const char* cfgPath)
{
    if (!cfgPath) return false;

    FILE* fp = fopen(cfgPath, "rt");
    if (fp) {
        char line[256];
        bool inSection = false;
        while (fgets(line, sizeof(line), fp)) {
            if (strstr(line, "carshadows") != nullptr) {
                inSection = true;
            } else if (line[0] == '[') {
                inSection = false;
            } else if (inSection) {
                char k[64], v[128];
                if (sscanf(line, "%63[^=]=%127s", k, v) == 2) {
                    if (_stricmp(k, "shadows_enable") == 0) {
                        enable = (atoi(v) != 0);
                    } else if (_stricmp(k, "shadows_ground") == 0) {
                        ground_offset = static_cast<float>(atof(v));
                    }
                }
            }
        }
        fclose(fp);
    }
    return true;
}

// ============================================================================
// CarShadowRenderer Implementation
// ============================================================================

CarShadowRenderer* CarShadowRenderer::getInstance()
{
    if (!s_instance) {
        s_instance = new CarShadowRenderer();
    }
    return s_instance;
}

CarShadowRenderer::CarShadowRenderer()
    : m_initialized(false)
{
}

CarShadowRenderer::~CarShadowRenderer()
{
    close();
    if (s_instance == this) {
        s_instance = nullptr;
    }
}

bool CarShadowRenderer::init()
{
    m_config.load();
    m_initialized = true;
    return true;
}

void CarShadowRenderer::close()
{
    m_initialized = false;
}

// VA: 0x0042B9B0
void CarShadowRenderer::renderShadow(const TMatrix& carTm, float width, float length,
                                     float groundHeight, const Point3& groundNormal, float alpha)
{
    if (!m_initialized || !m_config.enable) return;

    Point3 carPos = carTm.m[3];
    float heightAboveGround = carPos.y - groundHeight;
    if (heightAboveGround < -0.5f || heightAboveGround > 4.0f) {
        return; // Car too high in the air or submerged
    }

    // Distance fade out: softer and fainter shadow when flying
    float heightFade = std::clamp(1.0f - (heightAboveGround / 3.0f), 0.0f, 1.0f);
    float finalAlpha = alpha * heightFade;
    if (finalAlpha < 0.01f) return;

    // Ground projection quad center
    Point3 shadowCenter = carPos;
    shadowCenter.y = groundHeight + m_config.ground_offset;

    // Alignment with ground normal and vehicle forward heading
    Point3 fwd = carTm.m[2];
    fwd.y = 0.0f;
    fwd.normalize();

    Point3 right = carTm.m[0];
    right.y = 0.0f;
    right.normalize();

    (void)groundNormal;
    (void)width;
    (void)length;
    (void)shadowCenter;
    (void)right;
    (void)fwd;
}

void CarShadowRenderer::renderNeon(const TMatrix& carTm, float width, float length,
                                   float groundHeight, uint32_t neonColor, float intensity)
{
    if (!m_initialized || intensity <= 0.01f) return;

    Point3 carPos = carTm.m[3];
    float heightAboveGround = carPos.y - groundHeight;
    if (heightAboveGround < -0.5f || heightAboveGround > 2.0f) return;

    (void)neonColor;
    (void)width;
    (void)length;
}

// ============================================================================
// Global Car Shadow API
// ============================================================================

bool carshadow_init()
{
    return CarShadowRenderer::getInstance()->init();
}

void carshadow_close()
{
    if (CarShadowRenderer::getInstance()) {
        CarShadowRenderer::getInstance()->close();
    }
}

void carshadow_render(const TMatrix& carTm, float width, float length,
                      float groundHeight, const Point3& groundNormal, float alpha)
{
    if (CarShadowRenderer::getInstance()) {
        CarShadowRenderer::getInstance()->renderShadow(carTm, width, length, groundHeight, groundNormal, alpha);
    }
}

void carshadow_render_neon(const TMatrix& carTm, float width, float length,
                           float groundHeight, uint32_t neonColor, float intensity)
{
    if (CarShadowRenderer::getInstance()) {
        CarShadowRenderer::getInstance()->renderNeon(carTm, width, length, groundHeight, neonColor, intensity);
    }
}

CarShadowRenderer* get_carshadow()
{
    return CarShadowRenderer::getInstance();
}
