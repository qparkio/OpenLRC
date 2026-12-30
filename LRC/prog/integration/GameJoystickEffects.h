#pragma once
#include <cstdint>
#include <cstddef>

namespace lrc::game {
struct NativePhysicalForceEffectDescription {
    enum Direction : std::uint32_t { Polar = 1, Spherical = 2, Cartesian = 3 };
    std::uint32_t directionMode;
    std::int32_t axisCount;
    std::int32_t axes[3]; // indices in device enumeration order
    float directions[3];
    float duration; // seconds, nonpositive means continuous
};

// The first ten slots are shared. Each DirectInput effect owns its COM handle
// and detaches itself from the device on destruction.
struct NativePhysicalForceEffect {
    virtual void destroy() = 0;
    virtual void download() = 0;
    virtual bool start(int repeats, bool solo) = 0;
    virtual bool playing() = 0;
    virtual void stop() = 0;
    virtual void update() = 0;
    virtual void restore() = 0;
    virtual void setPolar(float radians) = 0;
    virtual void setSpherical(float x, float y, float z) = 0;
    virtual void setCartesian(float x, float y, float z) = 0;
protected:
    ~NativePhysicalForceEffect() = default;
};
struct JoystickCondition : NativePhysicalForceEffect {
    enum Type { Friction = 1, Damper, Inertia, Spring };
    virtual int type() const = 0;
    virtual void setCenter(float value) = 0;
    virtual void setCoefficient(bool negative, float value) = 0;
    virtual void setSaturation(bool positive, float value) = 0;
    virtual void setDeadzone(float value) = 0;
};
struct JoystickConstant : NativePhysicalForceEffect {
    virtual void setMagnitude(float value) = 0;
};
struct JoystickPeriodic : NativePhysicalForceEffect {
    enum Type { Square = 1, Sine, Triangle, SawUp, SawDown };
    virtual int type() const = 0;
    virtual void setMagnitude(float value) = 0;
    virtual void setOffset(float value) = 0;
    virtual void setPeriod(float seconds) = 0;
    virtual void setPhase(float radians) = 0;
};
struct JoystickRamp : NativePhysicalForceEffect {
    virtual void setStart(float value) = 0;
    virtual void setEnd(float value) = 0;
};
static_assert(sizeof(NativePhysicalForceEffectDescription) == 0x24);
static_assert(offsetof(NativePhysicalForceEffectDescription, directions) == 0x14);
static_assert(offsetof(NativePhysicalForceEffectDescription, duration) == 0x20);
}
