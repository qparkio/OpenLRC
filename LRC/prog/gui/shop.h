// ============================================================================
// LRC Engine - Shop, Tuning Garage, Studio & Career GUI Subsystem
// Original File: LRC\prog\gui\shop.h
// Virtual Address Range: 0x0051D000 - 0x005385B8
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
// Car Dealership Shop Models
// ----------------------------------------------------------------------------
struct ShopCarInfo {
    int         id;
    std::string name;
    std::string modelRes;
    int         cost;
    int         stage;
    bool        owned;

    ShopCarInfo() : id(0), cost(0), stage(1), owned(false) {}
};

// ----------------------------------------------------------------------------
// Tuning Upgrades & Parts
// ----------------------------------------------------------------------------
struct ShopUpgradeInfo {
    int         id;
    std::string name;
    std::string category;
    int         level;
    int         cost;
    bool        owned;
    bool        opened;
    bool        installed;

    ShopUpgradeInfo() : id(0), level(1), cost(0), owned(false), opened(true), installed(false) {}
};

// ----------------------------------------------------------------------------
// Girl / Companion Selection
// ----------------------------------------------------------------------------
struct ShopGirlInfo {
    int         id;
    std::string name;
    std::string description;
    std::string photoPath;
    int         carIndex;

    ShopGirlInfo() : id(0), carIndex(0) {}
};

// ----------------------------------------------------------------------------
// Car Viewer Camera & Animation
// ----------------------------------------------------------------------------
class CarViewerCamera {
public:
    Point3 m_pos;
    Point3 m_lookAt;
    float  m_psi;
    float  m_teta;
    float  m_fov;
    float  m_radius;
    float  m_psiLim[2];
    float  m_tetaLim[2];
    float  m_fovLim[2];

    CarViewerCamera();
    void setDest(const Point3& dest);
    void setLookTo(const Point3& target);
    void jumpToDest();
    void changePsi(float delta);
    void changeTeta(float delta);
    void changeFov(float delta);
    void update(float dt);
};

// ----------------------------------------------------------------------------
// Shop Manager Interface & Implementation
// ----------------------------------------------------------------------------
class ShopManager {
public:
    int                           m_curCarIndex;
    int                           m_curUpgradeIndex;
    int                           m_curGirlIndex;
    bool                          m_previewVisible;
    bool                          m_inCarShop;
    bool                          m_inUpgradeShop;
    bool                          m_inPaintShop;
    bool                          m_inVinylShop;
    CarViewerCamera               m_camera;
    std::vector<ShopCarInfo>      m_cars;
    std::vector<ShopUpgradeInfo>  m_upgrades;
    std::vector<ShopGirlInfo>     m_girls;

    ShopManager();
    ~ShopManager();

    // Car Dealership
    int  getNumCars() const { return static_cast<int>(m_cars.size()); }
    int  getCurrentCar() const { return m_curCarIndex; }
    void setCurrentCar(int idx);
    int  getCarCost(int idx) const;
    void enterCarShopNew();
    void leaveCarShopNew();
    void showPreviewCar(int idx);
    void setCarVisible(bool visible);
    bool buyCarNew(int idx);
    void selectCar(int idx);

    // Tuning Upgrades
    int  getNumCarUpgrades() const { return static_cast<int>(m_upgrades.size()); }
    void setCurrentUpgrade(int idx);
    int  getCurrentUpgrade() const { return m_curUpgradeIndex; }
    bool isUpgradeOwned(int idx) const;
    bool upgradeIsOpened(int idx) const;
    void showUpgrade(int idx);
    bool makeUpgrade(int idx);
    void leaveUpgradeShop();
    void applyUpgradesToCar();

    // Paint & Vinyls
    void enterCarPaint();
    void leaveCarPaint();
    void applyCarPaint(uint32_t color);
    int  calcCarPaintCost() const;
    void redrawCarVinyls();
    void enterVinyls();
    void leaveVinyls();
    void applyVinyls();

    // Girls / Companions
    int  getNumGirls() const { return static_cast<int>(m_girls.size()); }
    void setCurrentGirl(int idx);
    int  getCurrentGirl() const { return m_curGirlIndex; }
    void selectGirl(int idx);
    bool getGirlInfo(int idx, ShopGirlInfo& outInfo) const;
};

// ----------------------------------------------------------------------------
// Global GUI Script API Registration
// ----------------------------------------------------------------------------
void register_shop_script_api();
void register_profile_script_api();
void register_multi_script_api();
ShopManager* get_shop_manager();
