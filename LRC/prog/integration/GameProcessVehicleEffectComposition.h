#pragma once
#include <memory>
namespace lrc::game {
class GameProcessFoundation;class GameProcessVideo;
class GameProcessVehicleEffectClasses;class GameProcessVehicleEffectPrototypes;
class GameProcessVehicleEffectParticles;class GameProcessVehicleEffectParticleRenderer;
class GameProcessVehicleEffectParticleMaterial;
//Composes the real game particle families and canonical settings object.
//Owns the real canonical World frame module, with native update/cull/render code.
//Does not publish the separate generic editor/resource-factory singleton0092D940.
class GameProcessVehicleEffectComposition final {
public:
    GameProcessVehicleEffectComposition(GameProcessFoundation&,GameProcessVideo&,
        GameProcessVehicleEffectClasses&,GameProcessVehicleEffectPrototypes&,
        GameProcessVehicleEffectParticles&,GameProcessVehicleEffectParticleRenderer&,
        GameProcessVehicleEffectParticleMaterial&,unsigned& fogPipeline,unsigned& fogColor);
    ~GameProcessVehicleEffectComposition();
    void Activate();
    void RegisterTypes(); //six00435f68 registrars plus real registered renderer classes
    void InitializeWorld(); //actual native World302, same existing game render registry
    void ReleaseWorld(); //native entity/tag ownership, before particle entities/renderers
    void Shutdown(); //after ReleaseWorld, before classes/PBlocks/Foundation
    static GameProcessVehicleEffectComposition& Required();
private:
    struct State;std::unique_ptr<State> state_;
};
}
