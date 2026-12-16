#pragma once
#include "GuiInputDevices.h"
#include "../recovery/foundation_lifecycle.h"
#include <memory>
#include <vector>

namespace lrc::input {
enum class GuiInputKind {Keyboard, Mouse};
struct GuiInputClientRecord {std::uint32_t virtualTable;};
struct GuiInputModuleGlobals {
    GuiInputClientRecord* client;
    GuiInputDriverRecord* driver;
    foundation::ModuleRecord* module;
    std::uint32_t initializationWord, initializationCount;
};
static_assert(sizeof(GuiInputClientRecord) == 4 && sizeof(GuiInputModuleGlobals) == 20);

class GuiInputClassDriver {
public:
    virtual ~GuiInputClassDriver() = default;
    virtual void AttachClient(GuiInputClientRecord*) = 0; // native +20
    virtual GuiDeviceBackend* Device(std::int32_t index) = 0; // native +1C
};

// Semantic bridge for the original dual driver/live-state object. Raw native
// allocations remain in GuiInputDriverRecord and the snapshot records.
class GuiInputDeviceAdapter final : public InputDeviceDriver, public ButtonState {
public:
    GuiInputDeviceAdapter(GuiInputDriverRecord&, GuiInputKind,
        std::array<std::uint32_t, 8>& pressedKeys, foundation::ContainerAllocator*& snapshotAllocator,
        foundation::ContainerAllocator& globalDelete);
    std::uint8_t Enable(std::int32_t) override;
    ButtonState* State() override;
    void WriteState(foundation::ByteOutput&) override;
    ButtonState* ReadState(foundation::ByteInput*) override;
    const char* ButtonName(std::int32_t) override;
    void SelectDevice(std::int32_t) override;
    std::uint32_t Button(std::int32_t) override;
    void Position(float&, float&) override;
    void Destroy() override;
    GuiInputDriverRecord& Record() const {return record_;}
private:
    GuiInputDriverRecord& record_;
    GuiInputKind kind_;
    std::array<std::uint32_t, 8>& pressedKeys_;
    foundation::ContainerAllocator*& snapshotAllocator_;
    foundation::ContainerAllocator& globalDelete_;
};

void ResetGuiKeyboardModuleGlobals(GuiInputModuleGlobals&); // 00761D24
void ResetGuiMouseModuleGlobals(GuiInputModuleGlobals&); // 00762468
GuiInputDriverRecord* GetGuiKeyboardDriverRecord(const GuiInputModuleGlobals&); // 00761D14
const char* GuiKeyboardModuleName(); // 00761C10
const char* GuiMouseModuleName(); // 00762368
void DeleteGuiKeyboardModule(foundation::ModuleRecord&, std::uint32_t flags,
    foundation::ContainerAllocator& globalDelete); // 007617DC
void DeleteGuiMouseModule(foundation::ModuleRecord&, std::uint32_t flags,
    foundation::ContainerAllocator& globalDelete); // 00761D68

class GuiInputModule {
public:
    GuiInputModule(GuiInputKind, GuiInputModuleGlobals&, GuiInputClassDriver*& currentClassDriver,
        foundation::ContainerAllocator*& currentModuleAllocator,
        foundation::ContainerAllocator*& currentSnapshotAllocator,
        foundation::ContainerAllocator& globalDelete, foundation::ModuleRegistry&,
        InputDeviceRegistry&, std::array<std::uint32_t, 8>& pressedKeys);
    void Install(); // 00761C88 / 007623E0, actual ModuleRegistry and Set*Driver composition
    void Initialize(); // 00761C18 / 00762370
    void Shutdown(); // 00761C78 / 007623D0
    const char* Name() const;
    foundation::InitializationModule* Binding(foundation::ModuleRecord*);
    GuiInputDeviceAdapter* Adapter(GuiInputDriverRecord*);
private:
    GuiInputKind kind_;
    GuiInputModuleGlobals& globals_;
    GuiInputClassDriver*& classDriver_;
    foundation::ContainerAllocator*& moduleAllocator_;
    foundation::ContainerAllocator*& snapshotAllocator_;
    foundation::ContainerAllocator& globalDelete_;
    foundation::ModuleRegistry& modules_;
    InputDeviceRegistry& devices_;
    std::array<std::uint32_t, 8>& pressedKeys_;
    // Sidecars keep host virtual callbacks stable while the native globals are
    // reset or republished. Their allocation is not attributed to native code.
    std::vector<std::unique_ptr<foundation::InitializationModule>> bindings_;
    std::vector<std::unique_ptr<GuiInputDeviceAdapter>> adapters_;
};
} // namespace lrc::input
