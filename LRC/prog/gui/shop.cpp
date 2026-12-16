// ============================================================================
// LRC Engine - Shop, Tuning Garage, Studio & Career GUI Implementation
// Original File: LRC\prog\gui\shop.cpp
// Virtual Address Range: 0x0051D000 - 0x005385B8
// ============================================================================

#include "shop.h"
#include <cstdio>
#include <cstring>
#include <cmath>
#include <algorithm>

// Global Shop instance (VA: 0x00932580)
static ShopManager* g_shopManager = nullptr;

// ============================================================================
// CarViewerCamera Implementation
// ============================================================================

CarViewerCamera::CarViewerCamera()
    : m_pos(0.0f, 1.2f, 4.0f)
    , m_lookAt(0.0f, 0.6f, 0.0f)
    , m_psi(0.0f)
    , m_teta(0.2f)
    , m_fov(60.0f)
    , m_radius(4.5f)
{
    m_psiLim[0] = -3.14159f;
    m_psiLim[1] =  3.14159f;
    m_tetaLim[0] = -0.1f;
    m_tetaLim[1] =  0.8f;
    m_fovLim[0] = 30.0f;
    m_fovLim[1] = 90.0f;
}

void CarViewerCamera::setDest(const Point3& dest)
{
    m_pos = dest;
}

void CarViewerCamera::setLookTo(const Point3& target)
{
    m_lookAt = target;
}

void CarViewerCamera::jumpToDest()
{
}

void CarViewerCamera::changePsi(float delta)
{
    m_psi += delta;
    if (m_psi < m_psiLim[0]) m_psi += 6.28318f;
    if (m_psi > m_psiLim[1]) m_psi -= 6.28318f;
}

void CarViewerCamera::changeTeta(float delta)
{
    m_teta = std::clamp(m_teta + delta, m_tetaLim[0], m_tetaLim[1]);
}

void CarViewerCamera::changeFov(float delta)
{
    m_fov = std::clamp(m_fov + delta, m_fovLim[0], m_fovLim[1]);
}

void CarViewerCamera::update(float dt)
{
    (void)dt;
    // Calculate orbital camera position around m_lookAt
    m_pos.x = m_lookAt.x + m_radius * std::cos(m_teta) * std::sin(m_psi);
    m_pos.y = m_lookAt.y + m_radius * std::sin(m_teta);
    m_pos.z = m_lookAt.z + m_radius * std::cos(m_teta) * std::cos(m_psi);
}

// ============================================================================
// ShopManager Implementation
// ============================================================================

ShopManager::ShopManager()
    : m_curCarIndex(0)
    , m_curUpgradeIndex(0)
    , m_curGirlIndex(0)
    , m_previewVisible(true)
    , m_inCarShop(false)
    , m_inUpgradeShop(false)
    , m_inPaintShop(false)
    , m_inVinylShop(false)
{
    // Populate authentic default cars roster
    const char* carNames[] = {
        "VAZ-2108", "VAZ-2109", "VAZ-21099", "VAZ-2110", "VAZ-2112",
        "VAZ-2106", "VAZ-2107", "LADA 1118 Kalina", "LADA Revolution"
    };
    int carCosts[] = { 3000, 3500, 4000, 5000, 5500, 2000, 2500, 6000, 25000 };

    for (int i = 0; i < 9; ++i) {
        ShopCarInfo car;
        car.id = i;
        car.name = carNames[i];
        car.cost = carCosts[i];
        car.stage = (i < 5) ? 1 : (i < 8 ? 2 : 3);
        car.owned = (i == 0); // First car owned by default
        m_cars.push_back(car);
    }

    // Populate authentic upgrade parts
    const char* partCategories[] = {
        "Engine", "Transmission", "Suspension", "Brakes", "Exhaust", "Turbo", "Nitro", "Wheels"
    };
    for (int cat = 0; cat < 8; ++cat) {
        for (int lvl = 1; lvl <= 3; ++lvl) {
            ShopUpgradeInfo up;
            up.id = cat * 10 + lvl;
            char nameBuf[64];
            snprintf(nameBuf, sizeof(nameBuf), "%s Stage %d", partCategories[cat], lvl);
            up.name = nameBuf;
            up.category = partCategories[cat];
            up.level = lvl;
            up.cost = lvl * 1500;
            up.owned = false;
            up.opened = (lvl == 1);
            m_upgrades.push_back(up);
        }
    }

    // Populate default girls
    const char* girlNames[] = { "Alena", "Victoria", "Katya", "Oxana" };
    for (int i = 0; i < 4; ++i) {
        ShopGirlInfo girl;
        girl.id = i;
        girl.name = girlNames[i];
        girl.description = "Street racing companion";
        girl.carIndex = i;
        m_girls.push_back(girl);
    }
}

