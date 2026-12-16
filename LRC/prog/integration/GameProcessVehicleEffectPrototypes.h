#pragma once
#include "game/GameVehicleEffectServices.h"
#include <memory>

namespace lrc::game {
class GameProcessFoundation;

//One canonical prototype-group Tab009A1A00..0F. This is the actual registry
//storage prerequisite, not a published0092D940 interface or a particle World.
//Prototype objects and their full five-slot native methods remain borrowed.
//No Jeep/Dust/Trash prototype is manufactured or registered by this owner.
class GameProcessVehicleEffectPrototypes final {
public:
    explicit GameProcessVehicleEffectPrototypes(GameProcessFoundation&);
    ~GameProcessVehicleEffectPrototypes();
    GameProcessVehicleEffectPrototypes(const GameProcessVehicleEffectPrototypes&)=delete;
    GameProcessVehicleEffectPrototypes& operator=(const GameProcessVehicleEffectPrototypes&)=delete;

    void Activate(); //006D10B1 CRT: captured lazy manager2 allocator and006D1100 exit
    void Shutdown(); //before Foundation; borrowers stop using Groups() first
    bool Active() const noexcept; //CRT storage only; no effect/entity readiness
    static GameProcessVehicleEffectPrototypes& Required();

    ScoreNativeTable<NativeVehicleEffectPrototypeGroup*>& Groups();
    const ScoreNativeTable<NativeVehicleEffectPrototypeGroup*>& Groups() const;
    void RegisterBorrowed(NativeVehicleEffectPrototype*); //006D09C8; one group per call, duplicates retained
    NativeVehicleEffectPrototype* Find(const char*); //006D0C48; actual case-sensitive String search
    NativeVehicleEffectPrototype* FindClass(NativeVehicleEffectClassId); //006D0E5C; prototype+08 getter

private:
    struct State;
    std::unique_ptr<State> state_;
};
}
