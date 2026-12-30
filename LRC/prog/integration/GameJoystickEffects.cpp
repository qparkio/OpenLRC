#include "GameJoystickDirectInput.h"
#include <type_traits>

namespace lrc::game {
namespace {
using Description = NativePhysicalForceEffectDescription;
using Device = NativeJoystickHardwareDevice;
using joystick::EffectLock;
using joystick::effectsMutex;

LONG truncateLong(double n) {
    return n >= -2147483648. && n < 2147483648. ? static_cast<LONG>(n) : LONG_MIN;
}
DWORD truncatePeriod(double n) {
    if (!(n >= -0x1p63 && n < 0x1p63)) return 0;
    return static_cast<DWORD>(static_cast<std::int64_t>(n));
}
LONG force(float value, float minimum = -1.f) {
    if (!(value > minimum)) value = minimum;
    if (value > 1.f) value = 1.f;
    return static_cast<LONG>(double(value) * DI_FFNOMINALMAX);
}
double angle(float radians) {
    return double(radians) * 180 / 3.14159274f * 100;
}

struct EffectSetup {
    DWORD axes[3]{};
    LONG directions[3]{};
    DIEFFECT data{};

    bool prepare(const Device& device, const Description* desc) {
        if (!device.directInputDevice || !desc || desc->axisCount < 1 || desc->axisCount > 3) return false;
        for (int i = 0; i < desc->axisCount; ++i) {
            const int axis = desc->axes[i];
            if (axis < 0 || axis >= device.axes.count) return false;
            axes[i] = device.axes.entries[axis].offset;
        }
        switch (desc->directionMode) {
        case Description::Polar:
            data.dwFlags = DIEFF_POLAR;
            directions[0] = truncateLong(angle(desc->directions[0]));
            break;
        case Description::Spherical:
            data.dwFlags = DIEFF_SPHERICAL;
            for (int i = 0; i < desc->axisCount; ++i) directions[i] = truncateLong(angle(desc->directions[i]));
            break;
        case Description::Cartesian:
            data.dwFlags = DIEFF_CARTESIAN;
            for (int i = 0; i < desc->axisCount; ++i)
                directions[i] = truncateLong(double(desc->directions[i]) * DI_FFNOMINALMAX);
            break;
        default: return false;
        }
        data.dwSize = sizeof(data);
        data.dwFlags |= DIEFF_OBJECTOFFSETS;
        data.dwDuration = desc->duration > 0 ? static_cast<DWORD>(truncateLong(double(desc->duration) * DI_SECONDS)) : INFINITE;
        data.dwGain = DI_FFNOMINALMAX;
        data.dwTriggerButton = DIEB_NOTRIGGER;
        data.cAxes = desc->axisCount;
        data.rgdwAxes = axes;
        data.rglDirection = directions;
        return true;
    }
};

template<class Concrete, class Interface, class Parameters>
class Effect : public Interface {
public:
    explicit Effect(Device& device, int id = 0) : owner(device), kind(id) {}
    ~Effect() {
        if (handle) {
            handle->Unload();
            handle->Release();
        }
    }
    static void* operator new(std::size_t size) { return joystick::allocate(lrc_score_host::scoreAllocator, size); }
    static void operator delete(void* value) noexcept { lrc_score_host::releaseAnyMemory(value); }

