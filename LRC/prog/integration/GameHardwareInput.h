#pragma once
#include "GameProcessInput.h"
#include "GameNativeModules.h"
#include "GameJoystickSetup.h"
#include <atomic>
#include <memory>
#include <new>
struct IDirectInputDevice8A;

namespace lrc::game {
struct NativeJoystickState {
    std::int32_t axes[8];
    std::uint32_t buttons, previousButtons;
    std::int32_t hats[4], previousHats[4];
};
struct NativeJoystickListener {
    virtual void attach(NativeJoystickDevice*) {}
    virtual void detach(NativeJoystickDevice*) {}
    virtual void changed(NativeJoystickDevice*, int index);
};
struct NativeJoystickAxis {
    int stateIndex, offset;
    float bias, scale;
    std::int32_t* current;
    NativeScoreString name;
};

struct NativeJoystickHardwareDevice final : NativeJoystickDevice {
    IDirectInputDevice8A* directInputDevice;
    NativeJoystickListener* listener = nullptr;
    NativeJoystickState current{};
    ScoreNativeTable<NativePhysicalForceEffect*> effects;
    void* notificationEvent = nullptr;
    int deviceIndex = -1;
    bool polled;
    bool restoring = false;
    ScoreNativeTable<NativeScoreString> buttonNames;
    ScoreNativeTable<NativeJoystickAxis> axes;
    ScoreNativeTable<NativeScoreString> hatNames;
    NativeScoreString product;

    NativeJoystickHardwareDevice(IDirectInputDevice8A*, bool needsPoll);
    ~NativeJoystickHardwareDevice();
    NativeJoystickHardwareDevice(const NativeJoystickHardwareDevice&) = delete;
    NativeJoystickHardwareDevice& operator=(const NativeJoystickHardwareDevice&) = delete;
    static void* operator new(std::size_t);
    static void operator delete(void* value) noexcept { lrc_score_host::releaseAnyMemory(value); }

    void addAxis(int index, const char* label);
    void addButton(const char* label);
    void addHat(const char* label);
    void acquire();
    void unacquire();
    void poll();
    void readState();
    const char* name() const override;
    const NativeJoystickState* state() const override { return &current; }
    void attachClient(NativeJoystickListener*) override;
    NativeJoystickListener* client() const override { return listener; }
    int buttonCount() const override { return buttonNames.count; }
    const char* buttonName(int index) const override;
    int axisCount() const override { return axes.count; }
    const char* axisName(int index) const override;
    int hatCount() const override { return hatNames.count; }
    const char* hatName(int index) const override;
    int buttonId(const char* label) const override;
    int axisId(const char* label) const override;
    int hatId(const char* label) const override;
    void setAxisRange(int index, float minimum, float maximum) override;
    bool button(int index) const override;
    double axisPosition(int index) const override;
    int hatPosition(int index) const override;
    JoystickCondition* createCondition(int type, const NativePhysicalForceEffectDescription*) override;
    JoystickConstant* createConstant(const NativePhysicalForceEffectDescription*, float magnitude) override;
    JoystickPeriodic* createPeriodic(int type, const NativePhysicalForceEffectDescription*) override;
    JoystickRamp* createRamp(const NativePhysicalForceEffectDescription*, float start, float end) override;
};

struct NativeJoystickHardwareRegistry final : NativeJoystickDeviceRegistry {
    ScoreNativeTable<NativeJoystickHardwareDevice*> devices;
    ScoreNativeTable<void*> waitHandles;
    NativeJoystickListener* listener = nullptr;
    std::atomic<std::uint8_t> enabled{0};
    void* controlEvent;
    enum class Command : std::uint32_t { Idle, Resume, Pause, Stop, Acknowledged };
    std::atomic<Command> workerCommand{Command::Idle};
    void* workerThread = nullptr;

