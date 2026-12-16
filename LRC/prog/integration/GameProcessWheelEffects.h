#pragma once
#include "game/GameVehicleWheelEffects.h"
#include "recovery/foundation_datablock.h"
#include <memory>

namespace lrc::game {
class GameProcessFoundation;
class GameProcessWheelEffectsGpu;
struct NativePhysicalWheelRenderOwner;

struct NativeWheelEffectConfigurationState {
    std::uint8_t& currentEnabled; //0092a7d4
    std::uint8_t& otherEnabled; //0092a7d8
    float& currentPower; //0092a7dc
    float& otherPower; //0092a7e0
    float& horizontalAngle; //0092a7e4,native stored representation
    float& verticalAngle; //0092a7e8
    float& visibleDistance; //0092a7d0,borrow this same cell in PhysicalRuntime
};

//Actual wheel-effect pools/configuration. Creating/disposing effect0x44 and
//its0x50 storage is CPU work. This owner does not claim that the independent
//renderer/material-element tail004cd0cd..004cd381 is composed.
class GameProcessWheelEffects final {
public:
    explicit GameProcessWheelEffects(GameProcessFoundation&);
    ~GameProcessWheelEffects();
    GameProcessWheelEffects(const GameProcessWheelEffects&)=delete;
    GameProcessWheelEffects& operator=(const GameProcessWheelEffects&)=delete;
    void Activate(); //captures all three native CRT009b6a30 Tab allocators
    static GameProcessWheelEffects& Required();
    void ReleaseScene(); //004cc518; retain active CRT/service bindings for the next scene
    void Shutdown(); //after physical cars; before Foundation memory shutdown
    bool Active() const noexcept;
    GameVehicleWheelEffects& Effects() noexcept;
    NativeWheelEffectConfigurationState ConfigurationState() noexcept;
    NativePhysicalWheelRenderOwner*& Renderer() noexcept; //sole00931a68,BSS0
    void BindGpuOwner(GameProcessWheelEffectsGpu&); //same renderer cell, no readiness claim
    bool LoadConfiguration(const char* filename); //actual BLK,CPU prefix only
    void LoadConfiguration(const foundation::DataBlock&); //004cce8b..004cd0cd
    const char* TextureName() const noexcept; //host-retained004cd096 descriptor,not a resource handle
    void InitializeScene(const char* filename); //genuine GPU tail requires its bound native owner
private:
    friend class GameProcessWheelEffectsGpu;
    void UnbindGpuOwner(GameProcessWheelEffectsGpu&) noexcept;
    struct Storage;
    std::unique_ptr<Storage> storage_;
};
}
