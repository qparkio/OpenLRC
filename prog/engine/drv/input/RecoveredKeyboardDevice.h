#pragma once
#include "../../core/GuiInputDevices.h"
#include "../../core/GuiInputEvents.h"
#include <array>

namespace lrc::input {
struct KeyboardDeviceRecord;
class KeyboardDeviceClient {
public:
    virtual ~KeyboardDeviceClient() = default;
    virtual void Attached(KeyboardDeviceRecord&) = 0; // native +00
    virtual void Detached(KeyboardDeviceRecord&) = 0; // +04
    virtual void Pressed(KeyboardDeviceRecord&, std::int32_t scan, std::int32_t repeated) = 0; // +08
    virtual void Released(KeyboardDeviceRecord&, std::int32_t scan) = 0; // +0C
};
struct KeyboardDeviceRecord {
    std::uint32_t virtualTable;
    KeyboardDeviceClient* client;
    GuiKeyboardState state;
};
static_assert(sizeof(KeyboardDeviceRecord) == 44 && offsetof(KeyboardDeviceRecord, state) == 8);
// Separate native globals: state at 009B8700, modifier table at 009B8740.
// This semantic grouping does not claim those globals are adjacent in memory.
struct SharedKeyboardState {
    GuiKeyboardState state;
    std::array<std::uint8_t, 256> modifierBits;
};
using KeyboardNames = std::array<const char*, 256>;
const KeyboardNames& OriginalKeyboardNames(); // literal table at 0092FBE0
void InitializeKeyboardModifierTable(std::array<std::uint8_t, 256>&); // 007FE5B0
KeyboardDeviceRecord& ConstructKeyboardDevice(KeyboardDeviceRecord&); // 007FE790
void DestroyKeyboardDevice(KeyboardDeviceRecord&); // 007FE7BC
void KeyboardKeyDown(KeyboardDeviceRecord&, SharedKeyboardState&, std::int32_t scan); // 007FE7E0
void KeyboardKeyUp(KeyboardDeviceRecord&, SharedKeyboardState&, std::int32_t scan); // 007FE844
void SetKeyboardDeviceClient(KeyboardDeviceRecord&, KeyboardDeviceClient*); // 007FE8A8
std::int32_t KeyboardButtonCount(); // 007FE8D8
const char* KeyboardButtonName(const KeyboardNames&, std::int32_t scan); // 007FE8E0
const GuiKeyboardState& KeyboardDeviceState(const KeyboardDeviceRecord&); // 007FEFD0; shared +08 getter

class KeyboardBackendAdapter final : public GuiKeyboardBackend {
public:
    explicit KeyboardBackendAdapter(KeyboardDeviceRecord& record, const KeyboardNames& names = OriginalKeyboardNames())
        : record_(record), names_(names) {}
    const GuiKeyboardState& State() override {return KeyboardDeviceState(record_);}
    const char* ButtonName(std::int32_t scan) override {return KeyboardButtonName(names_, scan);}
    KeyboardDeviceRecord& Record() const {return record_;}
private:
    KeyboardDeviceRecord& record_;
    const KeyboardNames& names_;
};

// Adapter for the original GUI client table A0B0DC. Its attach/detach entries
// are the same native no-op 004010C4; key entries invoke the recovered producers.
class GuiKeyboardClientAdapter final : public KeyboardDeviceClient {
public:
    GuiKeyboardClientAdapter(GuiInputEventRuntime& runtime, GuiKeyboardBackend& backend)
        : runtime_(runtime), backend_(backend) {}
    void Attached(KeyboardDeviceRecord&) override {}
    void Detached(KeyboardDeviceRecord&) override {}
    void Pressed(KeyboardDeviceRecord&, std::int32_t scan, std::int32_t repeated) override {
        EmitGuiKeyboardDown(runtime_, backend_, scan, repeated);
    }
    void Released(KeyboardDeviceRecord&, std::int32_t scan) override {
        EmitGuiKeyboardUp(runtime_, backend_, scan);
    }
private:
    GuiInputEventRuntime& runtime_;
    GuiKeyboardBackend& backend_;
};
} // namespace lrc::input
