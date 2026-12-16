#include "GameGuiHotkeys.h"
#include <cstring>
#include <stdexcept>

namespace {
lrc::game::GameGuiHotkeyServices* activeHotkeys = nullptr;
const char guiHotkeyEmpty[] = ""; //009bc520
}
namespace lrc::game {
GameGuiHotkeyServices::GameGuiHotkeyServices(NativeScoreString& value) noexcept : filename(value) {}
GameGuiHotkeyServices::~GameGuiHotkeyServices() { Deactivate(); }
void GameGuiHotkeyServices::Activate() {
    if (activeHotkeys && activeHotkeys != this)
        throw std::logic_error("Game GUI hotkey filename owner already active");
    activeHotkeys = this;
}
void GameGuiHotkeyServices::Deactivate() noexcept { if (activeHotkeys == this) activeHotkeys = nullptr; }
GameGuiHotkeyServices& GameGuiHotkeyServices::Required() {
    if (!activeHotkeys) throw std::logic_error("Game GUI hotkey filename owner is not active");
    return *activeHotkeys;
}
void __fastcall SetGameGuiHotkeyFile(const char* value) { //005c8e10
    auto& text = GameGuiHotkeyServices::Required().filename;
    if (value) {
        const auto count = static_cast<std::int32_t>(std::strlen(value) + 1);
        char* destination;
        if (count <= text.capacity) {
            text.count = count;
            destination = text.characters;
        } else {
            auto* allocator = text.allocator; //captured00933438, not a lazy getter
            destination = static_cast<char*>(allocator->methods->reallocate(allocator,text.characters,count));
            const auto bytes = allocator->methods->blockSize(allocator,destination); //also on null
            if (!destination) return;
            text.count = count;
            text.capacity = static_cast<std::int32_t>(bytes);
            text.characters = destination;
        }
        std::memcpy(destination,value,count); //007bde60, original overlapping memcpy contract
    } else {
        char* destination;
        if (text.capacity > 0) {
            text.count = 1;
            destination = text.characters;
        } else {
            auto* allocator = text.allocator;
            destination = static_cast<char*>(allocator->methods->reallocate(allocator,text.characters,1));
            const auto bytes = allocator->methods->blockSize(allocator,destination);
            if (!destination) return;
            text.count = 1;
            text.capacity = static_cast<std::int32_t>(bytes);
            text.characters = destination;
        }
        *destination = '\0';
    }
}
const char* GameGuiHotkeyFile() { //005c8eec
    //No host fallback service can substitute an empty filename for a missing
    //owner; this accessor is called after that owner has been activated.
    auto& text = GameGuiHotkeyServices::Required().filename;
    return text.characters && text.count > 0 ? text.characters : guiHotkeyEmpty;
}
}
