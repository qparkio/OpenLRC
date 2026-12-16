#include "GameProcessFactoryCarGeometry.h"
#include "GameProcessFactoryCarVisual.h"
#include "GameProcessFoundation.h"
#include "game/GameVehicleFactoryLoaders.h"
#include "game/GameVehicleFactoryPreparation.h"
#include "game/GameTrackStorage.h"
#include <array>
#include <cstring>
#include <limits>
#include <stdexcept>
#include <string>
#include <vector>

namespace lrc::game {
namespace {
void CheckTab(std::int32_t capacity, std::int32_t count, const void* entries,
    NativeScoreAllocator* allocator, std::uint32_t stride) {
    if (!allocator || !allocator->methods || !allocator->methods->blockSize ||
        capacity < 0 || count < 0 || count > capacity ||
        static_cast<std::uint32_t>(capacity) > static_cast<std::uint32_t>((std::numeric_limits<std::int32_t>::max)()) / stride - 8)
        throw std::logic_error("Factory geometry requires an original captured native Tab header");
    if (!entries) {
        if (capacity || count)
            throw std::logic_error("Factory geometry requires the actual native Tab backing");
    } else if (allocator->methods->blockSize(allocator, entries) / stride != static_cast<std::uint32_t>(capacity)) {
        throw std::logic_error("Factory geometry rejects inconsistent native Tab capacity before mutation");
    }
}
void CheckCarTables(const NativePhysicalFactoryCar& car) {
    const auto& physical = car.base.base.base;
    const auto& bodies = physical.bodies;
    const auto& segments = physical.segments;
    CheckTab(bodies.capacity, bodies.count, bodies.entries, bodies.allocator, sizeof(NativeReplayBody));
    CheckTab(segments.capacity, segments.count, segments.entries, segments.allocator, sizeof(NativeReplaySegment));
    if (!segments.count || !bodies.count)
        throw std::logic_error("Factory geometry requires the genuinely loaded bodies and segments");
    for (auto at = 0; at < segments.count; ++at) {
        const auto& segment = segments.entries[at];
        CheckTab(segment.bodyIndexCapacity, segment.bodyIndexCount, segment.bodyIndices,
            segment.bodyIndexAllocator, sizeof(std::int32_t));
    }
}
//00565840 allocates its temporary body-to-segment map at the INITIAL body
//count. Reject incomplete prepared DATA before it could append a new mapped
//point outside that map. Original body/wheel loading already supplies these
//points. The original loader and its full FH3 unwind remain unchanged.
std::int32_t CheckPointNames(const NativePhysicalFactoryCar& car, const foundation::DataBlock& wheel) {
    std::int32_t possibleAdded = 0;
    const auto& physical = car.base.base.base;
    for (auto at = 0; at < wheel.BlockCount(); ++at) {
        const auto* block = wheel.GetBlock(at);
        if (!block || !block->BlockName() || std::strcmp(block->BlockName(), "wheel")) continue;
        const auto* suffix = block->GetStr("name", "");
        for (auto node = 0; node < block->BlockCount(); ++node) {
            const auto* point = block->GetBlock(node);
            const auto* prefix = point ? point->BlockName() : nullptr;
            if (!prefix || !std::strcmp(prefix, "suspension") ||
                !std::strcmp(prefix, "pt_al") || !std::strcmp(prefix, "pt_ah")) continue;
            const std::string name = std::string(prefix) + (suffix ? suffix : "");
            if (name.size() >= sizeof(NativeReplayBody::name))
                throw std::logic_error("Factory geometry rejects a point name exceeding the native32-byte body field");
            bool present = false;
            for (auto body = 0; body < physical.bodies.count; ++body) {
                if (!std::memchr(physical.bodies.entries[body].name, 0, sizeof(NativeReplayBody::name)))
                    throw std::logic_error("Factory geometry requires terminated original body names");
                if (!std::strcmp(physical.bodies.entries[body].name, name.c_str())) present = true;
            }
            if (present || point->GetReal("mass", 0) == 0) continue;
            const bool unlinked = !std::strcmp(prefix, "linkpt_c") || !std::strcmp(prefix, "linkpt_d");
            const std::string suspension = std::string("suspension") + (suffix ? suffix : "");
            for (auto segment = 0; !unlinked && segment < physical.segments.count; ++segment)
                if (!std::strcmp(track_storage::Text(physical.segments.entries[segment].name), suspension.c_str()))
                    throw std::logic_error("Factory body links require the original earlier loader's mapped suspension points");
            if (possibleAdded == (std::numeric_limits<std::int32_t>::max)() - physical.bodies.count)
                throw std::logic_error("Factory geometry point count exceeds the native table range");
            ++possibleAdded;
        }
    }
    return possibleAdded;
}
bool CompleteSceneMethods(const NativeActorSceneInstanceMethods* m) noexcept {
    return m && m->dispatch00 && m->flag04 && m->flag08 && m->releaseRenderOwner &&
        m->localMatrix && m->nodeMatrix && m->presentation && m->auxiliaryValue &&
        m->destroy && m->setLocalMatrix && m->lightingPosition && m->setPresentation &&
        m->updatePresentation && m->selectLevel && m->prepareRender && m->submitRender && m->submitSecondaryRender;
}
struct IndexSnapshot {
    NativeReplaySegment* segment;
    std::int32_t previousCount, completedCount;
    std::vector<std::int32_t> previous, completed;
    IndexSnapshot(NativeReplaySegment& value, std::int32_t maxAdded)
        : segment(&value), previousCount(value.bodyIndexCount), completedCount(previousCount),
          previous(previousCount), completed(static_cast<std::size_t>(previousCount) + maxAdded) {
        if (previousCount) std::memcpy(previous.data(), value.bodyIndices, previousCount * sizeof(std::int32_t));
    }
    void Capture() noexcept {
        completedCount = segment->bodyIndexCount;
        if (completedCount) std::memcpy(completed.data(), segment->bodyIndices, completedCount * sizeof(std::int32_t));
    }
    bool Unchanged() const noexcept {
        return segment->bodyIndexCount == completedCount &&
            (!completedCount || !std::memcmp(completed.data(), segment->bodyIndices, completedCount * sizeof(std::int32_t)));
    }
    void Restore() noexcept {
        if (previousCount) std::memcpy(segment->bodyIndices, previous.data(), previousCount * sizeof(std::int32_t));
        segment->bodyIndexCount = previousCount;
    }
};
//004710BC writes exactly these three disjoint ranges. Unknown/ctor-unwritten
//words are copied as bytes, never read as floats or synthesized as identity.
using SegmentBytes = std::array<unsigned char, 48 + 8 + 24>;
SegmentBytes CaptureSegment(const NativeReplaySegment& segment) noexcept {
    SegmentBytes result;
    std::memcpy(result.data(), &segment.captureTransform, 48);
    std::memcpy(result.data() + 48, &segment.weight, 8);
    std::memcpy(result.data() + 56, &segment.minimum, 24);
    return result;
}
void RestoreSegment(NativeReplaySegment& segment, const SegmentBytes& bytes) noexcept {
    std::memcpy(&segment.captureTransform, bytes.data(), 48);
    std::memcpy(&segment.weight, bytes.data() + 48, 8);
    std::memcpy(&segment.minimum, bytes.data() + 56, 24);
}
}

struct FactoryCarBodyLinkStorage::State {
    GameProcessFoundation& foundation;
    FactoryCarAttachedHelperStorage& attached;
    NativePhysicalFactoryCar* car;
    NativeReplaySegment* segments;
    std::int32_t segmentCount, previousBodyCount, completedBodyCount;
    void* previousSetup;
    std::vector<unsigned char> previousBodies, completedBodies;
    std::vector<IndexSnapshot> indices;
    bool completed = false, initializedGeometry = false;
    State(GameProcessFoundation& f, FactoryCarAttachedHelperStorage& a, NativePhysicalFactoryCar& c, std::int32_t possibleAdded)
        : foundation(f), attached(a), car(&c), segments(c.base.base.base.segments.entries),
          segmentCount(c.base.base.base.segments.count), previousBodyCount(c.base.base.base.bodies.count),
          completedBodyCount(previousBodyCount), previousSetup(c.base.base.base.setup),
          previousBodies(static_cast<std::size_t>(previousBodyCount) * sizeof(NativeReplayBody)),
          completedBodies((static_cast<std::size_t>(previousBodyCount) + possibleAdded) * sizeof(NativeReplayBody)) {
        std::memcpy(previousBodies.data(), c.base.base.base.bodies.entries, previousBodies.size());
        indices.reserve(segmentCount);
        for (auto at = 0; at < segmentCount; ++at) indices.emplace_back(segments[at], previousBodyCount);
    }
    void Capture() noexcept {
        completedBodyCount = car->base.base.base.bodies.count;
        std::memcpy(completedBodies.data(), car->base.base.base.bodies.entries,
            static_cast<std::size_t>(completedBodyCount) * sizeof(NativeReplayBody));
        for (auto& snapshot : indices) snapshot.Capture();
    }
    void CheckLive(bool data) const {
        if (&GameFoundationBridge::Required() != &foundation.Bridge() ||
            !attached.AttachedWindowHelpersPrepared() || attached.CarStorage() != car ||
            car->base.base.base.segments.entries != segments || car->base.base.base.segments.count != segmentCount)
            throw std::logic_error("Factory body links require their same live Foundation, Attached lease and native Car/segments");
        if (data && (car->base.base.base.bodies.count != completedBodyCount ||
            std::memcmp(completedBodies.data(), car->base.base.base.bodies.entries,
                static_cast<std::size_t>(completedBodyCount) * sizeof(NativeReplayBody))))
            throw std::logic_error("Clear later physical body consumers before restoring factory links");
        if (data) for (const auto& snapshot : indices) if (!snapshot.Unchanged())
            throw std::logic_error("Clear initialized geometry before restoring factory body index links");
    }
};
FactoryCarBodyLinkStorage::FactoryCarBodyLinkStorage(std::unique_ptr<State> value) noexcept : state_(std::move(value)) {}
FactoryCarBodyLinkStorage::~FactoryCarBodyLinkStorage() { Clear(); }
bool FactoryCarBodyLinkStorage::HelperBodyLinksPrepared() const noexcept { return state_ && state_->car && state_->completed; }
std::int32_t FactoryCarBodyLinkStorage::AddedBodyCount() const noexcept { return HelperBodyLinksPrepared() ? state_->completedBodyCount - state_->previousBodyCount : 0; }
std::int32_t FactoryCarBodyLinkStorage::AddedIndexCount() const noexcept {
    std::int32_t result = 0;
    if (HelperBodyLinksPrepared()) for (const auto& snapshot : state_->indices) result += snapshot.completedCount - snapshot.previousCount;
    return result;
}
const NativePhysicalFactoryCar* FactoryCarBodyLinkStorage::CarStorage() const noexcept { return state_ ? state_->car : nullptr; }
void FactoryCarBodyLinkStorage::Clear() {
    if (!state_ || !state_->car) return;
    auto& state = *state_;
    if (state.initializedGeometry || state.car->base.base.base.setup != state.previousSetup)
        throw std::logic_error("Clear initialized Geometry, then Visual, before factory BodyLinks");
    state.CheckLive(true);
    auto& bodies = state.car->base.base.base.bodies;
    std::memcpy(bodies.entries, state.previousBodies.data(), state.previousBodies.size());
    bodies.count = state.previousBodyCount;
    for (auto& snapshot : state.indices) snapshot.Restore();
    state.car = nullptr; state.completed = false;
}

struct FactoryCarSegmentGeometryStorage::State {
    GameProcessFoundation& foundation;
    FactoryCarBodyLinkStorage& links;
    const FactoryCarVisualStorage& visual;
    NativePhysicalFactoryCar* car;
    NativeFactoryVisualSetup* setup;
    std::vector<SegmentBytes> previous, completed;
    std::vector<IndexSnapshot> indices;
    NativePhysicalBodyConstraint* constraints;
    std::int32_t constraintCount;
    std::vector<std::array<unsigned char, 4>> previousLengths, completedLengths;
    std::uint32_t previousSelected, completedSelected;
    std::array<unsigned char, 4> previousCoefficient, completedCoefficient;
    bool prepared = false;
    State(GameProcessFoundation& f, FactoryCarBodyLinkStorage& l, const FactoryCarVisualStorage& v, NativePhysicalFactoryCar& c)
        : foundation(f), links(l), visual(v), car(&c), setup(v.Setup()),
          constraints(c.base.base.base.constraints.entries), constraintCount(c.base.base.base.constraints.count),
          previousLengths(constraintCount), completedLengths(constraintCount),
          previousSelected(c.base.base.base.replayParameter), completedSelected(previousSelected) {
        const auto& segments = c.base.base.base.segments;
        previous.reserve(segments.count); completed.resize(segments.count); indices.reserve(segments.count);
        for (auto at = 0; at < segments.count; ++at) {
            previous.push_back(CaptureSegment(segments.entries[at]));
            indices.emplace_back(segments.entries[at], 0);
        }
        for (auto at = 0; at < constraintCount; ++at) std::memcpy(previousLengths[at].data(), &constraints[at].length, 4);
        std::memcpy(previousCoefficient.data(), &segments.entries[0].coefficient19c, 4);
    }
    void Capture() noexcept {
        for (std::size_t at = 0; at < previous.size(); ++at) {
            completed[at] = CaptureSegment(*indices[at].segment); indices[at].Capture();
        }
        for (auto at = 0; at < constraintCount; ++at) std::memcpy(completedLengths[at].data(), &constraints[at].length, 4);
        completedSelected = car->base.base.base.replayParameter;
        std::memcpy(completedCoefficient.data(), &indices[0].segment->coefficient19c, 4);
    }
    void CheckLive() const {
        if (!links.HelperBodyLinksPrepared() || links.CarStorage() != car ||
            !visual.Prepared() || visual.CarStorage() != car || visual.Setup() != setup ||
            car->base.base.base.setup != setup ||
            car->base.base.base.constraints.entries != constraints || car->base.base.base.constraints.count != constraintCount ||
            car->base.base.base.replayParameter != completedSelected ||
            std::memcmp(completedCoefficient.data(), &indices[0].segment->coefficient19c, 4))
            throw std::logic_error("Factory Geometry must clear before its same live Visual and BodyLinks leases");
        links.state_->CheckLive(false);
        for (std::size_t at = 0; at < previous.size(); ++at)
            if (completed[at] != CaptureSegment(*indices[at].segment) || !indices[at].Unchanged())
                throw std::logic_error("Clear later physical segment consumers before restoring factory Geometry");
        for (auto at = 0; at < constraintCount; ++at)
            if (std::memcmp(completedLengths[at].data(), &constraints[at].length, 4))
                throw std::logic_error("Clear later physical constraints before restoring factory Geometry");
    }
};
FactoryCarSegmentGeometryStorage::FactoryCarSegmentGeometryStorage(std::unique_ptr<State> value) noexcept : state_(std::move(value)) {}
FactoryCarSegmentGeometryStorage::~FactoryCarSegmentGeometryStorage() { Clear(); }
bool FactoryCarSegmentGeometryStorage::SegmentGeometryPrepared() const noexcept { return state_ && state_->car && state_->prepared; }
std::int32_t FactoryCarSegmentGeometryStorage::SegmentCount() const noexcept { return SegmentGeometryPrepared() ? static_cast<std::int32_t>(state_->previous.size()) : 0; }
std::int32_t FactoryCarSegmentGeometryStorage::ConstraintCount() const noexcept { return SegmentGeometryPrepared() ? state_->constraintCount : 0; }
const NativePhysicalFactoryCar* FactoryCarSegmentGeometryStorage::CarStorage() const noexcept { return state_ ? state_->car : nullptr; }
void FactoryCarSegmentGeometryStorage::Clear() {
    if (!state_ || !state_->car) return;
    auto& state = *state_; state.CheckLive();
    for (std::size_t at = 0; at < state.previous.size(); ++at) {
        RestoreSegment(*state.indices[at].segment, state.previous[at]); state.indices[at].Restore();
    }
    for (auto at = 0; at < state.constraintCount; ++at) std::memcpy(&state.constraints[at].length, state.previousLengths[at].data(), 4);
    state.car->base.base.base.replayParameter = state.previousSelected;
    std::memcpy(&state.indices[0].segment->coefficient19c, state.previousCoefficient.data(), 4);
    state.links.state_->initializedGeometry = false;
    state.car = nullptr; state.prepared = false;
}

GameProcessFactoryCarGeometry::GameProcessFactoryCarGeometry(GameProcessFoundation& foundation, GameVehicleFactory& factory) noexcept
    : foundation_(foundation), factory_(factory) {}
std::unique_ptr<FactoryCarBodyLinkStorage> GameProcessFactoryCarGeometry::PrepareHelperBodyLinks(FactoryCarAttachedHelperStorage& attached) {
    if (&GameFoundationBridge::Required() != &foundation_.Bridge() || &GameVehicleFactory::Required() != &factory_ ||
        !attached.AttachedWindowHelpersPrepared() || !attached.CarStorage())
        throw std::logic_error("Factory body links require their canonical Foundation/Factory and live Attached lease");
    //The actual native reservation is mutable, despite the earlier DATA view.
    auto& car = *const_cast<NativePhysicalFactoryCar*>(attached.CarStorage());
    if (!car.segmentDefinition || !car.wheelDefinition || !lrc_score_host::stringAllocator)
        throw std::logic_error("Factory body links require the original Physics/Shassi BLK definitions and allocator");
    if (car.base.base.base.setup)
        throw std::logic_error("Original factory BodyLinks precede publication of the Car Visual setup");
    CheckCarTables(car);
    //0048ACB8 checks only signed negativity, not the segment Tab length.
    //The staged caller must enforce the actual loaded range before that leaf.
    const auto selected = static_cast<std::int32_t>(car.base.base.base.replayParameter);
    if (selected < 0 || selected >= car.base.base.base.segments.count ||
        !VehicleSelectedSegment(reinterpret_cast<NativeScoreVehicle*>(&car)))
        throw std::logic_error("Factory body links require the actual selected segment for the native fallback map");
    //Original child() obtains/resets the sole emptyBlock before the lookup.
    auto& empty = GamePlayerCarServices::Required().EmptyBlock();
    const auto& definition = ProfileObject(*car.segmentDefinition);
    const auto* physical = definition.GetBlockByName("phys");
    const auto& wheel = ProfileObject(*car.wheelDefinition);
    const auto possibleAdded = CheckPointNames(car, wheel);
    auto result = std::unique_ptr<FactoryCarBodyLinkStorage>(new FactoryCarBodyLinkStorage(
        std::make_unique<FactoryCarBodyLinkStorage::State>(foundation_, attached, car, possibleAdded)));
    try {
        LoadPhysicalFactoryHelperBodyLinks(&car, physical ? *physical : empty, wheel);
        result->state_->Capture(); result->state_->completed = true;
    } catch (...) {
        result->state_->Capture(); result->Clear(); throw;
    }
    return result;
}
std::unique_ptr<FactoryCarSegmentGeometryStorage> GameProcessFactoryCarGeometry::InitializeSegmentsAndConstraints(
    FactoryCarBodyLinkStorage& links, const FactoryCarVisualStorage& visual) {
    if (&GameFoundationBridge::Required() != &foundation_.Bridge() || &GameVehicleFactory::Required() != &factory_ ||
        !links.HelperBodyLinksPrepared() || links.state_->initializedGeometry || !visual.Prepared() ||
        visual.CarStorage() != links.CarStorage())
        throw std::logic_error("Factory Geometry requires its same prepared BodyLinks and genuine Visual lease");
    auto& car = *const_cast<NativePhysicalFactoryCar*>(links.CarStorage());
    const auto* setup = visual.Setup();
    if (!setup || car.base.base.base.setup != setup || !CompleteSceneMethods(setup->base.methods) ||
        setup->base.resource != reinterpret_cast<NativeActorSceneResource*>(car.visual))
        throw std::logic_error("Factory Geometry requires the actual Car visual resource and complete native SceneInstance table");
    links.state_->CheckLive(true); CheckCarTables(car);
    const auto& physical = car.base.base.base;
    for (auto at = 0; at < physical.segments.count; ++at) {
        const auto& segment = physical.segments.entries[at];
        if (segment.bodyIndexCount < 3)
            throw std::logic_error("Original004710BC requires three linked bodies per physical segment");
        CheckTab(segment.elementCapacity, segment.elementCount, segment.elements, segment.elementAllocator, sizeof(NativePhysicalSegmentElement));
        for (auto body = 0; body < segment.bodyIndexCount; ++body)
            if (segment.bodyIndices[body] < 0 || segment.bodyIndices[body] >= physical.bodies.count)
                throw std::logic_error("Factory Geometry rejects an out-of-range native segment body index before mutation");
    }
    const auto& constraints = physical.constraints;
    CheckTab(constraints.capacity, constraints.count, constraints.entries, constraints.allocator, sizeof(NativePhysicalBodyConstraint));
    for (auto at = 0; at < constraints.count; ++at)
        if (constraints.entries[at].first < 0 || constraints.entries[at].first >= physical.bodies.count ||
            constraints.entries[at].second < 0 || constraints.entries[at].second >= physical.bodies.count)
            throw std::logic_error("Factory Geometry rejects an out-of-range native constraint body index before mutation");
    auto result = std::unique_ptr<FactoryCarSegmentGeometryStorage>(new FactoryCarSegmentGeometryStorage(
        std::make_unique<FactoryCarSegmentGeometryStorage::State>(foundation_, links, visual, car)));
    links.state_->initializedGeometry = true;
    try {
        if (!VehicleSelectedSegment(reinterpret_cast<NativeScoreVehicle*>(&car)) && physical.segments.count) {
            car.base.base.base.replayParameter = 0;
            std::memcpy(&physical.segments.entries[0].coefficient19c, &physical.field110, 4);
        }
        for (auto at = 0; at < physical.segments.count; ++at)
            InitializePhysicalSegment(physical.segments.entries + at, nullptr, physical.bodies.entries);
        CalculatePhysicalConstraintLengths(&car);
        result->state_->Capture(); result->state_->prepared = true;
    } catch (...) {
        result->state_->Capture(); result->Clear(); throw;
    }
    return result;
}
}
