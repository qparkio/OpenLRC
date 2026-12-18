#pragma once
#include "game/ScoreNativeStorage.h"
#include "GameFoundationBridge.h"
#include "core/GuiFontDrawing.h"
#include "gui/ScreenLogRenderer.h"
#include "include/native_dx9_driver_dispatch.h"
#include "recovery/foundation_lifecycle.h"

namespace lrc::game {
struct NativeGameRenderModule;
struct NativeGameRenderModuleMethods {
    std::uintptr_t unused00[2];
    void (__thiscall* beforeDraw)(NativeGameRenderModule*); //+08
    void (__thiscall* draw)(NativeGameRenderModule*); //+0c
};
struct NativeGameRenderModule {
    const NativeGameRenderModuleMethods* methods;
    std::uint8_t unknown04[8];
    std::uint32_t mask; //+0c
    std::uint8_t flags; //+10, bit2 in696ca4/d20
    std::uint8_t unknown11[3];
};
struct NativeGameRenderModuleLifecycleMethods {
    void (__thiscall* beforeFrame)(NativeGameRenderModule*,std::int32_t); //+00,RET4
    void (__thiscall* beginFrame)(NativeGameRenderModule*,std::int32_t); //+04,RET4
    void (__thiscall* beforeDraw)(NativeGameRenderModule*); //+08
    void (__thiscall* draw)(NativeGameRenderModule*); //+0c
    void (__thiscall* beginTick)(NativeGameRenderModule*); //+10
    void (__thiscall* act)(NativeGameRenderModule*); //+14
    const char* (__thiscall* name)(NativeGameRenderModule*); //+18
};
struct NativeGameRenderModules;
struct NativeGameRenderPipeline;
struct NativeGameRenderPipelineMethods {
    void (__thiscall* draw)(NativeGameRenderPipeline*,NativeGameRenderModules*); //696e24
};
struct NativeGameRenderPipeline {const NativeGameRenderPipelineMethods* methods;};
// Borrowed Engine module collection. This view does not construct or own it.
#pragma pack(push,1)
struct NativeGameRenderModuleRegistration {
    std::int32_t (__fastcall* compare)(NativeGameRenderModule* const*, NativeGameRenderModule* const*); //registry+10,00696a18
    std::uint16_t nextIdentifier; //registry+14,00696a40 wraps at16 bits
};
#pragma pack(pop)
struct NativeGameRenderModules {
    ScoreNativeTable<NativeGameRenderModule*> entries; //009a1488
    union {
        std::uint8_t unknown10[6];
        NativeGameRenderModuleRegistration registration;
    };
    std::uint8_t removalPending; //+16,00696af4 marks holes; removal retains the count
    std::uint8_t unknown17;
    float timeScale; //+18, same009a14a0 as replay.pause
    std::uint32_t unknown1c;
    NativeGameRenderPipeline* pipeline; //+20,696ca4/d20/e24 alternate dispatch
    std::uint32_t unknown24;
    std::uint32_t drawMask; //+28
    std::uint32_t field2c,field30; //696b84 resets both at each pass boundary
};
struct NativeGarageTextureCaptureState {
    dagor_native::dx9::Texture2DRecord*& texture; //0093059c
    std::int32_t& width; //009305a0, sign-extended int16
    std::int32_t& height; //009305a4, sign-extended int16
    std::int32_t& fieldA8; //009305a8
    std::uint8_t& active; //009305ac
    NativeGameRenderModules& renderModules; //009a1488
    std::uint8_t& driverInstrumentation; //009a123c
    std::int32_t& drawEventClass; //009a1de0
};
class GameGarageTextureCaptureServices {
public:
    GameGarageTextureCaptureServices(NativeGarageTextureCaptureState state,
        GameFoundationBridge& foundation, dagor_native::dx9::InitializingDriver*& driver,
        fonts::GuiFontState& font, fonts::GuiFontDrawState& fontDrawing,
        fonts::GuiFontDrawContext& fontContext, const gui::ScreenLogDrawBindings& renderer,
        foundation::EngineTimeState& time, foundation::EngineClock& clock);
    ~GameGarageTextureCaptureServices();
    void Activate();
    void Deactivate() noexcept;
    static GameGarageTextureCaptureServices& Required();
    void RenderModules(bool beforeDraw); //00696ca4/00696d20 dispatch adapter
    NativeGarageTextureCaptureState state;
    GameFoundationBridge& foundation;
    dagor_native::dx9::InitializingDriver*& driver;
    fonts::GuiFontState& font;
    fonts::GuiFontDrawState& fontDrawing;
    fonts::GuiFontDrawContext& fontContext;
    const gui::ScreenLogDrawBindings& renderer;
    foundation::EngineTimeState& time;
    foundation::EngineClock& clock;
};
void BeginGarageTextureCapture(); //0041e550
void EndGarageTextureCapture(); //0041e6b0
void DrawGameMenu(); //00530904
std::int32_t __fastcall CompareGameRenderModules(NativeGameRenderModule* const*, NativeGameRenderModule* const*); //00696a18
//Constructor 00696f4c of the render-module registry at 009a1488: captured Score allocator
//(getter 007a7e44), empty table, comparator 00696a18, identifier/removal flags 0,
//timeScale 1.0, drawMask 1. The original also stores 0xF at +34; no restored consumer
//reads that word and NativeGameRenderModules is fixed at 0x34 bytes.
void InitializeGameRenderModules(NativeGameRenderModules&, NativeScoreAllocator* scoreAllocator);
void RegisterGameRenderModule(NativeGameRenderModules&, NativeGameRenderModule*); //00696a40
void RemoveGameRenderModule(NativeGameRenderModules&, NativeGameRenderModule*); //00696af4
void BeginGameRenderModuleTick(NativeGameRenderModules&); //00696d9c
void ActGameRenderModules(NativeGameRenderModules&); //00696de0,flags&1/virtual+14
void PrepareGameRenderModules(NativeGameRenderModules&,std::int32_t milliseconds); //00696b84
void DrawGameRenderModules(NativeGameRenderModules&); //00696e24
void VisitGameRenderModules(NativeGameRenderModules&, bool before);
void BeforeDrawGameRenderModules(NativeGameRenderModules&); //00696ca4
void DrawGameRenderModulePass(NativeGameRenderModules&); //00696d20
static_assert(offsetof(NativeGameRenderModule, mask) == 0x0c);
static_assert(offsetof(NativeGameRenderModule, flags) == 0x10);
static_assert(offsetof(NativeGameRenderModules, timeScale) == 0x18);
static_assert(offsetof(NativeGameRenderModules, drawMask) == 0x28);
static_assert(offsetof(NativeGameRenderModules, pipeline) == 0x20);
static_assert(offsetof(NativeGameRenderModules, field30) == 0x30);
static_assert(sizeof(NativeGameRenderModules) == 0x34);
static_assert(sizeof(NativeGameRenderModuleLifecycleMethods) == 0x1c);
static_assert(offsetof(NativeGameRenderModules, registration) == 0x10);
static_assert(sizeof(NativeGameRenderModuleRegistration) == 6);
static_assert(offsetof(NativeGameRenderModules, removalPending) == 0x16);
}