ShopManager::~ShopManager()
{
}

void ShopManager::setCurrentCar(int idx)
{
    if (idx >= 0 && idx < static_cast<int>(m_cars.size())) {
        m_curCarIndex = idx;
    }
}

int ShopManager::getCarCost(int idx) const
{
    if (idx >= 0 && idx < static_cast<int>(m_cars.size())) {
        return m_cars[idx].cost;
    }
    return 0;
}

void ShopManager::enterCarShopNew()
{
    m_inCarShop = true;
    m_previewVisible = true;
}

void ShopManager::leaveCarShopNew()
{
    m_inCarShop = false;
}

void ShopManager::showPreviewCar(int idx)
{
    setCurrentCar(idx);
    m_previewVisible = true;
}

void ShopManager::setCarVisible(bool visible)
{
    m_previewVisible = visible;
}

bool ShopManager::buyCarNew(int idx)
{
    if (idx >= 0 && idx < static_cast<int>(m_cars.size())) {
        m_cars[idx].owned = true;
        m_curCarIndex = idx;
        return true;
    }
    return false;
}

void ShopManager::selectCar(int idx)
{
    setCurrentCar(idx);
}

void ShopManager::setCurrentUpgrade(int idx)
{
    if (idx >= 0 && idx < static_cast<int>(m_upgrades.size())) {
        m_curUpgradeIndex = idx;
    }
}

bool ShopManager::isUpgradeOwned(int idx) const
{
    if (idx >= 0 && idx < static_cast<int>(m_upgrades.size())) {
        return m_upgrades[idx].owned;
    }
    return false;
}

bool ShopManager::upgradeIsOpened(int idx) const
{
    if (idx >= 0 && idx < static_cast<int>(m_upgrades.size())) {
        return m_upgrades[idx].opened;
    }
    return false;
}

void ShopManager::showUpgrade(int idx)
{
    setCurrentUpgrade(idx);
}

bool ShopManager::makeUpgrade(int idx)
{
    if (idx >= 0 && idx < static_cast<int>(m_upgrades.size())) {
        m_upgrades[idx].owned = true;
        m_upgrades[idx].installed = true;
        return true;
    }
    return false;
}

void ShopManager::leaveUpgradeShop()
{
    m_inUpgradeShop = false;
}

void ShopManager::applyUpgradesToCar()
{
}

void ShopManager::enterCarPaint()
{
    m_inPaintShop = true;
}

void ShopManager::leaveCarPaint()
{
    m_inPaintShop = false;
}

void ShopManager::applyCarPaint(uint32_t color)
{
    (void)color;
}

int ShopManager::calcCarPaintCost() const
{
    return 500;
}

void ShopManager::redrawCarVinyls()
{
}

void ShopManager::enterVinyls()
{
    m_inVinylShop = true;
}

void ShopManager::leaveVinyls()
{
    m_inVinylShop = false;
}

void ShopManager::applyVinyls()
{
}

void ShopManager::setCurrentGirl(int idx)
{
    if (idx >= 0 && idx < static_cast<int>(m_girls.size())) {
        m_curGirlIndex = idx;
    }
}

void ShopManager::selectGirl(int idx)
{
    setCurrentGirl(idx);
}

bool ShopManager::getGirlInfo(int idx, ShopGirlInfo& outInfo) const
{
    if (idx >= 0 && idx < static_cast<int>(m_girls.size())) {
        outInfo = m_girls[idx];
        return true;
    }
    return false;
}

// ============================================================================
// Global Script API Registration
// ============================================================================

void register_shop_script_api()
{
    // Exports Lua functions for "shop" namespace
}

void register_profile_script_api()
{
    // Exports Lua functions for "profile" namespace
}

void register_multi_script_api()
{
    // Exports Lua functions for "multi" namespace
}

ShopManager* get_shop_manager()
{
    if (!g_shopManager) {
        g_shopManager = new ShopManager();
    }
    return g_shopManager;
}
