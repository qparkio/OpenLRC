#include "ScriptInputBuffer.h"

namespace lrc::script {

void InitializeScriptInput(ScriptInputBuffer& input, ScriptChunkReader reader,
                           void* context, const char* chunkName) {
    luaZ_init(&input, reader, context, chunkName);
}

int RefillScriptInput(ScriptInputBuffer& input) {
    return luaZ_fill(&input);
}

int PeekScriptInput(ScriptInputBuffer& input) {
    return luaZ_lookahead(&input);
}

std::uint32_t ReadScriptInput(ScriptInputBuffer& input, void* destination,
                              std::uint32_t requested) {
    return luaZ_read(&input, destination, requested);
}

} // namespace lrc::script
