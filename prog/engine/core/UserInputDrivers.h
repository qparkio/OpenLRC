#pragma once
#include "../recovery/foundation_containers.h"
#include "../recovery/foundation.h"
#include <array>

namespace lrc::input {

class ButtonState {
public:
    virtual ~ButtonState() = default;
    virtual std::uint32_t Button(std::int32_t code) = 0; // native +0C, full EAX returned
    virtual void Position(float& x, float& y) { // mouse snapshot virtual +14
        (void)x; (void)y;
        throw foundation::StreamError("snapshot does not provide mouse coordinates");
    }
    virtual void Destroy() = 0; // native deleting slot +00 with flag 1
};
class InputDeviceDriver {
public:
    virtual ~InputDeviceDriver() = default;
    virtual std::uint8_t Enable(std::int32_t enabled) = 0; // +0C
    virtual ButtonState* State() = 0;                     // +10
    virtual void WriteState(foundation::ByteOutput&) {    // +14
        throw foundation::StreamError("input driver does not expose a state serializer");
    }
    virtual ButtonState* ReadState(foundation::ByteInput*) = 0; // +18, owning snapshot
    virtual const char* ButtonName(std::int32_t code) = 0; // +1C
    virtual void SelectDevice(std::int32_t index) = 0;     // +20
};
struct InputDeviceProviders {
    void* context;
    InputDeviceDriver* (*mouse)(void*);    // original getter 006DF44C
    InputDeviceDriver* (*keyboard)(void*);// original getter 006DF46C
    InputDeviceDriver* (*joystick)(void*) = nullptr; // optional 009A19C8
};
struct InputDeviceRegistry {
    InputDeviceDriver* mouse = nullptr;    // 009A1D50
    InputDeviceDriver* keyboard = nullptr; // 009A1D54
};
InputDeviceDriver* GetMouseDriver(const InputDeviceRegistry&); // 006DF44C
InputDeviceDriver* GetKeyboardDriver(const InputDeviceRegistry&); // 006DF46C
void SetMouseDriver(InputDeviceRegistry&, InputDeviceDriver*); // 006DF454
void SetKeyboardDriver(InputDeviceRegistry&, InputDeviceDriver*); // 006DF474
InputDeviceDriver* GetInputDevice(InputDeviceProviders&, std::int32_t device); // 006C9BA8
std::uint32_t ReadInputButton(InputDeviceProviders&, std::int32_t device, std::int32_t code); // 006C9DF0
const char* GetInputButtonName(InputDeviceProviders&, std::int32_t device, std::int32_t code); // 006CA1E0

struct KeyboardTranslationState {
    std::uint32_t virtualTable = 0;
    std::array<std::uint8_t, 256> keys{};
};
static_assert(sizeof(KeyboardTranslationState) == 260);
void DeleteWin32Keyboard(KeyboardTranslationState*, std::uint32_t flags,
    foundation::ContainerAllocator& globalDeleteAllocator); // 007FDD28
class KeyboardTranslationApi {
public:
    virtual ~KeyboardTranslationApi() = default;
    virtual std::int32_t Capture(std::uint8_t* keys) = 0;
    virtual std::uint32_t MapKey(std::uint32_t scan, std::uint32_t mapping) = 0;
    virtual std::int32_t ToCharacter(std::uint32_t key, std::uint32_t scan, const std::uint8_t* keys,
        std::uint8_t* output, std::uint32_t flags) = 0;
};
class Win32KeyboardTranslationApi final : public KeyboardTranslationApi {
public:
    std::int32_t Capture(std::uint8_t*) override;
    std::uint32_t MapKey(std::uint32_t, std::uint32_t) override;
    std::int32_t ToCharacter(std::uint32_t, std::uint32_t, const std::uint8_t*, std::uint8_t*, std::uint32_t) override;
};
// Native constructs a returned String in fresh storage. The host output must
// likewise be freshly constructed with the current default string allocator.
void GetWin32TextDriverName(foundation::StringBuffer&); // 007FDD40, "Win32Drv"
std::int32_t CaptureWin32Keyboard(KeyboardTranslationState&, KeyboardTranslationApi&); // 007FDE10
std::uint8_t TranslateWin32ScanCode(KeyboardTranslationState&, KeyboardTranslationApi&, std::uint32_t scan,
    std::uint8_t printableOnly); // 007FDE1C

struct DriverExitRegistration {
    void* context;
    void (*add)(void*, void (*)(void*), void*);
};
class TextInputDriver {
public:
    virtual ~TextInputDriver() = default;
    virtual void Name(foundation::StringBuffer&) = 0;
    virtual std::int32_t Capture() = 0;
    virtual std::uint8_t Translate(std::uint32_t scan, std::uint8_t printableOnly) = 0;
};
class Win32TextInput final : public TextInputDriver {
public:
    Win32TextInput(KeyboardTranslationState& state, KeyboardTranslationApi& api) : state_(state), api_(api) {}
    void Name(foundation::StringBuffer& output) override {GetWin32TextDriverName(output);}
    std::int32_t Capture() override {return CaptureWin32Keyboard(state_, api_);}
    std::uint8_t Translate(std::uint32_t scan, std::uint8_t only) override {return TranslateWin32ScanCode(state_, api_, scan, only);}
private:
    KeyboardTranslationState& state_;
    KeyboardTranslationApi& api_;
};
struct BuiltinTextDriverState {
    std::uint8_t singletonInitialized = 0, registryInitialized = 0;
    KeyboardTranslationState keyboard;
    foundation::RawStorage drivers;
    foundation::ContainerAllocator* allocator = nullptr;
};
class BuiltinTextDriverRegistry {
public:
    BuiltinTextDriverRegistry(BuiltinTextDriverState&, TextInputDriver& builtin,
        foundation::ContainerAllocator& registryAllocator, foundation::ContainerAllocator& strings,
        DriverExitRegistration);
    TextInputDriver* Builtin(); // 007FDE74
    foundation::RawStorage& Registry(); // 007FDBBC
    TextInputDriver* Find(const char* name); // 007FDAB4
    void ReleaseArrayOnly(); // 007FDA54, retains all stored words
    void DestroyBuiltin();   // 007FDEA4, changes only the static vtable identity
private:
    BuiltinTextDriverState& state_;
    TextInputDriver& builtin_;
    foundation::ContainerAllocator &registryAllocator_, &strings_;
    DriverExitRegistration exits_;
};

struct TextDriverSelection {
    BuiltinTextDriverRegistry& registry;
    bool lookupInstalled = false; // original getDriverProc address at 009A1960
    std::uintptr_t module = 0;    // 009A1964
    TextInputDriver* active = nullptr; // 009A19CC
    void* diagnosticsContext = nullptr;
    void (*missingDriver)(void*, const char* source, std::int32_t line, const char* name) = nullptr;
};
void InstallTextDriverLookup(TextDriverSelection&); // 006CA274, statically binds 007FDAB4
void ResetTextDriverSelection(TextDriverSelection&); // 006CA2B0, retains lookup binding
void SelectTextDriver(TextDriverSelection&, const char* name); // 006CA2C0
TextInputDriver* SelectedTextDriver(const TextDriverSelection&); // 006CA2F8

} // namespace lrc::input
