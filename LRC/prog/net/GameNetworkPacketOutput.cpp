#include "GameNetworkPacketOutput.h"
#include "integration/GameFoundationBridge.h"
#include <cstring>

namespace lrc::game {
namespace {
constexpr const char* saveLoadSource = "../..\\prog/engine/minicore\\saveload.cpp";
std::int32_t add32(std::int32_t first, std::int32_t second) noexcept {
    return static_cast<std::int32_t>(static_cast<std::uint32_t>(first)
        + static_cast<std::uint32_t>(second));
}
ScoreNativeTable<std::int32_t> captureBlockAllocator() {
    return {0, 0, nullptr, GameFoundationBridge::Required().RequiredDefaultAllocator()};
}
void releaseBlocks(ScoreNativeTable<std::int32_t>& blocks) {
    if (blocks.entries) blocks.allocator->methods->release(blocks.allocator, blocks.entries);
}
}
GameNetworkPacketOutput::GameNetworkPacketOutput(NativeScoreAllocator* allocator,
    std::int32_t initial, std::int32_t growth)
    : blocks_(captureBlockAllocator()), growthQuantum_(growth), dataAllocator_(allocator) {
    Resize(initial);
}
GameNetworkPacketOutput::~GameNetworkPacketOutput() {
    if (data_) GameFoundationBridge::Required().ReleaseAnyMemory(data_);
    releaseBlocks(blocks_);
}
void GameNetworkPacketOutput::Resize(std::int32_t requested) {
    //The original signed IDIV rounds the wrapped sum, allocates a fresh block,
    //and releases the former block through free-any, even with equal capacity.
    const auto sum = add32(requested, add32(growthQuantum_, -1));
    const auto quotient = sum / growthQuantum_;
    const auto rounded = static_cast<std::int32_t>(static_cast<std::uint32_t>(quotient)
        * static_cast<std::uint32_t>(growthQuantum_));
    if (!rounded) {
        if (data_) {
            GameFoundationBridge::Required().ReleaseAnyMemory(data_);
            data_ = nullptr;
        }
        position_ = length_ = capacity_ = 0;
        return;
    }
    auto* replacement = static_cast<std::uint8_t*>(dataAllocator_->methods->allocate(
        dataAllocator_, static_cast<std::uint32_t>(rounded)));
    if (data_) {
        if (length_ < rounded) std::memcpy(replacement, data_, static_cast<std::uint32_t>(length_));
        else {
            std::memcpy(replacement, data_, static_cast<std::uint32_t>(rounded));
            if (rounded < position_) position_ = rounded;
        }
        GameFoundationBridge::Required().ReleaseAnyMemory(data_);
    }
    data_ = replacement;
    capacity_ = rounded;
}
void GameNetworkPacketOutput::Write(const void* source, std::int32_t bytes) {
    if (!bytes || !source) return;
    if (add32(position_, bytes) > capacity_) Resize(add32(position_, bytes));
    std::memcpy(data_ + position_, source, static_cast<std::uint32_t>(bytes));
    position_ = add32(position_, bytes);
    if (position_ > length_) length_ = position_;
}
GameNetworkVirtualPacketOutput::GameNetworkVirtualPacketOutput(std::uint32_t initial,
    std::uint32_t growth, std::uint32_t reservation, std::uint8_t fatal)
    : blocks_(captureBlockAllocator()), growthQuantum_(growth), reservation_(reservation) {
    if (initial > reservation) initial = reservation;
    if (growthQuantum_ > reservation) growthQuantum_ = reservation;
    data_ = static_cast<std::uint8_t*>(region_.Reserve(reservation_));
    const auto requestedReservation = reservation_;
    const auto half = static_cast<std::uint32_t>(static_cast<std::int32_t>(reservation_) / 2);
    while (!data_ && reservation_ > half) {
        reservation_ -= 0x100000u;
        data_ = static_cast<std::uint8_t*>(region_.Reserve(reservation_));
    }
    if (!data_ && fatal) {
        auto& diagnostics = GameFoundationBridge::Required().Diagnostics();
        diagnostics.SetContext(saveLoadSource, 0x160);
        diagnostics.FatalWithShutdown("can't alloc %d Mbytes (even %d Mbytes cannot be allocated)",
            static_cast<std::int32_t>(requestedReservation) >> 20, reservation_ >> 20);
    }
    if (static_cast<std::int32_t>(initial) < 1) initial = 0x1000;
    capacity_ = growthQuantum_ * ((growthQuantum_ - 1u + initial) / growthQuantum_);
    region_.Commit(capacity_); //the original does not inspect the commit result
}
GameNetworkVirtualPacketOutput::~GameNetworkVirtualPacketOutput() {
    region_.Release();
    data_ = nullptr;
    length_ = position_ = 0;
    capacity_ = growthQuantum_ = reservation_ = 0;
    region_.Release();
    releaseBlocks(blocks_);
}
void GameNetworkVirtualPacketOutput::Resize(std::uint32_t requested) {
    if (requested > reservation_) {
        auto& diagnostics = GameFoundationBridge::Required().Diagnostics();
        diagnostics.SetContext(saveLoadSource, 0x1aa);
        diagnostics.FatalWithShutdown("MemGeneralSaveCB: can't resize to %i\n", requested);
        return;
    }
    auto rounded = growthQuantum_ * ((requested + growthQuantum_ - 1u) / growthQuantum_);
    if (rounded > reservation_) rounded = reservation_;
    capacity_ = rounded;
    region_.Commit(capacity_);
}
void GameNetworkVirtualPacketOutput::Write(const void* source, std::int32_t bytes) {
    if (!bytes || !source) return;
    if (static_cast<std::uint32_t>(add32(position_, bytes)) > capacity_)
        Resize(static_cast<std::uint32_t>(add32(position_, bytes)));
    std::memcpy(data_ + position_, source, static_cast<std::uint32_t>(bytes));
    position_ = add32(position_, bytes);
    if (position_ > length_) length_ = position_;
}
}
