#include "resource_loading.h"
#define WIN32_LEAN_AND_MEAN
#include <Windows.h>

namespace lrc::resources {
void SetResourceLoadingSource(ResourceLoadingRuntime& runtime, const char* file, std::int32_t line) {
    if(runtime.source) runtime.source(runtime.callbackContext, file, line);
}
void WaitForResourceLoading(ResourceLoadingRuntime& runtime, std::int32_t milliseconds) {
    if(runtime.wait) runtime.wait(runtime.callbackContext, milliseconds);
    else DefaultResourceLoadingWait(runtime, milliseconds);
}
void DefaultResourceLoadingWait(ResourceLoadingRuntime& runtime, std::int32_t milliseconds) {
    if(milliseconds > 0) SleepForResourceLoading(runtime, static_cast<std::uint32_t>(milliseconds));
}
void SleepForResourceLoading(ResourceLoadingRuntime& runtime, std::uint32_t milliseconds) {
    if(runtime.sleepEx) runtime.sleepEx(runtime.platformContext, milliseconds, true);
    else ::SleepEx(milliseconds, TRUE);
}
}
