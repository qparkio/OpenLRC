#pragma once
#include "../core/RecoveredFontTextures.h"
#include <array>
#include <cstddef>

namespace lrc::gui {
// The GUI renderer has its own catalog at 00933A00. Its entries differ from
// core/GuiFonts even though both catalogs have an 88-byte stride.
struct GuiTextFont {
    fonts::TexturedFont font;
    foundation::RawStorage textureIndices; // 005D005C pairs these IDs with font.textures
    foundation::ContainerAllocator* textureIndexAllocator;
    std::uint32_t field44;
    foundation::RawStorage name;
    foundation::ContainerAllocator* nameAllocator;
};
static_assert(offsetof(GuiTextFont, name) == 0x48 && sizeof(GuiTextFont) == 88);

struct GuiTextFontState {
    foundation::RawStorage& catalog; // 00933A00..08
    std::int32_t& selectedIndex;     // 00933A90
    GuiTextFont*& selected;          // 00933A94
    std::int32_t& characterSpacing;  // 00933A98
};
struct GuiTextPoint { float x, y; };
struct GuiTextNameComparison {
    void* context;
    std::int32_t (*compare)(void*, const char*, const char*); // CRT 007CE5CD
};

std::int32_t SelectGuiTextFont(GuiTextFontState, std::int32_t index,
    std::int32_t characterSpacing); // 005CFA38, returns previous index
GuiTextPoint& GetGuiTextFontMetrics(GuiTextFontState, GuiTextPoint& output,
    std::int32_t index); // 005CFBDC; any negative index selects current font
double GetGuiTextFontMetric30(GuiTextFontState, std::int32_t index); // 005CFC40
std::int32_t FindGuiTextFont(GuiTextFontState, const GuiTextNameComparison&,
    const char* name); // 005CFC88, first case-insensitive match
void SetGuiTextCursor(GuiTextPoint& cursor, const GuiTextPoint& position); // 005CF650
std::int32_t GetGuiTextCharacterSpacing(GuiTextFontState); // 005CF664
}
