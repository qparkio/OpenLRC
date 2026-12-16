#pragma once
#include <cstdint>

namespace lrc::resources {
// Explicit replacement for the process-wide object at92D174. Its default
// source callback is a no-op; its wait method sleeps alertably for positive ms.
struct ResourceLoadingRuntime {
    void* callbackContext = nullptr;
    void (*source)(void*, const char*, std::int32_t) = nullptr;
    void (*wait)(void*, std::int32_t) = nullptr;
    void* platformContext = nullptr;
    std::uint32_t (*sleepEx)(void*, std::uint32_t milliseconds, bool alertable) = nullptr;
};
void SetResourceLoadingSource(ResourceLoadingRuntime&, const char*, std::int32_t line); // 0068E1C4
void WaitForResourceLoading(ResourceLoadingRuntime&, std::int32_t milliseconds); // 0068E1D8
void DefaultResourceLoadingWait(ResourceLoadingRuntime&, std::int32_t milliseconds); // 00715EFC
void SleepForResourceLoading(ResourceLoadingRuntime&, std::uint32_t milliseconds); // 00793D6C
}
