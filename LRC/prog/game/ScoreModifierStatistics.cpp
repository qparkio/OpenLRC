#include "include/NumericConversion.h"
#include "scoremods.h"
#include "integration/GameLuaDataBlock.h"

namespace {
std::int32_t truncatedScore(const float* value) {
    return lrc::TruncateToInt(*value);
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
