#pragma once

#include "game/GameVehicleEffectServices.h"
#include "recovery/foundation_lifecycle.h"
#include <memory>

namespace lrc::game {
class GameProcessFoundation;
class GameProcessVehicleEffectPrototypes;
struct NativeVehicleEffectRuntimeInterface;

// Sole class-list Tab009A1A10..1F and cold module cell009A1A20. The list
// contains addresses of contiguous four-byte prototype OBJECTS, not a copied
// array of prototype pointer values. Their method tables remain borrowed.
// This owner does not publish the eight-slot interface0092D940, register a
// module with Foundation.Modules(), or initialize Dust/Trash entities.
class GameProcessVehicleEffectClasses final {
public:
    GameProcessVehicleEffectClasses(GameProcessFoundation&,
        GameProcessVehicleEffectPrototypes&);
    ~GameProcessVehicleEffectClasses();
    GameProcessVehicleEffectClasses(const GameProcessVehicleEffectClasses&)=delete;
    GameProcessVehicleEffectClasses& operator=(const GameProcessVehicleEffectClasses&)=delete;

    void Activate(); //006D1088: captured lazy manager2 and006D10E8 exit
    void Shutdown(); //before Foundation; borrowed prototypes are untouched
    bool Active() const noexcept; //CRT storage only, not emitter readiness
    static GameProcessVehicleEffectClasses& Required();

    ScoreNativeTable<NativeVehicleEffectPrototype*>& Classes();
    const ScoreNativeTable<NativeVehicleEffectPrototype*>& Classes() const;
    void RegisterBorrowed(NativeVehicleEffectPrototype* first,std::int32_t count); //006D0EE8
    std::uint8_t& RegistrationInitialized(); //sole009A19FC; native module init/shutdown owns its transitions
    const std::uint8_t& RegistrationInitialized() const;
    //Borrow the actual eight-slot singleton only. RegisterBorrowed performs
    //the native007A35F0 dispatch when009A19FC is1. No copied registry/flag.
    void BindRuntimeInterface(NativeVehicleEffectRuntimeInterface*);

    //006D1040 allocation/007A3224 constructor subset. virtualTable009FEEA0
    //is an original identity token, NOT a callable host/native method table.
    //Native007A2CAC registration stays unavailable until the full eight-slot
    //interface and all six00435F68 registrars have genuine owners.
    foundation::ModuleRecord& EnsureModuleRecord();
    const foundation::ModuleRecord* ModuleRecordView() const noexcept;

private:
    struct State;
    std::unique_ptr<State> state_;
};
}
