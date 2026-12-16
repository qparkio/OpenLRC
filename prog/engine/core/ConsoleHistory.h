#pragma once
#include "ConsoleLifecycle.h"

namespace lrc::console {
// The original array (00979984) and cursor (0092CFE8) are separate globals.
// References preserve their identity without pretending they form one record.
struct ConsoleHistoryContext {
    ConsoleStringArray& commands;
    std::int32_t& cursor;
    foundation::ContainerAllocator*& currentStrings; // 009B6A34
    void* allocatorContext;
    foundation::ContainerAllocator& (*defaultStrings)(void*); // 007A7E50
};
// These construct the destination String; they do not release its prior bytes.
ConsoleStoredString* NextConsoleHistory(ConsoleHistoryContext&,ConsoleStoredString&); // 0067D074
ConsoleStoredString* PreviousConsoleHistory(ConsoleHistoryContext&,ConsoleStoredString&); // 0067D1D0
void RememberConsoleCommand(ConsoleHistoryContext&,const char*); // 0067D334
}