    NativeJoystickHardwareRegistry();
    ~NativeJoystickHardwareRegistry();
    static void* operator new(std::size_t);
    static void operator delete(void* value) noexcept { lrc_score_host::releaseAnyMemory(value); }
    void enable(std::uint8_t value) override;
    void acquire() override;
    void unacquire() override;
    void shutdown() override;
    void refresh() override;
    int deviceCount() const override { return devices.count; }
    void poll() override;
    NativeJoystickDevice* device(int index) const override;
    void attachClient(NativeJoystickListener*) override;
    void sample();
private:
    void command(Command);
    void clearDevices();
};

struct NativeJoystickDriver;
struct NativeJoystickSnapshot;
struct NativeJoystickButtonState {
    virtual ~NativeJoystickButtonState() = default;
    virtual NativeJoystickDriver* driver() = 0;
    virtual std::uint32_t buttons() const = 0;
    virtual std::uint32_t button(int code) const = 0;
    virtual std::uint32_t unusedWord(std::uint32_t) const { return 0; }
};
struct JoystickDriverInterface {
    virtual ~JoystickDriverInterface() = default;
    virtual int deviceId() const = 0;
    virtual int type() const = 0;
    virtual std::uint8_t enable(int mode) = 0;
    virtual NativeJoystickButtonState* state() = 0;
    virtual void writeState(foundation::ByteOutput&) = 0;
    virtual NativeJoystickSnapshot* readState(foundation::ByteInput&) = 0;
    virtual const char* buttonName(int code) = 0;
    virtual void selectDevice(int index) = 0;
};
struct NativeJoystickDriver final : JoystickDriverInterface, NativeJoystickButtonState {
    int deviceIndex = 0;
    NativeScoreString name;
    NativeJoystickDriver();
    ~NativeJoystickDriver() override;
    static void* operator new(std::size_t);
    static void operator delete(void* value) noexcept { lrc_score_host::releaseAnyMemory(value); }
    int deviceId() const override { return deviceIndex + 3; }
    int type() const override { return 3; }
    std::uint8_t enable(int mode) override { return mode == 1 || mode == 3; }
    NativeJoystickButtonState* state() override { return this; }
    void writeState(foundation::ByteOutput&) override {} // legacy driver writes no snapshot
    NativeJoystickSnapshot* readState(foundation::ByteInput&) override;
    const char* buttonName(int code) override;
    void selectDevice(int index) override { deviceIndex = index; }
    NativeJoystickDriver* driver() override { return this; }
    std::uint32_t buttons() const override;
    std::uint32_t button(int code) const override;
private:
    NativeJoystickDevice* selected() const;
};
struct NativeJoystickSnapshot final : NativeJoystickButtonState {
    NativeJoystickState saved;
    NativeJoystickDriver* source;
    NativeJoystickSnapshot(NativeJoystickDriver&, foundation::ByteInput&);
    static void* operator new(std::size_t);
    static void operator delete(void* value) noexcept { lrc_score_host::releaseAnyMemory(value); }
    NativeJoystickDriver* driver() override { return source; }
    std::uint32_t buttons() const override { return saved.buttons; }
    // Decoded driver queries use the source's mode predicate (0054473C).
    std::uint32_t button(int code) const override { return source->enable(code); }
};
using NativeJoystickDriverGetter=NativeJoystickDriver* (__cdecl*)();
struct GameHardwareInputState {
    NativeJoystickDriver*& driver; //00932994
    NativeGameModule*& module; //00932998
    NativeJoystickListener*& listener; //00932990
    NativeJoystickDeviceRegistry*& devices; //009329a4
    NativeJoystickDriverGetter& provider; //009a19c8
    std::uint8_t& joystickPresent; //00932cc8
    std::uint8_t& joystickEnabled; //00932cc9
};
//Owns only semantic driver/snapshot adapters. COM devices, raw Tabs and module
//state follow their original native lifetimes using the sole process allocator.
class GameHardwareInputServices final {
public:
    GameHardwareInputServices(GameHardwareInputState,GameProcessFoundation&,GameProcessInput&);
    ~GameHardwareInputServices();
    void Activate();
    void Deactivate() noexcept;
    static GameHardwareInputServices& Required();
    input::InputDeviceDriver* Driver();
    GameHardwareInputState state;
    GameProcessFoundation& foundation;
    GameProcessInput& input;
private:
    struct State;
    std::unique_ptr<State> adapters_;
};
void InitializeProcessGameGlobals(); //005450cc
NativeJoystickDeviceRegistry* CreateGameJoystickRegistry(); //005925a4
void InitializeGameJoystickModule(); //00545058
void ShutdownGameJoystickModule(); //005450a8
NativeJoystickDriver* GameJoystickNativeDriver(); //005450c4
}
static_assert(sizeof(lrc::game::NativeJoystickState)==0x48);
static_assert(sizeof(lrc::game::NativeJoystickAxis)==0x24);
static_assert(sizeof(lrc::game::NativeJoystickHardwareDevice)==0xb0);
static_assert(offsetof(lrc::game::NativeJoystickHardwareDevice,current)==0x0c);
static_assert(offsetof(lrc::game::NativeJoystickHardwareDevice,effects)==0x54);
static_assert(offsetof(lrc::game::NativeJoystickHardwareDevice,notificationEvent)==0x64);
static_assert(offsetof(lrc::game::NativeJoystickHardwareDevice,axes)==0x80);
static_assert(offsetof(lrc::game::NativeJoystickHardwareDevice,product)==0xa0);
static_assert(sizeof(lrc::game::NativeJoystickHardwareRegistry)==0x38);
static_assert(offsetof(lrc::game::NativeJoystickHardwareRegistry,enabled)==0x28);
static_assert(offsetof(lrc::game::NativeJoystickHardwareRegistry,workerCommand)==0x30);
static_assert(offsetof(lrc::game::NativeJoystickDriver,deviceIndex)==8);
static_assert(sizeof(lrc::game::NativeJoystickDriver)==0x1c);
static_assert(sizeof(lrc::game::NativeJoystickSnapshot)==0x50);
