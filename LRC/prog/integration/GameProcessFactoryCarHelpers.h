#pragma once

#include "game/GameVehicleResourceTypes.h"
#include <memory>

namespace lrc::game {
class GameProcessFoundation;
class GameVehicleFactory;
class GameProcessFactoryCarPreparation;

// A scoped lease of the core helper DATA appended to one borrowed Car storage.
// It owns no Car/model/World and must be cleared before that Car is destroyed.
// Its native records are exactly two matrices, not DObjects or ActorRefs.
class FactoryCarCoreHelperStorage final {
public:
    ~FactoryCarCoreHelperStorage();
    FactoryCarCoreHelperStorage(const FactoryCarCoreHelperStorage&) = delete;
    FactoryCarCoreHelperStorage& operator=(const FactoryCarCoreHelperStorage&) = delete;

    bool CoreHelpersPrepared() const noexcept;
    std::int32_t AddedCount() const noexcept;
    const NativePhysicalFactoryCar* CarStorage() const noexcept;
    // Restores count and the three pre-stage aliases. The native Tab retains
    // its captured allocator and capacity until the actual Car destructor.
    // No later helper stage may change this range while this lease owns it.
    void Clear();
    // Leave the records in the native Car's existing helper Tab, whose actual
    // 0048eb44 destructor owns them. This is ownership transfer, not readiness.
    void ReleaseToCarStorage();

private:
    friend class GameProcessFactoryCarHelpers;
    FactoryCarCoreHelperStorage(GameProcessFoundation&, NativePhysicalFactoryCar&);
    void CaptureCompletedRange() noexcept;
    void CheckRange() const;

    GameProcessFoundation& foundation_;
    NativePhysicalFactoryCar* car_;
    std::int32_t first_, end_;
    NativeDriverTransformOwner* previousDriver_;
    NativeDriverTransformOwner* previousEngine_;
    NativeDriverTransformOwner* previousExhaust_;
    NativeDriverTransformOwner* completedDriver_;
    NativeDriverTransformOwner* completedEngine_;
    NativeDriverTransformOwner* completedExhaust_;
    bool completed_ = false;
};

// Reusable composition for original0055fbd4..0055fe1a. Each call receives one
// genuine body/wheel-prepared Car and returns its separately scoped helper
// lifetime; different player/opponent Cars do not share per-Car state here.
// Only character, engine and first exhaust are prepared. Attached helpers,
// event sink, visual setup, effects and controller initialization come later.
class GameProcessFactoryCarHelpers final {
public:
    GameProcessFactoryCarHelpers(GameProcessFoundation&, GameVehicleFactory&) noexcept;
    std::unique_ptr<FactoryCarCoreHelperStorage> PrepareCoreHelpers(NativePhysicalFactoryCar&);
    //The preparation owner allocated its native reservation as mutable. Its
    //public const DATA view restricts general consumers; this explicit borrow
    //permits only the next original stage while that owner remains alive.
    std::unique_ptr<FactoryCarCoreHelperStorage> PrepareCoreHelpers(GameProcessFactoryCarPreparation&);

private:
    GameProcessFoundation& foundation_;
    GameVehicleFactory& factory_;
};
}
