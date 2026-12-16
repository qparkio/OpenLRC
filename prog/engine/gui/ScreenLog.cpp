#include "ScreenLog.h"
#include <algorithm>
#include <cstring>

namespace lrc::gui {
ScreenLogEntry& ScreenLog::Entry(std::int32_t index) {
    return reinterpret_cast<ScreenLogEntry*>(state_.entries.data)[index];
}

void ScreenLog::Remove(std::int32_t index) {
    auto& old = Entry(index);
    if (old.callbackWord) callbacks_.entryCallback(callbacks_.context, old.callbackWord, 0, &old);
    Erase(index);
}

void ScreenLog::Erase(std::int32_t index) {
    // Callbacks may replace the global array. The original reloads it before
    // destruction, then reloads its count before compacting the remaining data.
    auto& entry = Entry(index);
    if (entry.text.data) entry.textAllocator->release(entry.textAllocator->context, entry.text.data);
    auto& entries = state_.entries;
    const auto tail = entries.count - index - 1;
    if (tail > 0) std::memmove(&Entry(index), &Entry(index + 1), std::uint32_t(tail) * 32u);
    --entries.count;
}

void ScreenLog::Append(const char* text, std::uint32_t callback, std::uint32_t argument, std::uint32_t color) {
    auto& entries = state_.entries;
    if (entries.count >= 32) {
        std::int32_t selected = 0;
        // Prefer the first entry without a callback. If all are persistent,
        // evict entry zero and invoke its callback before releasing its String.
        for (std::int32_t i = 0; i < entries.count; ++i) {
            if (!Entry(i).callbackWord) { selected = i; break; }
        }
        Remove(selected);
    }
    auto index = entries.count;
    if (index + 1 <= entries.capacity) ++entries.count;
    else {
        auto& allocator = *state_.entryAllocator;
        const auto bytes = std::uint32_t(std::max(index + 1, entries.capacity + 8)) * 32u;
        void* old = entries.data;
        const auto grown = static_cast<std::uint8_t>(callbacks_.resizeInPlace(callbacks_.context, allocator, old, bytes));
        const auto actual = allocator.getSize(allocator.context, old);
        if (grown) {
            // 005C0761 truncates EAX to BL, and 005C077D stores that byte as
            // the new array pointer. Preserve the state at this native defect.
            index = entries.count;
            entries.capacity = static_cast<std::int32_t>(actual >> 5);
            entries.data = reinterpret_cast<unsigned char*>(std::uintptr_t(grown));
            entries.count = index + 1;
            throw InvalidScreenLogStorage(index);
        }
        index = foundation::InsertRecords(entries, *state_.entryAllocator, entries.count, 1, 32, nullptr, 8);
        // The original continues with index -1 after failed allocation. That
        // path has no defined return; stop at its invalid-memory boundary.
        if (index < 0) throw InvalidScreenLogStorage(index);
    }
    auto& newEntry = Entry(index);
    newEntry.text = {};
    newEntry.textAllocator = state_.strings;
    if (!newEntry.textAllocator) {
        auto& allocator = callbacks_.defaultStrings(callbacks_.context);
        if (&allocator != newEntry.textAllocator) {
            if (!newEntry.text.data) newEntry.textAllocator = &allocator;
            else {
                // GetMemoryManager can initialize other state. Preserve the
                // original migration branch if it populated this String.
                auto* data = static_cast<unsigned char*>(allocator.allocate(allocator.context, newEntry.text.count));
                const auto capacity = allocator.getSize(allocator.context, data);
                if (data) {
                    std::memcpy(data, newEntry.text.data, newEntry.text.count);
                    if (newEntry.text.data)
                        newEntry.textAllocator->release(newEntry.textAllocator->context, newEntry.text.data);
                    newEntry.textAllocator = &allocator;
                    newEntry.text.data = data;
                    newEntry.text.capacity = static_cast<std::int32_t>(capacity);
                }
            }
        }
    }
    // The original rereads the global base after the String constructor, then
    // retains that base across String assignment and the final metadata stores.
    auto& entry = Entry(index);
    foundation::AssignStringStorage(entry.text, *entry.textAllocator, text);
    entry.color = color;
    entry.callbackWord = callback;
    entry.argumentWord = argument;
    entry.opacity = 1.0f;
}

void ScreenLog::Clear() {
    state_.elapsed = 0;
    for (std::int32_t index = 0; index < state_.entries.count; ++index) {
        auto& entry = Entry(index);
        if (entry.text.data) entry.textAllocator->release(entry.textAllocator->context, entry.text.data);
    }
    if (state_.entries.data) {
        auto& allocator = *state_.entryAllocator;
        allocator.release(allocator.context, state_.entries.data);
    }
    state_.entries = {};
    state_.originX = state_.originY = 20.0f;
    state_.font = 0;
}

void ScreenLog::Update(float deltaTime) {
    // The native comparison precedes rounding to the f32 global. Keeping the
    // sum in a wider type preserves the threshold decision at adjacent floats.
    const double accumulated = double(state_.elapsed) + double(deltaTime);
    if (!(accumulated >= double(0.1f))) {
        state_.elapsed = static_cast<float>(accumulated);
        return;
    }
    std::int32_t index = state_.entries.count - 1;
    if (index >= 0) state_.elapsed = static_cast<float>(accumulated);
    for (; index >= 0; --index) {
        // The original retains this entry pointer across the persistence call.
        auto& entry = Entry(index);
        const auto retained = entry.callbackWord
            ? callbacks_.entryCallback(callbacks_.context, entry.callbackWord, 1, &entry) : 0;
        if (static_cast<std::uint8_t>(retained)) {
            entry.opacity = 1.0f;
            continue;
        }
        const double remaining = double(entry.opacity) - double(0.15f) * double(state_.elapsed);
        entry.opacity = static_cast<float>(remaining);
        // The unrounded comparison also removes unordered (NaN) results.
        if (!(remaining >= 0.0)) {
            if (entry.callbackWord) callbacks_.entryCallback(callbacks_.context, entry.callbackWord, 0, &entry);
            Erase(index);
        }
    }
    state_.elapsed = 0.0f;
}

void ScreenLog::SetOrigin(const float* position) {
    state_.originX = position[0];
    state_.originY = position[1];
}
}
