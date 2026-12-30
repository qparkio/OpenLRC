#pragma once
#include "GameEditorEnvironmentRuntime.h"

namespace lrc::game::editor_frame {
constexpr std::uint32_t acceleratorBase = 0xb65b0000u;

struct RenderModule {
    NativeGameRenderModule prefix;
    NativeScoreVector marker;
    float markerHeight;
    std::uint8_t markerFrames, padding25[3];
};
static_assert(sizeof(RenderModule) == 0x28 && offsetof(RenderModule, markerFrames) == 0x24);

void Begin(GameEditorEnvironmentRuntime&, NativeGameEditorEnvironment&, foundation::ContainerAllocator&);
void ConfigureFog(GameEditorEnvironmentRuntime&);
void __fastcall BeforeRender(NativeGameEditorRenderCallback*, void*);
void __fastcall AfterRender(NativeGameEditorRenderCallback*, void*);
void __fastcall BeforeFrame(NativeGameRenderModule*, void*, std::int32_t);
void __fastcall BeforeDraw(NativeGameRenderModule*, void*);
void __fastcall Draw(NativeGameRenderModule*, void*);
} // namespace lrc::game::editor_frame
