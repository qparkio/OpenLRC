#pragma once

#include "core/ConsoleLifecycle.h"
#include "game/ScoreNativeStorage.h"

namespace lrc::game {
class GameFoundationBridge;

using NativeConsoleCommandNameArray = ScoreNativeTable<NativeScoreString>;
static_assert(sizeof(NativeConsoleCommandNameArray) == 16);
static_assert(offsetof(NativeConsoleCommandNameArray, allocator) == 12);

void AppendConsoleCommandName(console::ConsoleStringArray& output,
    foundation::ContainerAllocator& strings, const char* text);
void AppendConsoleCommandName(NativeConsoleCommandNameArray& output,
    GameFoundationBridge& bridge, NativeScoreAllocator* strings, const char* text);
}
