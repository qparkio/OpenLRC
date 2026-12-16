#include "GuiInputModules.h"
#include <cstring>

namespace lrc::input {
GuiInputDeviceAdapter::GuiInputDeviceAdapter(GuiInputDriverRecord& record, GuiInputKind kind,
        std::array<std::uint32_t, 8>& pressedKeys, foundation::ContainerAllocator*& snapshots,
        foundation::ContainerAllocator& globalDelete)
    : record_(record), kind_(kind), pressedKeys_(pressedKeys), snapshotAllocator_(snapshots), globalDelete_(globalDelete) {}
std::uint8_t GuiInputDeviceAdapter::Enable(std::int32_t mode) {
    return kind_ == GuiInputKind::Keyboard ? EnableGuiKeyboard(mode) : EnableGuiMouse(mode);
}
ButtonState* GuiInputDeviceAdapter::State() {return this;}
void GuiInputDeviceAdapter::WriteState(foundation::ByteOutput& output) {
    if (kind_ == GuiInputKind::Keyboard) WriteGuiKeyboardState(record_, pressedKeys_, output);
    else WriteGuiMouseState(record_, output);
}
ButtonState* GuiInputDeviceAdapter::ReadState(foundation::ByteInput* input) {
    if (!input) throw foundation::StreamError("native GUI snapshot requires a non-null stream");
    if (kind_ == GuiInputKind::Keyboard)
        return OwnGuiKeyboardSnapshot(ReadGuiKeyboardSnapshot(*input, &record_, *snapshotAllocator_), globalDelete_);
    return OwnGuiMouseSnapshot(ReadGuiMouseSnapshot(*input, &record_, *snapshotAllocator_), globalDelete_);
}
const char* GuiInputDeviceAdapter::ButtonName(std::int32_t key) {return GuiInputButtonName(record_, key);}
void GuiInputDeviceAdapter::SelectDevice(std::int32_t) {
    throw foundation::StreamError("GUI keyboard/mouse driver has no joystick device selector");
}
std::uint32_t GuiInputDeviceAdapter::Button(std::int32_t key) {
    return kind_ == GuiInputKind::Keyboard ? GuiKeyboardButton(record_, key) : GuiMouseButton(record_, key);
}
void GuiInputDeviceAdapter::Position(float& x, float& y) {
    if (kind_ != GuiInputKind::Mouse) throw foundation::StreamError("GUI keyboard does not provide pointer coordinates");
    GuiMouseCoordinates result;
    GuiMousePosition(record_, result);
    std::memcpy(&x, &result.x, 4);
    std::memcpy(&y, &result.y, 4);
}
void GuiInputDeviceAdapter::Destroy() {DeleteGuiInputDriverFromState(&record_.stateVirtualTable, 1, globalDelete_);}

namespace {
void ResetGlobals(GuiInputModuleGlobals& globals) {
    globals.initializationWord = 0;
    globals.initializationCount = 1;
    globals.client = nullptr;
    globals.driver = nullptr;
    globals.module = nullptr;
}
void DeleteModule(foundation::ModuleRecord& module, std::uint32_t flags, foundation::ContainerAllocator& allocator) {
    foundation::DestroyModuleBase(module);
    if (flags & 1) allocator.release(allocator.context, &module);
}
}
void ResetGuiKeyboardModuleGlobals(GuiInputModuleGlobals& globals) {ResetGlobals(globals);}
void ResetGuiMouseModuleGlobals(GuiInputModuleGlobals& globals) {ResetGlobals(globals);}
GuiInputDriverRecord* GetGuiKeyboardDriverRecord(const GuiInputModuleGlobals& globals) {return globals.driver;}
const char* GuiKeyboardModuleName() {return "GUI kbd";}
const char* GuiMouseModuleName() {return "GUI mouse";}
void DeleteGuiKeyboardModule(foundation::ModuleRecord& module, std::uint32_t flags, foundation::ContainerAllocator& allocator) {
    DeleteModule(module, flags, allocator);
}
void DeleteGuiMouseModule(foundation::ModuleRecord& module, std::uint32_t flags, foundation::ContainerAllocator& allocator) {
    DeleteModule(module, flags, allocator);
}

GuiInputModule::GuiInputModule(GuiInputKind kind, GuiInputModuleGlobals& globals, GuiInputClassDriver*& classDriver,
        foundation::ContainerAllocator*& moduleAllocator, foundation::ContainerAllocator*& snapshotAllocator,
        foundation::ContainerAllocator& globalDelete, foundation::ModuleRegistry& modules,
        InputDeviceRegistry& devices, std::array<std::uint32_t, 8>& pressedKeys)
    : kind_(kind), globals_(globals), classDriver_(classDriver), moduleAllocator_(moduleAllocator),
      snapshotAllocator_(snapshotAllocator), globalDelete_(globalDelete), modules_(modules), devices_(devices), pressedKeys_(pressedKeys) {}

const char* GuiInputModule::Name() const {return kind_ == GuiInputKind::Keyboard ? GuiKeyboardModuleName() : GuiMouseModuleName();}
foundation::InitializationModule* GuiInputModule::Binding(foundation::ModuleRecord* record) {
    if (!record) return nullptr;
    for (auto& binding : bindings_) if (&binding->record == record) return binding.get();
    auto binding = std::make_unique<foundation::InitializationModule>(foundation::InitializationModule{
        *record, this,
        [](foundation::InitializationModule& m) {return static_cast<GuiInputModule*>(m.context)->Name();},
        [](foundation::InitializationModule& m) {static_cast<GuiInputModule*>(m.context)->Initialize();},
        [](foundation::InitializationModule& m) {static_cast<GuiInputModule*>(m.context)->Shutdown();}});
    auto* result = binding.get();
    bindings_.push_back(std::move(binding));
    return result;
}
GuiInputDeviceAdapter* GuiInputModule::Adapter(GuiInputDriverRecord* record) {
    if (!record) return nullptr;
    for (auto& adapter : adapters_) if (&adapter->Record() == record) return adapter.get();
    auto adapter = std::make_unique<GuiInputDeviceAdapter>(*record, kind_, pressedKeys_, snapshotAllocator_, globalDelete_);
    auto* result = adapter.get();
    adapters_.push_back(std::move(adapter));
    return result;
}
void GuiInputModule::Install() {
    auto* module = globals_.module;
    if (!module) {
        auto& allocator = *moduleAllocator_;
        module = static_cast<foundation::ModuleRecord*>(allocator.allocate(allocator.context, sizeof(foundation::ModuleRecord)));
        if (module) {
            foundation::ConstructMaskedModule(*module, 5, 100);
            module->virtualTable = kind_ == GuiInputKind::Keyboard ? 0x00a0b0f4 : 0x00a0b200;
        }
        globals_.module = module;
    }
    modules_.Register(Binding(module));
    if (!globals_.driver) {
        auto& allocator = *moduleAllocator_;
        auto* driver = static_cast<GuiInputDriverRecord*>(allocator.allocate(allocator.context, sizeof(GuiInputDriverRecord)));
        if (driver) *driver = {kind_ == GuiInputKind::Keyboard ? 0x00a0b09cu : 0x00a0b188u,
            kind_ == GuiInputKind::Keyboard ? 0x00a0b0bcu : 0x00a0b1b8u, nullptr};
        globals_.driver = driver;
    }
    if (kind_ == GuiInputKind::Keyboard) SetKeyboardDriver(devices_, Adapter(GetGuiKeyboardDriverRecord(globals_)));
    else SetMouseDriver(devices_, Adapter(globals_.driver));
}
void GuiInputModule::Initialize() {
    if (!classDriver_) return;
    auto* client = globals_.client;
    if (!client) {
        auto& allocator = *moduleAllocator_;
        client = static_cast<GuiInputClientRecord*>(allocator.allocate(allocator.context, sizeof(GuiInputClientRecord)));
        if (client) client->virtualTable = kind_ == GuiInputKind::Keyboard ? 0x00a0b0dc : 0x00a0b1e8;
        globals_.client = client;
    }
    if (!classDriver_) throw foundation::StreamError("native GUI class driver was cleared during client allocation");
    classDriver_->AttachClient(client);
    auto* driver = globals_.driver;
    if (!classDriver_ || !driver) throw foundation::StreamError("native GUI initialization requires class driver and wrapper");
    // AttachClient may replace both globals; Device may replace the wrapper
    // again. The original stores into the wrapper captured between the calls.
    auto* backend = classDriver_->Device(0);
    driver->backend = backend;
}
void GuiInputModule::Shutdown() {
    if (!globals_.driver) throw foundation::StreamError("native GUI shutdown dereferences a missing wrapper");
    globals_.driver->backend = nullptr;
}
} // namespace lrc::input
