#include "GameProcessFactoryCarAttachedHelpers.h"
#include "GameProcessFoundation.h"
#include "game/GameVehicleFactory.h"
#include "game/GameVehicleFactoryHelpers.h"
#include <cstring>
#include <limits>
#include <stdexcept>

namespace lrc::game {
namespace {
// Native Tabs record floor(blockSize/stride) after growth. Under-recording a
// shadow Tab's capacity can enter EXE004631fa's bool-to-pointer store, which
// is unreachable with this original invariant. Reject damaged DATA before
// invoking either loader; do not alter the original allocator ABI or leaf.
void CheckNativeTab(std::int32_t capacity, std::int32_t count, const void* entries,
    NativeScoreAllocator* allocator, std::uint32_t stride) {
    if (!allocator || !allocator->methods || !allocator->methods->blockSize ||
        capacity < 0 || count < 0 || count > capacity ||
        capacity > (std::numeric_limits<std::int32_t>::max)() / stride - 8)
        throw std::logic_error("Factory attached helpers require an original captured native Tab header");
    if (!entries) {
        if (capacity || count)
            throw std::logic_error("Factory attached helpers require the actual native Tab backing");
        return;
    }
    if (allocator->methods->blockSize(allocator, entries) / stride != static_cast<std::uint32_t>(capacity))
        throw std::logic_error("Factory attached helpers reject inconsistent native Tab capacity before mutation");
}
void CopyWindowFields(std::array<unsigned char, 4 * 24>& target,
    const NativePhysicalCarPropertyStorage& property) noexcept {
    for (std::size_t at = 0; at < 4; ++at)
        std::memcpy(target.data() + at * 24, &property.windows[at].position, 24);
}
}

FactoryCarAttachedHelperStorage::FactoryCarAttachedHelperStorage(GameProcessFoundation& foundation,
    FactoryCarCoreHelperStorage& core, NativePhysicalFactoryCar& car)
    : foundation_(foundation), core_(core), car_(&car), effects_(car.base.effects), property_(car.base.property),
      firstHelper_(car.base.base.helpers.count), endHelper_(firstHelper_),
      firstShadow_(effects_->shadows.count), endShadow_(firstShadow_),
      firstExhaust_(effects_->exhaustTransforms.count), endExhaust_(firstExhaust_),
      previousProjector_(effects_->projectorNode), completedProjector_(previousProjector_),
      driver_(car.base.driverTransform), engine_(car.base.base.engineHelper), exhaust_(car.base.base.exhaustHelper) {
    CopyWindowFields(previousWindows_, *property_);
    completedWindows_ = previousWindows_;
}
FactoryCarAttachedHelperStorage::~FactoryCarAttachedHelperStorage() { Clear(); }

void FactoryCarAttachedHelperStorage::CaptureCompletedRange() noexcept {
    endHelper_ = car_->base.base.helpers.count;
    endShadow_ = effects_->shadows.count;
    endExhaust_ = effects_->exhaustTransforms.count;
    completedProjector_ = effects_->projectorNode;
    CopyWindowFields(completedWindows_, *property_);
}
void FactoryCarAttachedHelperStorage::CheckRange() const {
    if (&GameFoundationBridge::Required() != &foundation_.Bridge() ||
        !core_.CoreHelpersPrepared() || core_.CarStorage() != car_)
        throw std::logic_error("Factory attached helper cleanup requires its live Foundation and earlier Core lease");
    const auto& car = *car_;
    const auto& helpers = car.base.base.helpers;
    if (car.base.effects != effects_ || car.base.property != property_ ||
        effects_->vehicle != reinterpret_cast<const NativeScoreVehicle*>(car_) ||
        property_->vehicle != reinterpret_cast<const NativeScoreVehicle*>(car_) ||
        helpers.count != endHelper_ || endHelper_ < firstHelper_ || helpers.capacity < endHelper_ ||
        (endHelper_ && !helpers.entries) || effects_->shadows.count != endShadow_ ||
        endShadow_ < firstShadow_ || effects_->exhaustTransforms.count != endExhaust_ ||
        endExhaust_ < firstExhaust_ || effects_->projectorNode != completedProjector_ ||
        car.base.driverTransform != driver_ || car.base.base.engineHelper != engine_ ||
        car.base.base.exhaustHelper != exhaust_)
        throw std::logic_error("Factory attached helper lease must clear after later consumers and before Core/Car cleanup");
    std::array<unsigned char, 4 * 24> current;
    CopyWindowFields(current, *property_);
    if (current != completedWindows_)
        throw std::logic_error("Factory attached window fields are still owned by a later Car consumer");
}
bool FactoryCarAttachedHelperStorage::AttachedWindowHelpersPrepared() const noexcept { return car_ && completed_; }
std::int32_t FactoryCarAttachedHelperStorage::AddedCount() const noexcept { return car_ ? endHelper_ - firstHelper_ : 0; }
std::int32_t FactoryCarAttachedHelperStorage::AddedShadowCount() const noexcept { return car_ ? endShadow_ - firstShadow_ : 0; }
std::int32_t FactoryCarAttachedHelperStorage::AddedExhaustCount() const noexcept { return car_ ? endExhaust_ - firstExhaust_ : 0; }
const NativePhysicalFactoryCar* FactoryCarAttachedHelperStorage::CarStorage() const noexcept { return car_; }
void FactoryCarAttachedHelperStorage::Clear() {
    if (!car_) return;
    CheckRange();
    //Shadow+30/projector are borrowed raw helper aliases. Restore logical
    //ownership before releasing the ascending raw0x60 suffix (0048ecfa).
    effects_->projectorNode = previousProjector_;
    for (std::size_t at = 0; at < 4; ++at)
        std::memcpy(&property_->windows[at].position, previousWindows_.data() + at * 24, 24);
    effects_->shadows.count = firstShadow_;
    effects_->exhaustTransforms.count = firstExhaust_;
    auto& helpers = car_->base.base.helpers;
    for (auto at = firstHelper_; at < endHelper_; ++at) {
        lrc_score_host::releaseAnyMemory(helpers.entries[at]);
        helpers.entries[at] = nullptr;
    }
    helpers.count = firstHelper_;
    car_ = nullptr;
    completed_ = false;
}

GameProcessFactoryCarAttachedHelpers::GameProcessFactoryCarAttachedHelpers(
    GameProcessFoundation& foundation, GameVehicleFactory& factory) noexcept
    : foundation_(foundation), factory_(factory) {}
std::unique_ptr<FactoryCarAttachedHelperStorage> GameProcessFactoryCarAttachedHelpers::PrepareAttachedWindowHelpers(
    FactoryCarCoreHelperStorage& core) {
    if (&GameFoundationBridge::Required() != &foundation_.Bridge() ||
        &GameVehicleFactory::Required() != &factory_ || !core.CoreHelpersPrepared() || !core.CarStorage())
        throw std::logic_error("Factory attached helpers require their canonical live Foundation, Factory and Core lease");
    //The original reservation is mutable. Core exposes a const DATA view;
    //this borrow permits only the next native stage while both owners live.
    auto& car = *const_cast<NativePhysicalFactoryCar*>(core.CarStorage());
    if (!car.definition || !lrc_score_host::stringAllocator || !lrc_score_host::temporaryAllocator ||
        !car.base.effects || !car.base.property ||
        car.base.effects->vehicle != reinterpret_cast<NativeScoreVehicle*>(&car) ||
        car.base.property->vehicle != reinterpret_cast<NativeScoreVehicle*>(&car))
        throw std::logic_error("Factory attached helpers require original Car definition, effects/property backpointers and allocators");
    const auto& segments = car.base.base.base.segments;
    const auto selected = static_cast<std::int32_t>(car.base.base.base.replayParameter);
    if (selected < 0 || selected >= segments.count || !segments.entries)
        throw std::logic_error("Factory attached helpers require the actually loaded selected segment");
    const auto& helpers = car.base.base.helpers;
    const auto& shadows = car.base.effects->shadows;
    const auto& exhausts = car.base.effects->exhaustTransforms;
    CheckNativeTab(helpers.capacity, helpers.count, helpers.entries, helpers.allocator, sizeof(NativeDriverTransformOwner*));
    CheckNativeTab(shadows.capacity, shadows.count, shadows.entries, shadows.allocator, sizeof(NativePhysicalShadowHelper));
    CheckNativeTab(exhausts.capacity, exhausts.count, exhausts.entries, exhausts.allocator, sizeof(NativeScoreTransform));

    auto result = std::unique_ptr<FactoryCarAttachedHelperStorage>(new FactoryCarAttachedHelperStorage(foundation_, core, car));
    try {
        //The original preparation passes the same helpers child to both
        //loaders in this order. This scoped boundary resolves its real child
        //or canonical emptyBlock once; neither loader receives a BLK32 cast.
        auto& empty = GamePlayerCarServices::Required().EmptyBlock();
        const auto* block = ProfileObject(*car.definition).GetBlockByName("helpers");
        const auto& definitions = block ? *block : empty;
        LoadPhysicalAttachedHelpers(car.base.effects, definitions);
        LoadPhysicalWindowHelpers(car.base.property, definitions);
        result->CaptureCompletedRange();
        result->completed_ = true;
    } catch (...) {
        result->CaptureCompletedRange();
        result->Clear();
        throw;
    }
    return result;
}
}
