#pragma once
#include "core/UserInputEvents.h"

namespace lrc::game::detail {
// Keep cancellation ordered against the one native serialized input queue.
// These are host byte watermarks, not new native event fields or a second queue.
class CancelledInputBoundary final {
public:
    void Mark(input::MessageBufferRuntime& messages, bool allDevices) {
        Lock lock(messages);
        SelectQueue(messages.buffer);
        mouseUntil_ = messages.consumedBytes +
            static_cast<std::uint32_t>(messages.buffer ? messages.buffer->data.available : 0);
        if (allDevices) allUntil_ = mouseUntil_;
    }
    input::InputEvent* Read(input::InputEventRuntime& runtime, bool& dispatchAllowed) {
        auto& messages = runtime.messages;
        Lock lock(messages);
        SelectQueue(messages.buffer);
        dispatchAllowed = true;
        if (!messages.buffer) return nullptr;
        const bool oldMouse = messages.consumedBytes < mouseUntil_;
        const bool oldAll = messages.consumedBytes < allUntil_;
        // ReadNextInputEvent takes the same recursive native critical section
        // and advances consumedBytes even for non-GUI transition-time drains.
        auto* event = input::ReadNextInputEvent(runtime);
        if (event) {
            dispatchAllowed = !oldAll && !(oldMouse && IsMouse(*event, runtime.types));
        }
        return event;
    }
private:
    void SelectQueue(input::MessageBuffer* queue) noexcept {
        if (queue_ != queue) {
            queue_ = queue;
            mouseUntil_ = allUntil_ = 0;
        }
    }
    class Lock final {
    public:
        explicit Lock(input::MessageBufferRuntime& messages)
            :messages_(messages),cell_(messages.lockCell) {
            if (cell_) foundation::EnterEngineCriticalSection(*cell_, *messages_.locks, messages_.diagnostics);
        }
        ~Lock() {
            if (cell_) foundation::LeaveEngineCriticalSection(*cell_, *messages_.locks, messages_.diagnostics);
        }
    private:
        input::MessageBufferRuntime& messages_;
        void** cell_;
    };
    static bool IsMouse(const input::InputEvent& event, const input::InputEventTypes& types) {
        if (event.virtualTable != 0x009e5500) return false;
        for (auto name = static_cast<unsigned>(input::InputEventName::MouseMove);
             name < static_cast<unsigned>(input::InputEventName::KeyboardUp); ++name)
            if (event.action == types.ids[name]) return true;
        return false;
    }
    input::MessageBuffer* queue_ = nullptr;
    std::uint64_t mouseUntil_ = 0, allUntil_ = 0;
};
} // namespace lrc::game::detail
