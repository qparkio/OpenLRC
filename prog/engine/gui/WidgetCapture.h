#pragma once

#include "ConsoleRenderer.h"
#include "../core/RecoveredEvents.h"

namespace lrc::gui {

struct WidgetCaptureContainer {
    std::uint32_t virtualTable;
    std::array<std::uint8_t, 0x48> opaque04;
    ConsoleWidgetRecord* root; // +4C
    ConsoleWidgetRecord* captured; // +50, maintained by container dispatch
};

static_assert(offsetof(WidgetCaptureContainer, root) == 0x4c);
static_assert(offsetof(WidgetCaptureContainer, captured) == 0x50);

struct WidgetCaptureContext {
    WidgetCaptureContainer*& selected; // 00933BB8
    foundation::RawStorage& containers; // 00933BA8/BAC/BB0
    foundation::GlobalNameMap*& names;
    std::int32_t& lostClass; // 009A1DF8
    std::int32_t& gainedClass; // 009A1DF4
    void* context;
    void (*dispatch)(void*, WidgetCaptureContainer&, events::EventRecord&,
        void* sender); // container virtual +04
};

void SetCapturedWidget(ConsoleWidgetRecord*, WidgetCaptureContext&); // 005EA6E4
ConsoleWidgetRecord* CapturedWidget(const WidgetCaptureContext&); // 005EA8FC

} // namespace lrc::gui
