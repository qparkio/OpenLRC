#pragma once
#include "GameNativeShaderBuffer.h"
#include <memory>

namespace lrc::game {
class GameProcessFoundation;
class GameProcessWheelEffects;
class GameLegacyMaterialTextureServices;
class GameProcessShaderMaterials;

//Original004cd0cd..004cd351 GPU preparation and004cc602..004cc6fb
//lifetime. Renderer00931a68 is borrowed from the sole CPU WheelEffects owner;
//this object owns only material00931a6c/element00931a70. All texture IDs,
//driver resources/declarations and DObjects use the existing canonical owners.
class GameProcessWheelEffectsGpu final {
public:
    GameProcessWheelEffectsGpu(GameProcessFoundation&,GameProcessWheelEffects&,
        GameNativeShaderBufferServices&,GameLegacyMaterialTextureServices&,
        GameProcessShaderMaterials&);
    ~GameProcessWheelEffectsGpu();
    GameProcessWheelEffectsGpu(const GameProcessWheelEffectsGpu&)=delete;
    GameProcessWheelEffectsGpu& operator=(const GameProcessWheelEffectsGpu&)=delete;
    void InitializeScene(const char* filename); //CPU prefix then genuine GPU tail
    void Shutdown(); //normally invoked by WheelEffects after its CPU pools
    bool Initialized() const noexcept; //buffer/material/element only,not World/Car/scene
    NativeGameShaderBuffer* Buffer() const noexcept;
    NativeGameShaderMaterial*& Material() noexcept; //sole00931a6c
    NativeGameShaderElement*& Element() noexcept; //sole00931a70
private:
    struct Storage;
    std::unique_ptr<Storage> storage_;
};
}
