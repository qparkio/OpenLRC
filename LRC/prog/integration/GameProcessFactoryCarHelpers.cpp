#include "GameProcessFactoryCarHelpers.h"
#include "GameProcessFoundation.h"
#include "GameProcessFactoryCarPreparation.h"
#include "game/GameVehicleFactory.h"
#include "game/GameVehicleFactoryPreparation.h"
#include "game/GameTrackStorage.h"
#include <cstring>
#include <stdexcept>

namespace lrc::game {
namespace {
//0055fc4b captures009b6a34 before the inline native String construction. Do
//not substitute a lazy allocator or read the semantic DataBlock as BLK32.
struct CoreHelperName {
    NativeScoreString value{0, 0, nullptr, lrc_score_host::stringAllocator};
    explicit CoreHelperName(const char* text) {
        if (!text) return;
        const auto count = static_cast<std::int32_t>(std::strlen(text) + 1u);
        auto* memory = value.allocator;
        auto* data = static_cast<char*>(memory->methods->reallocate(memory, nullptr, count));
        const auto bytes = memory->methods->blockSize(memory, data); //native calls for null too
        if (data) {
            value = {static_cast<std::int32_t>(bytes), count, data, memory};
            std::memmove(data, text, count);
        }
    }
    ~CoreHelperName() { track_storage::Release(value); }
    const char* text() const noexcept { return track_storage::Text(value); }
    bool begins(const char* prefix) const noexcept {
        const auto* source = reinterpret_cast<const unsigned char*>(text());
        const auto* pattern = reinterpret_cast<const unsigned char*>(prefix);
        while (*pattern) if (*source++ != *pattern++) return false;
        return true; //actual00795e64 prefix comparison, not substring matching
    }
};
}

FactoryCarCoreHelperStorage::FactoryCarCoreHelperStorage(GameProcessFoundation& foundation,
    NativePhysicalFactoryCar& car)
    : foundation_(foundation), car_(&car), first_(car.base.base.helpers.count), end_(first_),
      previousDriver_(car.base.driverTransform), previousEngine_(car.base.base.engineHelper),
      previousExhaust_(car.base.base.exhaustHelper), completedDriver_(previousDriver_),
      completedEngine_(previousEngine_), completedExhaust_(previousExhaust_) {}
FactoryCarCoreHelperStorage::~FactoryCarCoreHelperStorage() { Clear(); }

void FactoryCarCoreHelperStorage::CaptureCompletedRange() noexcept {
    end_ = car_->base.base.helpers.count;
    completedDriver_ = car_->base.driverTransform;
    completedEngine_ = car_->base.base.engineHelper;
    completedExhaust_ = car_->base.base.exhaustHelper;
}
void FactoryCarCoreHelperStorage::CheckRange() const {
    if (&GameFoundationBridge::Required() != &foundation_.Bridge())
        throw std::logic_error("Factory core helper cleanup requires the same live Foundation");
    const auto& car = *car_;
    const auto& table = car.base.base.helpers;
    if (table.count != end_ || end_ < first_ || table.capacity < end_ ||
        (end_ && !table.entries) || car.base.driverTransform != completedDriver_ ||
        car.base.base.engineHelper != completedEngine_ || car.base.base.exhaustHelper != completedExhaust_)
        throw std::logic_error("Factory core helper lease must be cleared or transferred before later Car helper consumers");
}
bool FactoryCarCoreHelperStorage::CoreHelpersPrepared() const noexcept { return car_ && completed_; }
std::int32_t FactoryCarCoreHelperStorage::AddedCount() const noexcept { return car_ ? end_ - first_ : 0; }
const NativePhysicalFactoryCar* FactoryCarCoreHelperStorage::CarStorage() const noexcept { return car_; }
void FactoryCarCoreHelperStorage::Clear() {
    if (!car_) return;
    CheckRange();
    auto& car = *car_;
    auto& table = car.base.base.helpers;
    //0048ecfa..0048ed20 releases these raw0x60 allocations in ascending order.
    //This partial-stage unwind releases only its suffix, retaining the Tab's
    //original capacity/allocator and earlier records for normal native cleanup.
    car.base.driverTransform = previousDriver_;
    car.base.base.engineHelper = previousEngine_;
    car.base.base.exhaustHelper = previousExhaust_;
    for (auto at = first_; at < end_; ++at) {
        lrc_score_host::releaseAnyMemory(table.entries[at]);
        table.entries[at] = nullptr;
    }
    table.count = first_;
    car_ = nullptr;
    completed_ = false;
}
void FactoryCarCoreHelperStorage::ReleaseToCarStorage() {
    if (!car_) return;
    CheckRange();
    car_ = nullptr;
    completed_ = false;
}

GameProcessFactoryCarHelpers::GameProcessFactoryCarHelpers(GameProcessFoundation& foundation,
    GameVehicleFactory& factory) noexcept : foundation_(foundation), factory_(factory) {}
std::unique_ptr<FactoryCarCoreHelperStorage> GameProcessFactoryCarHelpers::PrepareCoreHelpers(
    GameProcessFactoryCarPreparation& prepared) {
    if (!prepared.BodyWheelPrepared() || !prepared.BodyWheelStorage())
        throw std::logic_error("Factory core helpers require the genuine body/wheel preparation owner to retain its mutable storage");
    //The original reservation was allocated as NativePhysicalFactoryCar*, not
    //as a const object. Borrow its DATA-only view for this narrowly scoped
    //stage; the helper lease must be cleared before prepared.Clear().
    return PrepareCoreHelpers(*const_cast<NativePhysicalFactoryCar*>(prepared.BodyWheelStorage()));
}
std::unique_ptr<FactoryCarCoreHelperStorage> GameProcessFactoryCarHelpers::PrepareCoreHelpers(
    NativePhysicalFactoryCar& car) {
    if (&GameFoundationBridge::Required() != &foundation_.Bridge() ||
        &GameVehicleFactory::Required() != &factory_)
        throw std::logic_error("Factory core helpers require their canonical live Foundation and Factory");
    if (!car.definition || !lrc_score_host::stringAllocator || !lrc_score_host::temporaryAllocator)
        throw std::logic_error("Factory core helpers require the original Car definition and current String/Temporary allocators");
    const auto& segments = car.base.base.base.segments;
    const auto selected = static_cast<std::int32_t>(car.base.base.base.replayParameter);
    const auto& helpers = car.base.base.helpers;
    if (selected < 0 || selected >= segments.count || !segments.entries ||
        helpers.count < 0 || helpers.capacity < helpers.count ||
        (helpers.count && !helpers.entries) || !helpers.allocator)
        throw std::logic_error("Factory core helpers require the actually loaded selected segment and native helper Tab");

    auto result = std::unique_ptr<FactoryCarCoreHelperStorage>(new FactoryCarCoreHelperStorage(foundation_, car));
    try {
        //Native obtains/resets canonical emptyBlock even if helpers is found.
        auto& empty = GamePlayerCarServices::Required().EmptyBlock();
        const auto* block = ProfileObject(*car.definition).GetBlockByName("helpers");
        const auto& definitions = block ? *block : empty;
        for (std::int32_t at = 0; ; ++at) {
            const auto* helper = definitions.GetBlock(at);
            if (!helper) break;
            CoreHelperName name(helper->BlockName());
            if (!std::strcmp(name.text(), "character")) {
                car.base.driverTransform = CreatePhysicalFactoryHelper(&car, *helper); //0055fd2d/35
            } else if (!std::strcmp(name.text(), "engine")) {
                car.base.base.engineHelper = CreatePhysicalFactoryHelper(&car, *helper); //0055fd86/8e
            } else if (name.begins("exhaust") && !car.base.base.exhaustHelper) {
                car.base.base.exhaustHelper = CreatePhysicalFactoryHelper(&car, *helper); //0055fdf6/fe
            }
        }
        result->CaptureCompletedRange();
        result->completed_ = true;
    } catch (...) {
        //Only published helper records are owned by the native Tab. The leaf
        //allocation/append failure path retains its own unpublished raw block.
        result->CaptureCompletedRange();
        result->Clear();
        throw;
    }
    return result;
}
}
