#pragma once
#include "GameNetworkNative.h"
#include "recovery/foundation_lifecycle.h"

namespace lrc::game {
class ScoreVehicleResetServices;
// 009328cc and009328e8 are two distinct queues containing owned packets.
// The producer increments count atomically; indices and native overflow
// branches retain their original meaning and allocation behavior.
struct NativeGameNetworkPacketRing {
    const char* name; //+00
    std::int32_t capacity; //+04
    std::uint32_t flags; //+08, low bit blocks insertion
    std::uint32_t** packets; //+0c
    std::int32_t count; //+10
    std::int32_t writeIndex, readIndex; //+14/+18
};
struct NativeGameNetworkCipherState {
    std::uint32_t position; //009328a8
    std::uint32_t enabled; //009328ac
    std::uint32_t key[6]; //009328b0..c4
};
//00543c34 destroys the same1c-byte packet-ring prefix: +04 capacity,
//+0c owned pointer array, +10 count, +14/+18 indices; +00/+08 are untouched.
using NativeGameNetworkReplica = NativeGameNetworkPacketRing;
struct NativeGameNetworkReplicaRecord {
    std::uint32_t id, untouched04;
    NativeGameNetworkReplica* replica; //+08, owned;005440e0 invokes00543c34(1)
};
class GameNetworkProcessorServices {
public:
    GameNetworkProcessorServices(NativeGameNetworkPacketRing& sync,
        NativeGameNetworkPacketRing& finished, NativeGameNetworkCipherState&,
        ScoreNativeTable<NativeGameNetworkReplicaRecord>&, std::uint64_t& epochCycles,
        std::uint32_t& cyclesPerMillisecond, ScoreVehicleResetServices&,
        foundation::LifecycleExitRegistration) noexcept;
    ~GameNetworkProcessorServices();
    void Activate();
    void Deactivate() noexcept;
    static GameNetworkProcessorServices& Required();
    NativeGameNetworkPacketRing& syncMessages; //009328cc..e7
    NativeGameNetworkPacketRing& finishedMessages; //009328e8..932903
    NativeGameNetworkCipherState& cipher;
    ScoreNativeTable<NativeGameNetworkReplicaRecord>& replicas; //00932908..17, stride0x0c
    std::uint64_t& epochCycles; //00932870/74
    std::uint32_t& cyclesPerMillisecond; //0092ad8c, original CPU clock calibration
    ScoreVehicleResetServices& vehicleReset;
    foundation::LifecycleExitRegistration exits;
};
void InitializeGameNetworkGlobals(); //00542240, original static initializer
void ReleaseGameNetworkSessionStorage(); //00542890
void DestroyGameNetworkPacketRing(NativeGameNetworkPacketRing&, std::uint32_t flags); //00543c34
std::uint32_t ReadGameNetworkEpochMilliseconds(); //0053db30, unsigned RDTSC quotient
const NativeGameNetworkProcessorMethods& GameNetworkProcessorMethods() noexcept;
struct NativeDeferredAction;
NativeDeferredAction* CreateNetworkDisconnectDeferredAction(); //0053decc action,009d82d8
}
static_assert(sizeof(lrc::game::NativeGameNetworkPacketRing) == 0x1c);
static_assert(sizeof(lrc::game::NativeGameNetworkCipherState) == 0x20);
static_assert(sizeof(lrc::game::NativeGameNetworkReplicaRecord) == 0x0c);
