#include "scoremods.h"
#include "integration/GameLuaDataBlock.h"

namespace {
std::int32_t truncatedScore(const float* value) {
    unsigned short savedControl;
    unsigned short truncateControl;
    std::int32_t result;
    __asm {
        mov ecx, value
        fld dword ptr [ecx]
        fnstcw savedControl
        movzx eax, savedControl
        or eax, 0c00h
        mov truncateControl, ax
        fldcw truncateControl
        fistp result
        fldcw savedControl
    }
    return result;
}
}

void ScoreMods::pushStatistics(lua_State* state) const {
    lrc::foundation::DataBlock block;
    for (std::int32_t index = 0; index < modifiers.count; ++index) {
        const auto* modifier = modifiers.entries[index];
        auto& entry = block.GetOrAddBlock(modifier->methods->name(modifier));
        entry.SetInt("num", modifier->countField);
        entry.SetInt("score", truncatedScore(&modifier->earnedScore));
    }
    // The native owner ignores the conversion Boolean and leaves its table.
    lrc::game::PushDataBlockTable(state, block);
}
