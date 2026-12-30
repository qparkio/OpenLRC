#pragma once

#include "GameProcessFactoryCarHelpers.h"
#include <array>
#include <memory>

namespace lrc::game {
class GameProcessFoundation;
class GameVehicleFactory;

// A lease of only original005652f0/005655b0 DATA. The borrowed body/wheel
// owner and Core lease outlive it. Clear Visual first, this lease second,
// Core third, and the partial Car last. It creates no SceneInstance/ActorRef,
// effect prototype, controller or World, and never transfers ownership.
class FactoryCarAttachedHelperStorage final {
public:
    ~FactoryCarAttachedHelperStorage();
    FactoryCarAttachedHelperStorage(const FactoryCarAttachedHelperStorage&) = delete;
    FactoryCarAttachedHelperStorage& operator=(const FactoryCarAttachedHelperStorage&) = delete;

    bool AttachedWindowHelpersPrepared() const noexcept;
    std::int32_t AddedCount() const noexcept;
    std::int32_t AddedShadowCount() const noexcept;
    std::int32_t AddedExhaustCount() const noexcept;
    const NativePhysicalFactoryCar* CarStorage() const noexcept;
    // Restore the suffix counts/aliases and raw window fields; retain native
    // captured Tab backing capacity for the actual Car/effects destructors.
    // Later consumers must release their references before this call.
    void Clear();

private:
    friend class GameProcessFactoryCarAttachedHelpers;
    FactoryCarAttachedHelperStorage(GameProcessFoundation&, FactoryCarCoreHelperStorage&,
        NativePhysicalFactoryCar&);
    void CaptureCompletedRange() noexcept;
    void CheckRange() const;

    GameProcessFoundation& foundation_;
    FactoryCarCoreHelperStorage& core_;
    NativePhysicalFactoryCar* car_;
    NativeVehicleImpactEffects* effects_;
    NativePhysicalCarPropertyStorage* property_;
    std::int32_t firstHelper_, endHelper_, firstShadow_, endShadow_, firstExhaust_, endExhaust_;
    NativeDriverTransformOwner *previousProjector_, *completedProjector_;
    NativeDriverTransformOwner* driver_;
    NativeDriverTransformOwner* engine_;
    NativeDriverTransformOwner* exhaust_;
    //004c98e8 leaves the windows unwritten. Copy bytes, never read their
    //uninitialized floats/ids or initialize fields absent from native ctor.
    std::array<unsigned char, 4 * 24> previousWindows_, completedWindows_;
    bool completed_ = false;
};

// Reusable component, receiving a different genuine prepared Car per call.
// Native prefix/suffix matching is preserved; shipped Revolution names such
// as FrontWindow_pos are not renamed into the Window_pos prefix contract.
class GameProcessFactoryCarAttachedHelpers final {
public:
    GameProcessFactoryCarAttachedHelpers(GameProcessFoundation&, GameVehicleFactory&) noexcept;
    std::unique_ptr<FactoryCarAttachedHelperStorage> PrepareAttachedWindowHelpers(
        FactoryCarCoreHelperStorage&);

private:
    GameProcessFoundation& foundation_;
    GameVehicleFactory& factory_;
};
}
