#pragma once
#include <cstdio>
#include <cstdarg>
#include <cstdlib>

// Use the same opt-in log for both game and engine diagnostics.
inline void LrcLog(const char* fmt, ...) {
    struct LogPath {
        char value[1024]{};
        LogPath() {
            std::size_t size = 0;
            if (getenv_s(&size, value, sizeof value, "LRC_LOG") != 0) value[0] = 0;
        }
    };
    static const LogPath path;
    if (!path.value[0]) return;
    FILE* file = nullptr;
    if (fopen_s(&file, path.value, "ab") == 0) {
        va_list args;
        va_start(args, fmt);
        std::vfprintf(file, fmt, args);
        va_end(args);
        std::fclose(file);
    }
}
