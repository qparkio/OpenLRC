#pragma once
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <cstdio>
#include <cstdarg>

// Traffic diagnostics are opt-in. No per-process files on normal launches.
inline void TrafficLog(const char* format, ...) {
    char path[MAX_PATH] = {};
    const DWORD count = GetEnvironmentVariableA("LRC_TRAFFIC_LOG", path, MAX_PATH);
    if (!count || count >= MAX_PATH) return;
    FILE* file = nullptr;
    if (fopen_s(&file, path, "a") || !file) return;
    std::fprintf(file, "[%lu] ", static_cast<unsigned long>(GetTickCount()));
    va_list args;
    va_start(args, format);
    std::vfprintf(file, format, args);
    va_end(args);
    std::fputc('\n', file);
    std::fclose(file);
}
