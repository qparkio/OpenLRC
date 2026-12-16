#pragma once
#include "GameProcessVehicleEffectProperties.h"
#include <memory>

namespace lrc::foundation { struct FileHandle; }
namespace lrc::game {
class GameProcessVehicleEffectPrototypes;
struct NativeVehicleEffectCurve;

// Actual00A0CC20, all30 x86 thiscall slots. Individual signatures/RET widths
// are recorded by offset; +04 is release004B3F04, NOT a query/editor Ensure.
struct NativeVehicleEffectPropertyMethods { std::uintptr_t slots[30]; };
struct NativeVehicleEffectPropertyObserverMethods {
    void (__thiscall* changed)(void* observer,NativeVehicleEffectPropertyBlockData*);
};
struct NativeVehicleEffectPropertyObserver {
    const NativeVehicleEffectPropertyObserverMethods* methods;
};

// Full gaming PBlock methods/IO on the SAME allocation/lifetime Properties
// owner and Curves values. Original controller+30 remains null for game FX.
// Ensure-editor00775414 is outside this table and needs its genuine UI owner;
// this component never publishes that editor or the effect singleton/module.
class GameProcessVehicleEffectPBlocks final {
public:
    GameProcessVehicleEffectPBlocks(GameProcessFoundation&,
        GameProcessVehicleEffectProperties&,GameProcessVehicleEffectCurves&,
        GameProcessVehicleEffectPrototypes&);
    ~GameProcessVehicleEffectPBlocks();
    GameProcessVehicleEffectPBlocks(const GameProcessVehicleEffectPBlocks&)=delete;
    GameProcessVehicleEffectPBlocks& operator=(const GameProcessVehicleEffectPBlocks&)=delete;
    void Activate();
    void Shutdown(); //before Properties/Curves/Prototypes/Foundation
    bool Active() const noexcept;
    static GameProcessVehicleEffectPBlocks& Required();
    NativeVehicleEffectPropertyBlockData* Create(const NativeScoreString&);
    NativeVehicleEffectPropertyBlockData* Destroy(NativeVehicleEffectPropertyBlockData*,
        std::uint32_t flags=1); //00773948: flags0 retains dead raw reservation
    const NativeVehicleEffectPropertyMethods& Methods() const noexcept;
    void Validate(const NativeVehicleEffectPropertyBlockData&) const;
    std::uint32_t LiveBlocks() const noexcept;
    std::int32_t Read(NativeVehicleEffectPropertyBlockData&,foundation::FileHandle&); //00774A9C
    std::int32_t Write(const NativeVehicleEffectPropertyBlockData&,foundation::FileHandle&); //00774638
    void Notify(NativeVehicleEffectPropertyBlockData&); //007766D0, borrowed observer+00
private:
    struct State;
    std::unique_ptr<State> state_;
};
static_assert(sizeof(NativeVehicleEffectPropertyMethods)==0x78);
static_assert(sizeof(NativeVehicleEffectPropertyObserver)==4);
}
