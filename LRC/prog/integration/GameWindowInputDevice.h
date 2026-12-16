#pragma once
#include "drv/input/RecoveredDirectInputKeyboard.h"
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <atomic>

namespace lrc::game::detail {
// The platform seam permits a bounded host-input check without creating or
// acquiring a desktop window. Production always uses the real HWND owner.
struct WindowInputPlatform {
    void* context;
    std::uint32_t (*thread)(void*);
    bool (*foreground)(void*, std::uintptr_t);
};
inline WindowInputPlatform NativeWindowInputPlatform() noexcept {
    return {nullptr,
        [](void*) -> std::uint32_t { return ::GetCurrentThreadId(); },
        [](void*, std::uintptr_t window) {
            auto handle = reinterpret_cast<HWND>(window);
            return handle && ::GetForegroundWindow() == handle && !::IsIconic(handle);
        }};
}

// DirectInput Acquire installs hooks on the HWND thread. Workers request it
// without waiting for that thread, and neither path may acquire in the background.
class WindowThreadInputDevice final : public input::DirectInputDeviceApi {
public:
    explicit WindowThreadInputDevice(input::DirectInputDeviceApi& device,
        WindowInputPlatform platform = NativeWindowInputPlatform())
        : device_(device), platform_(platform), thread_(platform.thread(platform.context)) {}
    input::DirectInputDeviceApi& Underlying() noexcept { return device_; }
    void SetWindow(std::uintptr_t window) noexcept { window_ = window; }
    void UseWindowMouse() noexcept { windowEvents_ = true; }
    void UseWindowKeyboard() noexcept { windowEvents_ = true; }
    void SetActive(bool active) {
        const bool previous = active_.exchange(active);
        if (!active) {
            pending_.store(false);
            if (previous && live_.load()) device_.Unacquire();
        } else if (!previous) pending_.store(true);
    }
    std::uint32_t Release() override {
        live_.store(false); pending_.store(false);
        return device_.Release();
    }
    std::int32_t Acquire() override {
        if (!live_.load() || !active_.load()) return NotAcquired;
        if (platform_.thread(platform_.context) != thread_) {
            pending_.store(true);
            return NotAcquired;
        }
        pending_.store(false);
        if (!platform_.foreground(platform_.context, window_)) return NotAcquired;
        return device_.Acquire();
    }
    std::int32_t Unacquire() override {
        pending_.store(false);
        return live_.load() ? device_.Unacquire() : NotAcquired;
    }
    std::int32_t GetBufferedData(std::uint32_t bytes, input::DirectInputEvent* events,
        std::uint32_t& count, std::uint32_t flags) override {
        if (!live_.load() || !active_.load()) { count = 0; return NotAcquired; }
        const auto result = device_.GetBufferedData(bytes, events, count, flags);
        // A device assigned to the HWND event source still drains DirectInput,
        // but only the window thread updates its native state and emits events.
        if (windowEvents_ || result < 0 || !active_.load()) count = 0;
        return result;
    }
    void Pump(bool active) {
        if (platform_.thread(platform_.context) != thread_) return;
        SetActive(active && platform_.foreground(platform_.context, window_));
        if (active_.load() && pending_.exchange(false) && live_.load()) device_.Acquire();
    }
private:
    // Native polling retries INPUTLOST in a tight loop. A blocked acquisition
    // must return NOTACQUIRED, so the worker can receive pause/quit commands.
    static constexpr std::int32_t NotAcquired = static_cast<std::int32_t>(0x8007000cu);
    input::DirectInputDeviceApi& device_;
    WindowInputPlatform platform_;
    std::uint32_t thread_;
    std::uintptr_t window_ = 0;
    std::atomic<bool> pending_{false}, live_{true}, active_{true};
    bool windowEvents_ = false;
};
} // namespace lrc::game::detail
