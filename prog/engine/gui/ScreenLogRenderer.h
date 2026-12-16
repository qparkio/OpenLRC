#pragma once
#include "ScreenLog.h"

namespace lrc::gui {
struct ScreenLogPoint { float x, y; };
struct ScreenLogDrawBindings {
    void* context;
    std::uint32_t (*isDrawing)(void*); // 005CDDBC; low byte
    void (*beginDrawing)(void*, std::int32_t, std::int32_t); // 005CDB28
    void (*endDrawing)(void*); // 005CDDC4
    void (*selectFont)(void*, std::int32_t font, std::int32_t flags); // 005CFA38
    ScreenLogPoint (*fontMetrics)(void*, std::int32_t font); // 005CFBDC
    void (*setCursor)(void*, ScreenLogPoint); // 005CF650
    void (*setColor)(void*, std::uint32_t); // 005CEFC0
    void (*drawText)(void*, const char*, std::int32_t length); // 005CFD38
    std::int32_t (*findFont)(void*, const char*); // 005CFC88
};

void RenderScreenLog(ScreenLogState, const ScreenLogDrawBindings&); // 005C0C9C
void SelectScreenLogFont(ScreenLogState, const ScreenLogDrawBindings&, const char*); // 005C0EF8
}
