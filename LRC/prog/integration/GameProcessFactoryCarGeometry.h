#pragma once

#include "GameProcessFactoryCarAttachedHelpers.h"
#include <memory>

namespace lrc::game {
class GameProcessFoundation;
class GameVehicleFactory;
class FactoryCarVisualStorage;
class FactoryCarSegmentGeometryStorage;

// Original00565840 body/segment links only. The same mutable native Car
// reservation, Attached/Core leases, resources and Foundation outlive this
// lease. Native Tab backing belongs to the Car, not to this scoped suffix.
class FactoryCarBodyLinkStorage final {
public:
    ~FactoryCarBodyLinkStorage();
    FactoryCarBodyLinkStorage(const FactoryCarBodyLinkStorage&) = delete;
    FactoryCarBodyLinkStorage& operator=(const FactoryCarBodyLinkStorage&) = delete;
    bool HelperBodyLinksPrepared() const noexcept;
    std::int32_t AddedBodyCount() const noexcept;
    std::int32_t AddedIndexCount() const noexcept;
    const NativePhysicalFactoryCar* CarStorage() const noexcept;
    // Clear initialized geometry first, then Visual, then this lease,
    // Attached, Core, and finally the body/wheel preparation owner.
    // Restores original body bytes/index prefixes and logical counts;
    // retained native capacity is released by the real Car destructor.
    void Clear();
private:
    friend class GameProcessFactoryCarGeometry;
    friend class FactoryCarSegmentGeometryStorage;
    struct State;
    explicit FactoryCarBodyLinkStorage(std::unique_ptr<State>) noexcept;
    std::unique_ptr<State> state_;
};

// Original selected-segment fallback,004710BC for every segment and the
//005600BD..0056012D constraint kernel. These are prepared DATA, not a World,
// active Car, effects/event sink, controller, or a complete constructor.
class FactoryCarSegmentGeometryStorage final {
public:
    ~FactoryCarSegmentGeometryStorage();
    FactoryCarSegmentGeometryStorage(const FactoryCarSegmentGeometryStorage&) = delete;
    FactoryCarSegmentGeometryStorage& operator=(const FactoryCarSegmentGeometryStorage&) = delete;
    bool SegmentGeometryPrepared() const noexcept;
    std::int32_t SegmentCount() const noexcept;
    std::int32_t ConstraintCount() const noexcept;
    const NativePhysicalFactoryCar* CarStorage() const noexcept;
    // Restore geometry and index order before releasing the borrowed real
    // Visual lease; BodyLinks can then restore its earlier DATA independently.
    void Clear();
private:
    friend class GameProcessFactoryCarGeometry;
    struct State;
    explicit FactoryCarSegmentGeometryStorage(std::unique_ptr<State>) noexcept;
    std::unique_ptr<State> state_;
};

// Reusable per-call component; no singleton Car or duplicate scene state.
// The full original preparation also constructs EventSink00570684 between
// Attached and BodyLinks. This independent DATA slice never claims that sink
// or PostInitializePhysicalFactoryEffects has executed.
class GameProcessFactoryCarGeometry final {
public:
    GameProcessFactoryCarGeometry(GameProcessFoundation&, GameVehicleFactory&) noexcept;
    std::unique_ptr<FactoryCarBodyLinkStorage> PrepareHelperBodyLinks(
        FactoryCarAttachedHelperStorage&);
    std::unique_ptr<FactoryCarSegmentGeometryStorage> InitializeSegmentsAndConstraints(
        FactoryCarBodyLinkStorage&, const FactoryCarVisualStorage&);
private:
    GameProcessFoundation& foundation_;
    GameVehicleFactory& factory_;
};
}
