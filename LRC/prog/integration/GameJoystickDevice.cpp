#include "GameJoystickDirectInput.h"
#include "game/GameTrackStorage.h"
#include <cstring>

namespace lrc::game {
namespace {
using SampleLock = std::lock_guard<std::mutex>;
using track_storage::Text;
using track_storage::Release;

void addLabel(ScoreNativeTable<NativeScoreString>& names, int limit, const char* text) {
    if (names.count >= limit) return;
    const auto index = names.append(NativeScoreString{});
    if (index < 0) throw std::bad_alloc();
    auto& label = names.entries[index];
    track_storage::Initialize(label, true);
    lrc_score_host::assignString(&label, text);
}
int findLabel(const ScoreNativeTable<NativeScoreString>& names, const char* label) {
    if (label)
        for (int i = 0; i < names.count; ++i)
            if (!std::strcmp(Text(names.entries[i]), label)) return i;
    return -1;
}
const char* labelAt(const ScoreNativeTable<NativeScoreString>& names, int i) {
    return i >= 0 && i < names.count ? Text(names.entries[i]) : nullptr;
}
void releaseLabels(ScoreNativeTable<NativeScoreString>& names) {
    for (int i = 0; i < names.count; ++i) Release(names.entries[i]);
    names.release();
}
}

void* NativeJoystickHardwareDevice::operator new(std::size_t bytes) {
    return joystick::allocate(lrc_score_host::manager2Allocator, bytes);
}
NativeJoystickHardwareDevice::NativeJoystickHardwareDevice(IDirectInputDevice8A* device, bool needsPoll)
    : directInputDevice(device), polled(needsPoll) {
    effects.initialize(lrc_score_host::scoreAllocator);
    buttonNames.initialize(lrc_score_host::manager2Allocator);
    axes.initialize(lrc_score_host::manager2Allocator);
    hatNames.initialize(lrc_score_host::scoreAllocator);
    track_storage::Initialize(product, true);
}
NativeJoystickHardwareDevice::~NativeJoystickHardwareDevice() {
    attachClient(nullptr);
    if (notificationEvent) {
        directInputDevice->SetEventNotification(nullptr);
        ::CloseHandle(notificationEvent);
    }
    for (int i = effects.count - 1; i >= 0; --i)
        if (auto* effect = effects.entries[i]) effect->destroy();
    effects.release();
    if (directInputDevice) directInputDevice->Release();
    Release(product);
    releaseLabels(hatNames);
    for (int i = 0; i < axes.count; ++i) Release(axes.entries[i].name);
    axes.release();
    releaseLabels(buttonNames);
}

void NativeJoystickHardwareDevice::attachClient(NativeJoystickListener* client) {
    if (listener == client) return;
    if (listener) listener->detach(this);
    {
        SampleLock lock(joystick::sampleMutex);
        listener = client;
    }
    if (client) client->attach(this);
}
void NativeJoystickHardwareDevice::addAxis(int index, const char* label) {
    if (index < 0 || index >= 8) return;
    const auto slot = axes.append(NativeJoystickAxis{});
    if (slot < 0) throw std::bad_alloc();
    auto& axis = axes.entries[slot];
    axis.stateIndex = index;
    axis.offset = index * sizeof(LONG);
    axis.current = &current.axes[index];
    track_storage::Initialize(axis.name, true);
    lrc_score_host::assignString(&axis.name, label);
    setAxisRange(slot, 0, 1);
}
void NativeJoystickHardwareDevice::addButton(const char* label) { addLabel(buttonNames, 32, label); }
void NativeJoystickHardwareDevice::addHat(const char* label) { addLabel(hatNames, 4, label); }
const char* NativeJoystickHardwareDevice::name() const { return Text(product); }
const char* NativeJoystickHardwareDevice::buttonName(int index) const { return labelAt(buttonNames, index); }
const char* NativeJoystickHardwareDevice::hatName(int index) const { return labelAt(hatNames, index); }
const char* NativeJoystickHardwareDevice::axisName(int index) const {
    return index >= 0 && index < axes.count ? Text(axes.entries[index].name) : nullptr;
}
int NativeJoystickHardwareDevice::buttonId(const char* label) const { return findLabel(buttonNames, label); }
int NativeJoystickHardwareDevice::hatId(const char* label) const { return findLabel(hatNames, label); }
int NativeJoystickHardwareDevice::axisId(const char* label) const {
    if (label)
        for (int i = 0; i < axes.count; ++i)
            if (!std::strcmp(Text(axes.entries[i].name), label)) return i;
    return -1;
}
void NativeJoystickHardwareDevice::setAxisRange(int index, float minimum, float maximum) {
    if (index < 0 || index >= axes.count) return;
    auto& axis = axes.entries[index];
    axis.scale = float((double(maximum) - minimum) / 64000);
    axis.bias = float(double(axis.scale) * 32000 + minimum);
}
bool NativeJoystickHardwareDevice::button(int index) const {
    SampleLock lock(joystick::sampleMutex);
    return index >= 0 && (current.buttons & (1u << (index & 31)));
}
double NativeJoystickHardwareDevice::axisPosition(int index) const {
    if (index < 0 || index >= axes.count) return 0;
    SampleLock lock(joystick::sampleMutex);
    const auto& axis = axes.entries[index];
    return double(*axis.current) * axis.scale + axis.bias;
}
int NativeJoystickHardwareDevice::hatPosition(int index) const {
    SampleLock lock(joystick::sampleMutex);
    return index >= 0 && index < hatNames.count ? current.hats[index] : -1;
}

void NativeJoystickHardwareDevice::acquire() {
    if (!directInputDevice) return;
    joystick::EffectLock lock(joystick::effectsMutex);
    if (restoring) return;
    const auto result = directInputDevice->Acquire();
    if (FAILED(result) || result == S_FALSE) return;
    // Restoring an effect can itself encounter a lost device.
    restoring = true;
    struct Reset { bool& flag; ~Reset() { flag = false; } } reset{restoring};
    for (int i = effects.count - 1; i >= 0; --i)
        if (auto* effect = effects.entries[i]) effect->restore();
}
void NativeJoystickHardwareDevice::unacquire() {
    if (directInputDevice) directInputDevice->Unacquire();
}
void NativeJoystickHardwareDevice::poll() {
    if (directInputDevice && polled && joystick::lost(directInputDevice->Poll())) {
        acquire();
        directInputDevice->Poll();
    }
}
void NativeJoystickHardwareDevice::readState() {
    if (!directInputDevice) return;
    DIJOYSTATE2 sample{};
    auto result = directInputDevice->GetDeviceState(sizeof(sample), &sample);
    if (joystick::lost(result)) {
        acquire();
        result = directInputDevice->GetDeviceState(sizeof(sample), &sample);
    }
    if (FAILED(result)) return;

    NativeJoystickListener* recipient;
    {
        SampleLock lock(joystick::sampleMutex);
        static_assert(offsetof(DIJOYSTATE2, rgdwPOV) == sizeof(current.axes));
        std::memcpy(current.axes, &sample, sizeof(current.axes));
        current.previousButtons = current.buttons;
        current.buttons = 0;
        for (unsigned i = 0; i < 32; ++i)
            if (sample.rgbButtons[i] & 0x80) current.buttons |= 1u << i;
        for (int i = 0; i < 4; ++i) {
            current.previousHats[i] = current.hats[i];
            const auto angle = sample.rgdwPOV[i];
            current.hats[i] = LOWORD(angle) == 0xffff ? -1 : static_cast<int>(angle);
        }
        recipient = listener;
    }
    if (recipient) recipient->changed(this, deviceIndex);
}
}
