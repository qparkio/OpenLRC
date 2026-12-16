#pragma once
#include <cstddef>
#include <cstdint>
extern "C" {
#include "vendor/lua-5.0.2/src/lzio.h"
}

namespace lrc::script {

using ScriptChunkReader = lua_Chunkreader;
// These four original bodies are Lua 5.0.2 ZIO functions. Keep one canonical
// implementation in the pinned Lua sources; these engine names are adapters.
using ScriptInputBuffer = ZIO;
static_assert(sizeof(ScriptInputBuffer) == 20);
static_assert(offsetof(ScriptInputBuffer, reader) == 8);
static_assert(offsetof(ScriptInputBuffer, name) == 16);

void InitializeScriptInput(ScriptInputBuffer&, ScriptChunkReader, void* context,
                           const char* chunkName);
int RefillScriptInput(ScriptInputBuffer&);
int PeekScriptInput(ScriptInputBuffer&);
// Return the number of requested bytes still missing at end of input.
std::uint32_t ReadScriptInput(ScriptInputBuffer&, void* destination,
                              std::uint32_t requested);

} // namespace lrc::script
