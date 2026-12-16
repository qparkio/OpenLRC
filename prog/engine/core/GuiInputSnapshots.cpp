#include "GuiInputSnapshots.h"
#include <cstring>
#include <stdexcept>

namespace lrc::input {
GuiKeyboardSnapshot* ReadGuiKeyboardSnapshot(foundation::ByteInput& input, void* driver,
        foundation::ContainerAllocator& allocator) {
    auto* snapshot = static_cast<GuiKeyboardSnapshot*>(allocator.allocate(allocator.context, sizeof(GuiKeyboardSnapshot)));
    if (!snapshot) throw foundation::StreamError("native keyboard snapshot allocation dereferences null");
    snapshot->header.virtualTable = 0x00a0b088;
    snapshot->keys.fill(0);
    snapshot->flags = 0;
    std::uint32_t flags;
    input.Read(&flags, 4);
    snapshot->flags = flags;
    std::uint8_t key = 0;
    input.Read(&key, 1);
    while (key != 255) {
        snapshot->keys[key >> 5] |= std::uint32_t(1) << (key & 31);
        key = 0;
        input.Read(&key, 1);
    }
    snapshot->driver = driver;
    return snapshot;
}
GuiMouseSnapshot* ReadGuiMouseSnapshot(foundation::ByteInput& input, void* driver,
        foundation::ContainerAllocator& allocator) {
    auto* snapshot = static_cast<GuiMouseSnapshot*>(allocator.allocate(allocator.context, sizeof(GuiMouseSnapshot)));
    if (!snapshot) throw foundation::StreamError("native mouse snapshot allocation dereferences null");
    snapshot->header.virtualTable = 0x00a0b170;
    input.Read(&snapshot->state, sizeof(GuiMousePayload));
    snapshot->driver = driver;
    return snapshot;
}
std::uint32_t GuiKeyboardSnapshotButton(const GuiKeyboardSnapshot& snapshot, std::int32_t key) {
    if (key < 0 || key >= 256) throw foundation::StreamError("native keyboard key indexes outside its 256-bit state");
    return (snapshot.keys[static_cast<unsigned>(key) >> 5] & (std::uint32_t(1) << (key & 31))) != 0;
}
std::uint32_t GuiMouseSnapshotButton(const GuiMouseSnapshot& snapshot, std::int32_t button) {
    // Native SHL masks CL, including negative or large button identifiers.
    return (snapshot.state.buttons & (std::uint32_t(1) << (std::uint32_t(button) & 31))) != 0;
}
GuiMouseCoordinates& GuiMouseSnapshotPosition(const GuiMouseSnapshot& snapshot, GuiMouseCoordinates& output) {
    std::uint32_t x, y;
    std::memcpy(&x, &snapshot.state.x, 4);
    std::memcpy(&y, &snapshot.state.y, 4);
    std::memcpy(&output.x, &x, 4);
    std::memcpy(&output.y, &y, 4);
    return output;
}
void DeleteGuiSnapshot(GuiSnapshotHeader& snapshot, std::uint32_t flags, foundation::ContainerAllocator& allocator) {
    snapshot.virtualTable = 0x009d8798;
    if (flags & 1) allocator.release(allocator.context, &snapshot);
}
namespace {
class KeyboardState final : public ButtonState {
public:
    KeyboardState(GuiKeyboardSnapshot& snapshot, foundation::ContainerAllocator& allocator) : snapshot_(snapshot), allocator_(allocator) {}
    std::uint32_t Button(std::int32_t key) override {return GuiKeyboardSnapshotButton(snapshot_, key);}
    std::uint32_t Flags() const noexcept {return snapshot_.flags;}
    void Destroy() override {DeleteGuiSnapshot(snapshot_.header, 1, allocator_); delete this;}
private:
    GuiKeyboardSnapshot& snapshot_;
    foundation::ContainerAllocator& allocator_;
};
class MouseState final : public ButtonState {
public:
    MouseState(GuiMouseSnapshot& snapshot, foundation::ContainerAllocator& allocator) : snapshot_(snapshot), allocator_(allocator) {}
    std::uint32_t Button(std::int32_t button) override {return GuiMouseSnapshotButton(snapshot_, button);}
    std::uint32_t Buttons() const noexcept {return snapshot_.state.buttons;}
    void Position(float& x, float& y) override {
        GuiMouseCoordinates coordinates;
        GuiMouseSnapshotPosition(snapshot_, coordinates);
        std::memcpy(&x, &coordinates.x, 4); std::memcpy(&y, &coordinates.y, 4);
    }
    void Destroy() override {DeleteGuiSnapshot(snapshot_.header, 1, allocator_); delete this;}
private:
    GuiMouseSnapshot& snapshot_;
    foundation::ContainerAllocator& allocator_;
};
}
ButtonState* OwnGuiKeyboardSnapshot(GuiKeyboardSnapshot* snapshot, foundation::ContainerAllocator& allocator) {
    return snapshot ? new KeyboardState(*snapshot, allocator) : nullptr;
}
ButtonState* OwnGuiMouseSnapshot(GuiMouseSnapshot* snapshot, foundation::ContainerAllocator& allocator) {
    return snapshot ? new MouseState(*snapshot, allocator) : nullptr;
}
std::uint32_t GetGuiKeyboardSnapshotFlags(ButtonState& state) {
    auto* keyboard=dynamic_cast<KeyboardState*>(&state);
    if(!keyboard)throw std::invalid_argument("Keyboard aggregate state requires a live owned GUI keyboard snapshot");
    return keyboard->Flags();
}
std::uint32_t GetGuiMouseSnapshotButtons(ButtonState& state) {
    auto* mouse=dynamic_cast<MouseState*>(&state);
    if(!mouse)throw std::invalid_argument("Mouse aggregate state requires a live owned GUI mouse snapshot");
    return mouse->Buttons();
}
} // namespace lrc::input