    bool initialize(REFGUID guid, DIEFFECT& data) {
        if constexpr (std::is_same_v<Parameters, DIRAMPFORCE>) data.dwSamplePeriod = data.dwDuration;
        parameters(data);
        const auto result = owner.directInputDevice->CreateEffect(guid, &data, &handle, nullptr);
        if (FAILED(result) || !handle) return false;

        EffectLock lock(effectsMutex);
        auto& table = owner.effects;
        for (int i = table.count - 1; i >= 0; --i) {
            if (table.entries[i]) continue;
            table.entries[i] = this;
            return true;
        }
        NativePhysicalForceEffect* effect = this;
        return table.append(effect) >= 0;
    }
    void destroy() override {
        EffectLock lock(effectsMutex);
        auto& table = owner.effects;
        for (int i = table.count - 1; i >= 0; --i) {
            if (table.entries[i] == this) {
                table.entries[i] = nullptr;
                break;
            }
        }
        delete static_cast<Concrete*>(this);
    }
    void download() override { handle->Download(); }
    bool start(int repeats, bool solo) override {
        EffectLock lock(effectsMutex);
        if (FAILED(handle->Start(repeats > 0 ? DWORD(repeats) : INFINITE, solo ? DIES_SOLO : 0))) return false;
        iterations = repeats;
        exclusive = solo;
        restart = repeats == 0;
        return true;
    }
    bool playing() override {
        DWORD flags = 0;
        return SUCCEEDED(handle->GetEffectStatus(&flags)) && (flags & (DIEGES_PLAYING | DIEGES_EMULATED));
    }
    void stop() override {
        EffectLock lock(effectsMutex);
        handle->Stop();
        restart = false;
    }
    void update() override {
        EffectLock lock(effectsMutex);
        DIEFFECT data{};
        parameters(data);
        send(data, DIEP_TYPESPECIFICPARAMS);
    }
    void restore() override {
        EffectLock lock(effectsMutex);
        download();
        update();
        if (restart) start(iterations, exclusive);
    }
    void setPolar(float radians) override { direction(DIEFF_POLAR, angle(radians), 0, 0); }
    void setSpherical(float x, float y, float z) override { direction(DIEFF_SPHERICAL, angle(x), angle(y), angle(z)); }
    void setCartesian(float x, float y, float z) override {
        // Subsequent Cartesian changes are already in DirectInput units.
        direction(DIEFF_CARTESIAN, x, y, z);
    }
protected:
    IDirectInputEffect* handle = nullptr;
    Device& owner;
    int kind;
    int iterations = 0;
    bool exclusive = false, restart = false;
    Parameters params{};
private:
    void parameters(DIEFFECT& data) {
        data.dwSize = sizeof(data);
        data.cbTypeSpecificParams = sizeof(params);
        data.lpvTypeSpecificParams = &params;
    }
    void send(DIEFFECT& data, DWORD flags) {
        if (joystick::lost(handle->SetParameters(&data, flags))) {
            owner.acquire();
            handle->SetParameters(&data, flags);
        }
    }
    void direction(DWORD mode, double x, double y, double z) {
        EffectLock lock(effectsMutex);
        LONG values[] = {truncateLong(x), truncateLong(y), truncateLong(z)};
        DIEFFECT data{};
        data.dwSize = sizeof(data);
        data.dwFlags = mode;
        data.rglDirection = values;
        send(data, DIEP_DIRECTION);
    }
};

struct Condition final : Effect<Condition, JoystickCondition, DICONDITION> {
    Condition(Device& device, int id) : Effect(device, id) { params.lDeadBand = DI_FFNOMINALMAX; }
    int type() const override { return kind; }
    void setCenter(float value) override {
        EffectLock lock(effectsMutex);
        params.lOffset = force(value);
    }
    void setCoefficient(bool negative, float value) override {
        EffectLock lock(effectsMutex);
        (negative ? params.lNegativeCoefficient : params.lPositiveCoefficient) = force(value);
    }
    void setSaturation(bool positive, float value) override {
        EffectLock lock(effectsMutex);
        (positive ? params.dwPositiveSaturation : params.dwNegativeSaturation) = force(value, 0);
    }
    void setDeadzone(float value) override {
        EffectLock lock(effectsMutex);
        params.lDeadBand = force(value, 0);
    }
};
struct Constant final : Effect<Constant, JoystickConstant, DICONSTANTFORCE> {
    Constant(Device& device, float value) : Effect(device) { setMagnitude(value); }
    void setMagnitude(float value) override {
        EffectLock lock(effectsMutex);
        params.lMagnitude = force(value);
    }
};
struct Periodic final : Effect<Periodic, JoystickPeriodic, DIPERIODIC> {
    Periodic(Device& device, int id) : Effect(device, id) { params.dwPeriod = 1000; }
    int type() const override { return kind; }
    void setMagnitude(float value) override {
        EffectLock lock(effectsMutex);
        params.dwMagnitude = force(value, 0);
    }
    void setOffset(float value) override {
        EffectLock lock(effectsMutex);
        params.lOffset = force(value);
    }
    void setPeriod(float seconds) override {
        EffectLock lock(effectsMutex);
        params.dwPeriod = seconds > 0 ? truncatePeriod(double(seconds) * DI_SECONDS) : 1;
    }
    void setPhase(float radians) override {
        EffectLock lock(effectsMutex);
        params.dwPhase = truncatePeriod(angle(radians));
    }
};
struct Ramp final : Effect<Ramp, JoystickRamp, DIRAMPFORCE> {
    Ramp(Device& device, float start, float end) : Effect(device) {
        setStart(start);
        setEnd(end);
    }
    void setStart(float value) override {
        EffectLock lock(effectsMutex);
        params.lStart = force(value);
    }
    void setEnd(float value) override {
        EffectLock lock(effectsMutex);
        params.lEnd = force(value);
    }
};
static_assert(sizeof(Condition) == 0x30 && sizeof(Constant) == 0x1c);
static_assert(sizeof(Periodic) == 0x28 && sizeof(Ramp) == 0x20);

template<class T, class... Args>
T* create(Device& device, const Description* desc, REFGUID guid, Args... args) {
    EffectSetup setup;
    if (!setup.prepare(device, desc)) return nullptr;
    auto effect = std::make_unique<T>(device, args...);
    if (!effect->initialize(guid, setup.data)) return nullptr;
    return effect.release();
}
}
JoystickCondition* NativeJoystickHardwareDevice::createCondition(int type, const Description* desc) {
    const GUID* const ids[] = {&GUID_Friction, &GUID_Damper, &GUID_Inertia, &GUID_Spring};
    if (type < JoystickCondition::Friction || type > JoystickCondition::Spring) return nullptr;
    return create<Condition>(*this, desc, *ids[type - 1], type);
}
JoystickConstant* NativeJoystickHardwareDevice::createConstant(const Description* desc, float magnitude) {
    return create<Constant>(*this, desc, GUID_ConstantForce, magnitude);
}
JoystickPeriodic* NativeJoystickHardwareDevice::createPeriodic(int type, const Description* desc) {
    const GUID* const ids[] = {&GUID_Square, &GUID_Sine, &GUID_Triangle, &GUID_SawtoothUp, &GUID_SawtoothDown};
    if (type < JoystickPeriodic::Square || type > JoystickPeriodic::SawDown) return nullptr;
    return create<Periodic>(*this, desc, *ids[type - 1], type);
}
JoystickRamp* NativeJoystickHardwareDevice::createRamp(const Description* desc, float start, float end) {
    return create<Ramp>(*this, desc, GUID_RampForce, start, end);
}
}
