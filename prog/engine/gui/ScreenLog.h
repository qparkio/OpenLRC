#pragma once
#include "../recovery/foundation_containers.h"
#include <stdexcept>

namespace lrc::gui {
struct ScreenLogEntry {
    foundation::RawStorage text;
    foundation::ContainerAllocator* textAllocator;
    std::uint32_t color;
    std::uint32_t callbackWord;
    std::uint32_t argumentWord;
    float opacity;
};
static_assert(sizeof(ScreenLogEntry) == 32, "Original screen-log record stride");
struct ScreenLogState {
    foundation::RawStorage& entries;                 // 009333C4..CC
    foundation::ContainerAllocator*& entryAllocator;// 009333D0
    foundation::ContainerAllocator*& strings;       // 009B6A34
    float& originX;                                 // 009333DC
    float& originY;                                 // 009333E0
    std::int32_t& font;                             // 009333E4
    float& elapsed;                                 // 009333E8
};
struct ScreenLogCallbacks {
    void* context;
    foundation::ContainerAllocator& (*defaultStrings)(void*); // 007A7E50
    std::uint32_t (*resizeInPlace)(void*, foundation::ContainerAllocator&, void*, std::uint32_t); // +1C
    // ECX=0 removes the entry; ECX=1 queries persistence. Both pass the entry
    // in EDX. The original tests only AL for the persistence result.
    std::uint32_t (*entryCallback)(void*, std::uint32_t callbackWord, std::uint32_t ecx, ScreenLogEntry* edx);
};
class InvalidScreenLogStorage final : public std::runtime_error {
public:
    explicit InvalidScreenLogStorage(std::int32_t index)
        : std::runtime_error("original screen-log growth reaches invalid storage"), index(index) {}
    std::int32_t index;
};
class ScreenLog {
public:
    ScreenLog(ScreenLogState state, ScreenLogCallbacks callbacks) : state_(state), callbacks_(callbacks) {}
    void Append(const char*, std::uint32_t callbackWord, std::uint32_t argumentWord, std::uint32_t color); // 005C06AC
    void Clear(); // 005C05C4; does not invoke entry callbacks
    void Update(float deltaTime); // 005C0ACC + cold tail 008C215E
    void SetOrigin(const float* position); // 005C0EE4; copies both f32 bit patterns
private:
    ScreenLogEntry& Entry(std::int32_t index);
    void Remove(std::int32_t index);
    void Erase(std::int32_t index);
    ScreenLogState state_;
    ScreenLogCallbacks callbacks_;
};
}
