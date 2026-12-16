#pragma once
#include "game/ScoreNativeStorage.h"
#include "recovery/foundation.h"

namespace lrc::game {
// LRC packet-writing boundary. The Engine remains the owner of allocator
// dispatch, free-any and VirtualRegion; no host vector owns these bytes.
// ByteOutput is the existing semantic codec interface, not a native vtable.
class GameNetworkPacketOutput final : public foundation::ByteOutput {
public:
    GameNetworkPacketOutput(NativeScoreAllocator*, std::int32_t initialCapacity,
        std::int32_t growthQuantum); //007a2550
    ~GameNetworkPacketOutput(); //007a19bc +007a1890
    GameNetworkPacketOutput(const GameNetworkPacketOutput&) = delete;
    GameNetworkPacketOutput& operator=(const GameNetworkPacketOutput&) = delete;
    void Write(const void*, std::int32_t) override; //007a2674
    std::uint8_t* Data() const noexcept { return data_; }
    std::int32_t Length() const noexcept { return length_; }
private:
    void Resize(std::int32_t); //007a25e0
    ScoreNativeTable<std::int32_t> blocks_; //native inherited Tab+04..13
    std::uint8_t* data_ = nullptr; //native+14
    std::int32_t length_ = 0, capacity_ = 0; //native+18,+1c
    std::int32_t growthQuantum_; //native+20
    std::int32_t position_ = 0; //native+24
    NativeScoreAllocator* dataAllocator_; //native+28, captured ctor argument
};
class GameNetworkVirtualPacketOutput final : public foundation::ByteOutput {
public:
    GameNetworkVirtualPacketOutput(std::uint32_t initialCapacity,
        std::uint32_t growthQuantum, std::uint32_t reservation,
        std::uint8_t fatalOnReservationFailure); //007a22b4
    ~GameNetworkVirtualPacketOutput(); //007a1910
    GameNetworkVirtualPacketOutput(const GameNetworkVirtualPacketOutput&) = delete;
    GameNetworkVirtualPacketOutput& operator=(const GameNetworkVirtualPacketOutput&) = delete;
    void Write(const void*, std::int32_t) override; //007a2414
    std::uint8_t* Data() const noexcept { return data_; }
    std::int32_t Length() const noexcept { return length_; }
private:
    void Resize(std::uint32_t); //007a2470
    ScoreNativeTable<std::int32_t> blocks_; //native inherited Tab+04..13
    foundation::VirtualRegion region_; //existing Engine, native+14..1f
    std::uint8_t* data_ = nullptr; //native+20
    std::int32_t length_ = 0; //native+24
    std::uint32_t capacity_ = 0, growthQuantum_, reservation_; //+28,+2c,+30
    std::int32_t position_ = 0; //native+34
};
}
