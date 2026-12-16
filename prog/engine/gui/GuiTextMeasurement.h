#pragma once
#include "GuiTextDrawing.h"

namespace lrc::gui {
// Explicit counterparts of the GUI globals; reference is not the draw cursor.
struct GuiTextMeasurementState {
    GuiTextFontState fonts;
    const GuiTextPoint& reference; // 00933AF0
    std::uint8_t& outputFlags; // 00933540, bit 0
    GuiTextRectangle& output; // 00933544, borrowed and overwritten each call
    std::uint8_t& scratchFlags; // 00933AC0, bit 0
    GuiTextRectangle& scratch; // 00933AC4, last untranslated glyph rectangle
};
GuiTextRectangle& MeasureGuiText(GuiTextMeasurementState, const char* text,
    std::int32_t length); // 005CF734; negative length means NUL terminated bytes

// Context lifetime replaces native process-static/atexit lifetime. Capture the
// current string allocator on the first invalid lookup, including failed allocation.
class GuiTextFontNameCache {
public:
    GuiTextFontNameCache() noexcept = default;
    ~GuiTextFontNameCache();
    GuiTextFontNameCache(const GuiTextFontNameCache&) = delete;
    GuiTextFontNameCache& operator=(const GuiTextFontNameCache&) = delete;
    const foundation::RawStorage& Empty(foundation::ContainerAllocator& current);
    bool initialized() const noexcept { return initialized_; }
    foundation::ContainerAllocator* capturedAllocator() const noexcept { return allocator_; }
private:
    bool initialized_ = false;
    foundation::RawStorage storage_;
    foundation::ContainerAllocator* allocator_ = nullptr;
};
// Valid indices borrow catalog.name; ALL invalid indices borrow the lazy cache.
const foundation::RawStorage& GetGuiTextFontName(GuiTextFontState,
    GuiTextFontNameCache&, foundation::ContainerAllocator& currentStringAllocator,
    std::int32_t index); // 005CFA8C; does not change selection
const char* GuiTextFontNameCStr(const foundation::RawStorage&) noexcept;
}
