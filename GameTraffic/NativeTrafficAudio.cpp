#include "NativeTrafficAudio.h"
#include "TrafficHornHostApi.h"
#include "TrafficLog.h"
#include <windows.h>

static_assert(sizeof(void*) == 4, "LRC traffic audio requires Win32");

namespace NativeTrafficAudio {
namespace {
// The host owns the vehicle, its sound and its lifetime. The DLL only
// forwards a borrowed handle. A host without this export has no horn.
lrc::traffic::SetHornV1 HornHandler() {
    static const auto handler = []() -> lrc::traffic::SetHornV1 {
        auto host = GetModuleHandleW(nullptr);
        auto call = host ? reinterpret_cast<lrc::traffic::SetHornV1>(
            GetProcAddress(host, lrc::traffic::SetHornV1Export)) : nullptr;
        TrafficLog(call ? "native horn uses the game host API v1"
                        : "native horn unavailable: host API v1 missing");
        return call;
    }();
    return handler;
}
}

bool Initialize() {
    return HornHandler() != nullptr;
}

bool StartHorn(ITrafficCar* car) {
    const auto call = HornHandler();
    return car && call && call(car, 1) != 0;
}

void StopHorn(ITrafficCar* car) {
    if (const auto call = HornHandler(); car && call) call(car, 0);
}
}
