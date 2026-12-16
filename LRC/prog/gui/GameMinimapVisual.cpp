#include "GameMinimapVisual.h"
#include "integration/GameFoundationBridge.h"
#include "integration/GameHudState.h"
#include "game/GameCarPlayerPaths.h"
#include "game/GameTrackStorage.h"
#include "game/PlayerTab.h"
#include "game/LadaGameMode.h"
#include "memory/MathCpuDispatch.h"
#include "memory/MathFloatSineCosine.h"
#include "include/native_dx9_texture_dispatch.h"
#include <cstring>
#include <new>
#include <stdexcept>
extern "C" {
#include "ScriptSys/vendor/lua-5.0.2/include/lauxlib.h"
}
namespace lrc::game {
namespace {
GameMinimapServices* activeMinimap = nullptr;
thread_local GameMinimapVisual* drawingMinimap = nullptr;
float* minimapWidth;
float* minimapHeight;
float* minimapOriginX;
float* minimapOriginZ;
NativeScoreString* minimapName;
float* minimapMinimumScale;
float* minimapMaximumScale;
NativeMinimapRecord** minimapCurrent;
std::uint8_t* minimapQuickRace;
NativeScoreAllocator** minimapDefaultAllocator = &lrc_score_host::defaultAllocator;
void prepareMinimap() {
    auto& state = GameMinimapServices::Required().state;
    minimapWidth = &state.mapWidth;
    minimapHeight = &state.mapHeight;
    minimapOriginX = &state.mapOriginX;
    minimapOriginZ = &state.mapOriginZ;
    minimapName = &state.mapName;
    minimapMinimumScale = &state.defaultMinimumScale;
    minimapMaximumScale = &state.defaultMaximumScale;
    minimapCurrent = &state.current;
    minimapQuickRace = &GameModeServices::Required().state.quickRace;
}
struct alignas(std::max_align_t) HostMinimapOwner { void* reservation; };
struct MinimapDrawFrame {
    GameMinimapVisual* previous;
    explicit MinimapDrawFrame(GameMinimapVisual& visual) noexcept : previous(drawingMinimap) {
        visual.NativeView().layout = visual.layout();
        drawingMinimap = &visual;
    }
    ~MinimapDrawFrame() noexcept { drawingMinimap = previous; }
};
struct MinimapFrameLifetime;
thread_local MinimapFrameLifetime* currentMinimapFrame = nullptr;
struct MinimapFrameLifetime {
    alignas(4) std::uint8_t snapshot[0x138];
    bool captured = false;
    MinimapFrameLifetime* previous;
    MinimapFrameLifetime() noexcept : previous(currentMinimapFrame) { currentMinimapFrame = this; }
    ~MinimapFrameLifetime() noexcept(false) {
        currentMinimapFrame = previous;
        if (!captured) return;
        std::int32_t phase;
        std::memcpy(&phase, snapshot + 0x134, 4);
        if (phase < 0) return;
        ScoreNativeTable<NativeMinimapTrafficRecord> table;
        std::memcpy(&table, snapshot + 0x80, 0x10);
        if (table.entries) table.allocator->methods->release(table.allocator, table.entries);
    }
};
struct TrafficMutationLifetime {
    ScoreNativeTable<NativeMinimapTrafficRecord>* table;
    ~TrafficMutationLifetime() noexcept {
        if (currentMinimapFrame) std::memcpy(currentMinimapFrame->snapshot + 0x80, table, 0x10);
    }
};
void __fastcall minimapTrafficTransforms(ScoreNativeTable<NativeMinimapTrafficRecord>* table) {
    TrafficMutationLifetime mutation{table};
    GameMinimapServices::Required().traffic.WriteVehicleTransforms(*table); //00405d48 boundary
}
std::int32_t minimapActiveCount() { return lrc_score_players::getActivePlayerCount(); }
NativeScorePlayer* __fastcall minimapActivePlayer(std::int32_t index) {
    return lrc_score_players::getActivePlayer(index);
}
NativeScoreVehicle* __fastcall minimapPlayerVehicle(NativeScorePlayer* player) { //004f5584
    return player->liveCar ? player->liveCar->vehicle : nullptr;
}
double __fastcall minimapLuaNumber(lua_State* state, std::int32_t index) { return lua_tonumber(state, index); }
const char* __fastcall minimapLuaString(lua_State* state, std::int32_t index) { return lua_tostring(state, index); }
std::int32_t __fastcall minimapLuaTop(lua_State* state) { return lua_gettop(state); }
void __fastcall minimapResolvePicture(const char* name, NativeMinimapPicture* output) { //006fd450
    const auto picture = GameMinimapServices::Required().pictures.acquire(name);
    output->pictureId = picture.id;
    output->textureId = picture.texture;
    std::memcpy(output->uv, picture.uv.data(), 0x20); //old picture reference is not released
}
std::uint8_t __fastcall minimapPictureDimensions(std::int32_t id,
    gui::GuiPicturePoint* texturePixels, gui::GuiPicturePoint* uvExtent) { //006fa954,RET4
    return GameMinimapServices::Required().pictures.dimensions(id, *texturePixels, *uvExtent);
}
void __fastcall minimapSelectTexture(std::int32_t id) {
    auto& services = GameMinimapServices::Required();
    gui::SelectGuiRendererTexture(services.Primitives().state.draw, services.textures, id);
}
void __fastcall minimapSetColor(const std::uint32_t* color) {
    gui::SetGuiDrawColor(GameMinimapServices::Required().Primitives().state.draw, *color);
}
void __fastcall minimapSubmit(gui::GuiTextVertex* vertices, std::int32_t count,
    std::int32_t* indices, std::int32_t triangles) { //005cde78,RET8
    auto& services = GameMinimapServices::Required().Primitives();
    gui::TransformAndSubmitGuiVertices(services.state, services.drawing, vertices, count, indices, triangles);
}
void __fastcall minimapDrawChildren(NativeMinimapRecord*, void*, void* context) {
    drawingMinimap->gui::GuiVisual::draw(context); //005d9594
}
dagor_native::dx9::TextureResourceRecord* __fastcall minimapAcquireTexture(const char* file,
    std::int32_t line, std::int32_t id, std::int32_t flags) {
    auto& bindings = GameMinimapServices::Required().textures;
    return bindings.acquire(bindings.context, id, file, line, flags);
}
void __fastcall minimapReleaseTexture(const char* file, std::int32_t line,
    std::int32_t id, std::int32_t flags) {
    auto& bindings = GameMinimapServices::Required().textures;
    bindings.release(bindings.context, id, file, line, flags);
}
std::uint32_t __fastcall minimapSetTextureAddress(dagor_native::dx9::TextureResourceRecord* texture,
    void*, std::uint32_t value) {
    //The observed+18 is address mode; filtering belongs to+28. This dispatch
    //uses the genuine Engine resource methods, never an application facade.
    auto* methods = static_cast<const dagor_native::dx9::TextureCommonMethods*>(texture->methods);
    return methods->SetAddress(texture, value);
}
float minimapTrig(float value, bool sine) {
    auto& classification = GameMinimapServices::Required().mathCpu;
    auto backend = math::SelectMathBackend(classification);
    if (backend == math::MathBackend::Initialize) {
        math::InitializeMathCpu(classification);
        backend = math::SelectMathBackend(classification);
    }
    std::uint32_t input, output;
    std::memcpy(&input, &value, 4);
    if (sine) output = backend == math::MathBackend::Simd ? math::SinFloatSimd(input) : math::SinFloatBaseline(input);
    else output = backend == math::MathBackend::Simd ? math::CosFloatSimd(input) : math::CosFloatBaseline(input);
    std::memcpy(&value, &output, 4);
    return value;
}
float __cdecl minimapCosine(float value) { return minimapTrig(value, false); }
float __cdecl minimapSine(float value) { return minimapTrig(value, true); }
void __fastcall minimapPlayers(NativeMinimapRecord*, void*, NativeMinimapMetrics*);
// BEGIN GAME MINIMAP SOURCE KERNELS
const std::uint32_t minimapLiteral_008fc6c8 = 0x00000000u;
const std::uint32_t minimapLiteral_008fc6cc = 0xbfc90fdbu;
const std::uint32_t minimapLiteral_008fc6d0 = 0x3f000000u;
const std::uint32_t minimapLiteral_008fc6d4 = 0x3e4f8c3du;
const std::uint32_t minimapLiteral_008fc6d8 = 0x00000000u;
const std::uint32_t minimapLiteral_008fc6dc = 0x3f800000u;
const std::uint32_t minimapLiteral_008fc6e0 = 0xc0490fdbu;
const std::uint32_t minimapLiteral_008fc6e4 = 0x3f000000u;
const std::uint32_t minimapLiteral_008fc6e8 = 0xbf800000u;
const std::uint32_t minimapLiteral_008fc6ec = 0x00000000u;
const std::uint32_t minimapLiteral_008fc6f0 = 0x40000000u;
const std::uint32_t minimapLiteral_008fc6f4 = 0x42c80000u;
const std::uint32_t minimapLiteral_008fc6f8 = 0x3f000000u;
const std::uint32_t minimapLiteral_008fc6fc = 0x40000000u;
const std::uint32_t minimapLiteral_008fc700 = 0x00000000u;
const std::uint32_t minimapLiteral_008fc704 = 0x3f000000u;
const std::uint32_t minimapLiteral_008fc708 = 0x40000000u;
const std::uint32_t minimapLiteral_008fc70c = 0x3f800000u;
const std::uint32_t minimapLiteral_008fc710 = 0x00000000u;
const std::uint32_t minimapLiteral_008fc714 = 0x447a0000u;
const std::uint32_t minimapLiteral_008fc718 = 0x42c80000u;
const std::uint32_t minimapLiteral_008fc71c = 0x44610000u;
const std::uint32_t minimapLiteral_008fc720 = 0x3f800000u;
const std::uint32_t minimapLiteral_008fc724 = 0x00000000u;
const std::uint32_t minimapLiteral_008fc728 = 0x40000000u;
const std::uint32_t minimapLiteral_008fc72c = 0x3f000000u;
const std::uint32_t minimapLiteral_008fc730 = 0x00000000u;
const std::uint32_t minimapLiteral_008fc734 = 0xbf800000u;
const std::uint32_t minimapLiteral_008fc738 = 0x3f800000u;
const std::uint32_t minimapLiteral_008fc73c = 0x3f000000u;
const std::uint32_t minimapLiteral_008fc740 = 0x00000000u;
const std::uint32_t minimapLiteral_008fc744 = 0xbf800000u;
const std::uint32_t minimapLiteral_008fc748 = 0x3f800000u;
const std::uint32_t minimapLiteral_008fc74c = 0x3f000000u;
const std::uint32_t minimapLiteral_008fc760 = 0x00000000u;
const std::uint32_t minimapLiteral_00904d70 = 0x00000000u;
const char minimapText_009bc520[] = "";
const char minimapText_009d7bbc[] = "../..\\LRC/prog/gui\\Minimap.cpp";
void __fastcall minimapDrawKernel(NativeMinimapRecord*,void*,void*);
void __fastcall minimapMetricsKernel(NativeMinimapRecord*,void*,NativeMinimapMetrics*);
void __fastcall minimapRoadsKernel(NativeMinimapRecord*,void*,NativeMinimapMetrics*);
void __fastcall minimapRoadSegmentKernel(NativeMinimapRecord*,void*,NativeMinimapMetrics*,const NativeScoreVector*,const NativeScoreVector*,std::uint32_t,std::int32_t);
void __fastcall minimapCheckpointsKernel(NativeMinimapRecord*,void*,NativeMinimapMetrics*);
void __fastcall minimapPlayersKernel(NativeMinimapRecord*,MinimapFrameLifetime*,NativeMinimapMetrics*);
void __fastcall minimapProjectKernel(NativeMinimapRecord*,void*,gui::GuiTextPoint*,NativeMinimapMetrics*,const NativeScoreVector*);
float __fastcall minimapPositionScaleKernel(NativeScoreVector*);
void __fastcall minimapConfigureKernel(NativeMinimapRecord*);
gui::GuiPicturePoint* __fastcall minimapPictureSizeKernel(NativeMinimapPicture*);
std::int32_t __fastcall minimapScaleKernel(NativeMinimapRecord*,void*,lua_State*);
std::int32_t __fastcall minimapTexturesKernel(NativeMinimapRecord*,void*,lua_State*);
std::int32_t __fastcall minimapFactorKernel(NativeMinimapRecord*,void*,lua_State*);
std::int32_t __fastcall minimapPreviewKernel(NativeMinimapRecord*,void*,lua_State*);
__declspec(naked) void __fastcall minimapDrawKernel(NativeMinimapRecord*,void*,void*) { //0053a8a0
    __asm {
    minimapDrawKernel_0053a8a0:
        PUSH edi
    minimapDrawKernel_0053a8a1:
        PUSH esi
    minimapDrawKernel_0053a8a2:
        PUSH ebx
    minimapDrawKernel_0053a8a3:
        SUB esp, 0x44
    minimapDrawKernel_0053a8a6:
        MOV ebx, ecx
    minimapDrawKernel_0053a8a8:
        CALL SelectedGameHudVehicle
    minimapDrawKernel_0053a8ad:
        MOV esi, eax
    minimapDrawKernel_0053a8af:
        LEA edx, [esp + 4]
    minimapDrawKernel_0053a8b3:
        MOV ecx, ebx
    minimapDrawKernel_0053a8b5:
        PUSH edx
    minimapDrawKernel_0053a8b6:
        CALL minimapMetricsKernel
    minimapDrawKernel_0053a8bb:
        MOVZX edx, byte ptr [ebx + 0x21d]
    minimapDrawKernel_0053a8c2:
        TEST edx, edx
    minimapDrawKernel_0053a8c4:
        JNE minimapDrawKernel_0053aaad
    minimapDrawKernel_0053a8ca:
        TEST esi, esi
    minimapDrawKernel_0053a8cc:
        JE minimapDrawKernel_0053aac5
    minimapDrawKernel_0053a8d2:
        FLD dword ptr [minimapLiteral_008fc6c8]
    minimapDrawKernel_0053a8d8:
        PUSH eax
        MOV eax, dword ptr [minimapWidth]
        FCOM dword ptr [eax]
        POP eax
    minimapDrawKernel_0053a8de:
        FNSTSW ax
    minimapDrawKernel_0053a8e0:
        SAHF
    minimapDrawKernel_0053a8e1:
        JE minimapDrawKernel_0053aae4
    minimapDrawKernel_0053a8e7:
        FSTP st(0)
    minimapDrawKernel_0053a8e9:
        MOV eax, 1
    minimapDrawKernel_0053a8ee:
        TEST eax, eax
    minimapDrawKernel_0053a8f0:
        JE minimapDrawKernel_0053aac5
    minimapDrawKernel_0053a8f6:
        FLD dword ptr [minimapLiteral_008fc6cc]
    minimapDrawKernel_0053a8fc:
        MOV eax, dword ptr [ebx + 0xe4]
    minimapDrawKernel_0053a902:
        CMP eax, 0x20
    minimapDrawKernel_0053a905:
        FSTP dword ptr [esp + 0x40]
    minimapDrawKernel_0053a909:
        JL minimapDrawKernel_0053a91d
    minimapDrawKernel_0053a90b:
        MOV dword ptr [ebx + 0xe8], 0x20
    minimapDrawKernel_0053a915:
        MOV esi, dword ptr [ebx + 0xec]
    minimapDrawKernel_0053a91b:
        JMP minimapDrawKernel_0053a969
    minimapDrawKernel_0053a91d:
        MOV edi, dword ptr [ebx + 0xf0]
    minimapDrawKernel_0053a923:
        MOV eax, dword ptr [edi]
    minimapDrawKernel_0053a925:
        MOV ecx, edi
    minimapDrawKernel_0053a927:
        PUSH 0x280
    minimapDrawKernel_0053a92c:
        PUSH dword ptr [ebx + 0xec]
    minimapDrawKernel_0053a932:
        CALL dword ptr [eax + 0x20]
    minimapDrawKernel_0053a935:
        MOV esi, eax
    minimapDrawKernel_0053a937:
        MOV edx, dword ptr [edi]
    minimapDrawKernel_0053a939:
        MOV ecx, edi
    minimapDrawKernel_0053a93b:
        PUSH esi
    minimapDrawKernel_0053a93c:
        CALL dword ptr [edx + 8]
    minimapDrawKernel_0053a93f:
        MOV edx, eax
    minimapDrawKernel_0053a941:
        TEST esi, esi
    minimapDrawKernel_0053a943:
        JE minimapDrawKernel_0053aad9
    minimapDrawKernel_0053a949:
        MOV dword ptr [ebx + 0xe8], 0x20
    minimapDrawKernel_0053a953:
        MOV eax, 0xcccccccd
    minimapDrawKernel_0053a958:
        MUL edx
    minimapDrawKernel_0053a95a:
        SHR edx, 4
    minimapDrawKernel_0053a95d:
        MOV dword ptr [ebx + 0xe4], edx
    minimapDrawKernel_0053a963:
        MOV dword ptr [ebx + 0xec], esi
    minimapDrawKernel_0053a969:
        MOV dword ptr [esi + 8], 0xffffffff
    minimapDrawKernel_0053a970:
        MOV eax, dword ptr [esp + 0x20]
    minimapDrawKernel_0053a974:
        MOV edx, dword ptr [ebx + 0xec]
    minimapDrawKernel_0053a97a:
        MOV dword ptr [edx], eax
    minimapDrawKernel_0053a97c:
        MOV esi, dword ptr [esp + 0x24]
    minimapDrawKernel_0053a980:
        MOV edi, dword ptr [ebx + 0xec]
    minimapDrawKernel_0053a986:
        MOV dword ptr [edi + 4], esi
    minimapDrawKernel_0053a989:
        MOV eax, dword ptr [esp + 0x30]
    minimapDrawKernel_0053a98d:
        MOV edx, dword ptr [ebx + 0xec]
    minimapDrawKernel_0053a993:
        MOV dword ptr [edx + 0xc], eax
    minimapDrawKernel_0053a996:
        MOV eax, dword ptr [esp + 0x34]
    minimapDrawKernel_0053a99a:
        MOV edx, dword ptr [ebx + 0xec]
    minimapDrawKernel_0053a9a0:
        MOV dword ptr [edx + 0x10], eax
    minimapDrawKernel_0053a9a3:
        MOV esi, 0x14
    minimapDrawKernel_0053a9a8:
        FLD dword ptr [minimapLiteral_008fc6d0]
    minimapDrawKernel_0053a9ae:
        FLD dword ptr [minimapLiteral_008fc6d4]
    minimapDrawKernel_0053a9b4:
        FSTP st(0)
    minimapDrawKernel_0053a9b6:
        FSTP st(0)
    minimapDrawKernel_0053a9b8:
        MOV edi, dword ptr [ebx + 0xec]
    minimapDrawKernel_0053a9be:
        MOV eax, 0xffff
    minimapDrawKernel_0053a9c3:
        OR eax, 0xffff0000
    minimapDrawKernel_0053a9c8:
        MOV dword ptr [esi + edi + 8], eax
    minimapDrawKernel_0053a9cc:
        FLD dword ptr [esp + 0x40]
    minimapDrawKernel_0053a9d0:
        FLD st(0)
    minimapDrawKernel_0053a9d2:
        FSINCOS
    minimapDrawKernel_0053a9d4:
        FMUL dword ptr [esp + 0x28]
    minimapDrawKernel_0053a9d8:
        FADD dword ptr [esp + 0x20]
    minimapDrawKernel_0053a9dc:
        FSTP dword ptr [esi + edi]
    minimapDrawKernel_0053a9df:
        FMUL dword ptr [esp + 0x2c]
    minimapDrawKernel_0053a9e3:
        FADD dword ptr [esp + 0x24]
    minimapDrawKernel_0053a9e7:
        FSTP dword ptr [esi + edi + 4]
    minimapDrawKernel_0053a9eb:
        FLD dword ptr [esp + 0x14]
    minimapDrawKernel_0053a9ef:
        FADDP st(1), st(0)
    minimapDrawKernel_0053a9f1:
        FSTP dword ptr [esp]
    minimapDrawKernel_0053a9f4:
        CALL minimapCosine
    minimapDrawKernel_0053a9f9:
        FCHS
    minimapDrawKernel_0053a9fb:
        FMUL dword ptr [minimapLiteral_008fc6d0]
    minimapDrawKernel_0053aa01:
        FMUL dword ptr [esp + 0x38]
    minimapDrawKernel_0053aa05:
        FADD dword ptr [esp + 0x30]
    minimapDrawKernel_0053aa09:
        FSTP dword ptr [esi + edi + 0xc]
    minimapDrawKernel_0053aa0d:
        FLD dword ptr [esp + 0x40]
    minimapDrawKernel_0053aa11:
        FADD dword ptr [esp + 0x14]
    minimapDrawKernel_0053aa15:
        FSTP dword ptr [esp]
    minimapDrawKernel_0053aa18:
        CALL minimapSine
    minimapDrawKernel_0053aa1d:
        FCHS
    minimapDrawKernel_0053aa1f:
        FMUL dword ptr [minimapLiteral_008fc6d0]
    minimapDrawKernel_0053aa25:
        FMUL dword ptr [esp + 0x3c]
    minimapDrawKernel_0053aa29:
        FADD dword ptr [esp + 0x34]
    minimapDrawKernel_0053aa2d:
        FSTP dword ptr [esi + edi + 0x10]
    minimapDrawKernel_0053aa31:
        FLD dword ptr [esp + 0x40]
    minimapDrawKernel_0053aa35:
        ADD esi, 0x14
    minimapDrawKernel_0053aa38:
        CMP esi, 0x280
    minimapDrawKernel_0053aa3e:
        FADD dword ptr [minimapLiteral_008fc6d4]
    minimapDrawKernel_0053aa44:
        FSTP dword ptr [esp + 0x40]
    minimapDrawKernel_0053aa48:
        JL minimapDrawKernel_0053a9b8
    minimapDrawKernel_0053aa4e:
        MOV ecx, dword ptr [ebx + 0x118]
    minimapDrawKernel_0053aa54:
        CALL minimapSelectTexture
    minimapDrawKernel_0053aa59:
        LEA ecx, [ebx + 0x13c]
    minimapDrawKernel_0053aa5f:
        CALL minimapSetColor
    minimapDrawKernel_0053aa64:
        PUSH 0x1f
    minimapDrawKernel_0053aa66:
        MOV ecx, dword ptr [ebx + 0xec]
    minimapDrawKernel_0053aa6c:
        MOV edx, 0x20
    minimapDrawKernel_0053aa71:
        PUSH dword ptr [ebx + 0xfc]
    minimapDrawKernel_0053aa77:
        CALL minimapSubmit
    minimapDrawKernel_0053aa7c:
        PUSH ecx
        MOV ecx, dword ptr [minimapQuickRace]
        MOVZX eax, byte ptr [ecx]
        POP ecx
    minimapDrawKernel_0053aa83:
        TEST eax, eax
    minimapDrawKernel_0053aa85:
        JNE minimapDrawKernel_0053aa9f
    minimapDrawKernel_0053aa87:
        LEA eax, [esp + 4]
    minimapDrawKernel_0053aa8b:
        MOV ecx, ebx
    minimapDrawKernel_0053aa8d:
        PUSH eax
    minimapDrawKernel_0053aa8e:
        CALL minimapRoadsKernel
    minimapDrawKernel_0053aa93:
        LEA eax, [esp + 4]
    minimapDrawKernel_0053aa97:
        MOV ecx, ebx
    minimapDrawKernel_0053aa99:
        PUSH eax
    minimapDrawKernel_0053aa9a:
        CALL minimapCheckpointsKernel
    minimapDrawKernel_0053aa9f:
        LEA eax, [esp + 4]
    minimapDrawKernel_0053aaa3:
        MOV ecx, ebx
    minimapDrawKernel_0053aaa5:
        PUSH eax
    minimapDrawKernel_0053aaa6:
        CALL minimapPlayers
    minimapDrawKernel_0053aaab:
        JMP minimapDrawKernel_0053aac5
    minimapDrawKernel_0053aaad:
        LEA eax, [esp + 4]
    minimapDrawKernel_0053aab1:
        MOV ecx, ebx
    minimapDrawKernel_0053aab3:
        PUSH eax
    minimapDrawKernel_0053aab4:
        CALL minimapRoadsKernel
    minimapDrawKernel_0053aab9:
        LEA eax, [esp + 4]
    minimapDrawKernel_0053aabd:
        MOV ecx, ebx
    minimapDrawKernel_0053aabf:
        PUSH eax
    minimapDrawKernel_0053aac0:
        CALL minimapCheckpointsKernel
    minimapDrawKernel_0053aac5:
        PUSH dword ptr [esp + 0x54]
    minimapDrawKernel_0053aac9:
        MOV ecx, ebx
    minimapDrawKernel_0053aacb:
        CALL minimapDrawChildren
    minimapDrawKernel_0053aad0:
        ADD esp, 0x44
    minimapDrawKernel_0053aad3:
        POP ebx
    minimapDrawKernel_0053aad4:
        POP esi
    minimapDrawKernel_0053aad5:
        POP edi
    minimapDrawKernel_0053aad6:
        RET 4
    minimapDrawKernel_0053aad9:
        MOV esi, dword ptr [ebx + 0xec]
    minimapDrawKernel_0053aadf:
        JMP minimapDrawKernel_0053a969
    minimapDrawKernel_0053aae4:
        PUSH eax
        MOV eax, dword ptr [minimapHeight]
        FCOM dword ptr [eax]
        POP eax
    minimapDrawKernel_0053aaea:
        FNSTSW ax
    minimapDrawKernel_0053aaec:
        SAHF
    minimapDrawKernel_0053aaed:
        JNE minimapDrawKernel_0053a8e7
    minimapDrawKernel_0053aaf3:
        FSTP st(0)
    minimapDrawKernel_0053aaf5:
        XOR eax, eax
    minimapDrawKernel_0053aaf7:
        JMP minimapDrawKernel_0053a8ee
    }
}
__declspec(naked) void __fastcall minimapMetricsKernel(NativeMinimapRecord*,void*,NativeMinimapMetrics*) { //0053aafc
    __asm {
    minimapMetricsKernel_0053aafc:
        PUSH esi
    minimapMetricsKernel_0053aafd:
        PUSH ebx
    minimapMetricsKernel_0053aafe:
        SUB esp, 0x34
    minimapMetricsKernel_0053ab01:
        MOV ebx, ecx
    minimapMetricsKernel_0053ab03:
        MOV esi, dword ptr [esp + 0x40]
    minimapMetricsKernel_0053ab07:
        CALL SelectedGameHudVehicle
    minimapMetricsKernel_0053ab0c:
        MOV ecx, eax
    minimapMetricsKernel_0053ab0e:
        TEST ecx, ecx
    minimapMetricsKernel_0053ab10:
        JE minimapMetricsKernel_0053ad05
    minimapMetricsKernel_0053ab16:
        MOV edx, dword ptr [ecx]
    minimapMetricsKernel_0053ab18:
        LEA eax, [esp]
    minimapMetricsKernel_0053ab1b:
        PUSH eax
    minimapMetricsKernel_0053ab1c:
        CALL dword ptr [edx]
    minimapMetricsKernel_0053ab1e:
        FLD dword ptr [esp + 0x24]
    minimapMetricsKernel_0053ab22:
        FLD dword ptr [esp + 0x2c]
    minimapMetricsKernel_0053ab26:
        FXCH st(1)
    minimapMetricsKernel_0053ab28:
        PUSH eax
        MOV eax, dword ptr [minimapOriginX]
        FSUB dword ptr [eax]
        POP eax
    minimapMetricsKernel_0053ab2e:
        FXCH st(1)
    minimapMetricsKernel_0053ab30:
        PUSH eax
        MOV eax, dword ptr [minimapOriginZ]
        FSUB dword ptr [eax]
        POP eax
    minimapMetricsKernel_0053ab36:
        FXCH st(1)
    minimapMetricsKernel_0053ab38:
        FST dword ptr [esi]
    minimapMetricsKernel_0053ab3a:
        FXCH st(1)
    minimapMetricsKernel_0053ab3c:
        FST dword ptr [esi + 4]
    minimapMetricsKernel_0053ab3f:
        FXCH st(1)
    minimapMetricsKernel_0053ab41:
        PUSH eax
        MOV eax, dword ptr [minimapWidth]
        FDIV dword ptr [eax]
        POP eax
    minimapMetricsKernel_0053ab47:
        FXCH st(1)
    minimapMetricsKernel_0053ab49:
        FCHS
    minimapMetricsKernel_0053ab4b:
        FXCH st(1)
    minimapMetricsKernel_0053ab4d:
        FSTP dword ptr [esi]
    minimapMetricsKernel_0053ab4f:
        PUSH eax
        MOV eax, dword ptr [minimapHeight]
        FDIV dword ptr [eax]
        POP eax
    minimapMetricsKernel_0053ab55:
        FSTP dword ptr [esi + 4]
    minimapMetricsKernel_0053ab58:
        FLD dword ptr [esp + 0x20]
    minimapMetricsKernel_0053ab5c:
        FLD dword ptr [esp + 0x18]
    minimapMetricsKernel_0053ab60:
        FLD st(1)
    minimapMetricsKernel_0053ab62:
        FMUL st(0), st(0)
    minimapMetricsKernel_0053ab64:
        FLD st(1)
    minimapMetricsKernel_0053ab66:
        FMUL st(0), st(0)
    minimapMetricsKernel_0053ab68:
        FADDP st(1), st(0)
    minimapMetricsKernel_0053ab6a:
        FSQRT
    minimapMetricsKernel_0053ab6c:
        FCOM dword ptr [minimapLiteral_008fc6d8]
    minimapMetricsKernel_0053ab72:
        FNSTSW ax
    minimapMetricsKernel_0053ab74:
        SAHF
    minimapMetricsKernel_0053ab75:
        JE minimapMetricsKernel_0053acee
    minimapMetricsKernel_0053ab7b:
        FDIV st(2), st(0)
    minimapMetricsKernel_0053ab7d:
        FDIVP st(1), st(0)
    minimapMetricsKernel_0053ab7f:
        FXCH st(1)
    minimapMetricsKernel_0053ab81:
        FST dword ptr [esi + 8]
    minimapMetricsKernel_0053ab84:
        FXCH st(1)
    minimapMetricsKernel_0053ab86:
        FST dword ptr [esi + 0xc]
    minimapMetricsKernel_0053ab89:
        FXCH st(1)
    minimapMetricsKernel_0053ab8b:
        FPATAN
    minimapMetricsKernel_0053ab8d:
        FADD dword ptr [minimapLiteral_008fc6e0]
    minimapMetricsKernel_0053ab93:
        FST dword ptr [esi + 0x10]
    minimapMetricsKernel_0053ab96:
        FSINCOS
    minimapMetricsKernel_0053ab98:
        FSTP dword ptr [esi + 0x14]
    minimapMetricsKernel_0053ab9b:
        FSTP dword ptr [esi + 0x18]
    minimapMetricsKernel_0053ab9e:
        FLD dword ptr [minimapLiteral_008fc6e4]
    minimapMetricsKernel_0053aba4:
        FLD dword ptr [ebx + 0xc]
    minimapMetricsKernel_0053aba7:
        FMUL st(0), st(1)
    minimapMetricsKernel_0053aba9:
        FADD dword ptr [ebx + 4]
    minimapMetricsKernel_0053abac:
        FLD dword ptr [ebx + 0x10]
    minimapMetricsKernel_0053abaf:
        FMUL st(0), st(2)
    minimapMetricsKernel_0053abb1:
        FADD dword ptr [ebx + 8]
    minimapMetricsKernel_0053abb4:
        FXCH st(1)
    minimapMetricsKernel_0053abb6:
        FSTP dword ptr [esi + 0x1c]
    minimapMetricsKernel_0053abb9:
        FSTP dword ptr [esi + 0x20]
    minimapMetricsKernel_0053abbc:
        FLD dword ptr [ebx + 0xc]
    minimapMetricsKernel_0053abbf:
        FMUL st(0), st(1)
    minimapMetricsKernel_0053abc1:
        FLD dword ptr [ebx + 0x10]
    minimapMetricsKernel_0053abc4:
        FMULP st(2), st(0)
    minimapMetricsKernel_0053abc6:
        FSTP dword ptr [esi + 0x24]
    minimapMetricsKernel_0053abc9:
        FSTP dword ptr [esi + 0x28]
    minimapMetricsKernel_0053abcc:
        FLD dword ptr [esi]
    minimapMetricsKernel_0053abce:
        FADD dword ptr [minimapLiteral_008fc6d8]
    minimapMetricsKernel_0053abd4:
        FLD dword ptr [minimapLiteral_008fc6dc]
    minimapMetricsKernel_0053abda:
        FADD dword ptr [esi + 4]
    minimapMetricsKernel_0053abdd:
        FXCH st(1)
    minimapMetricsKernel_0053abdf:
        FSTP dword ptr [esi + 0x2c]
    minimapMetricsKernel_0053abe2:
        FSTP dword ptr [esi + 0x30]
    minimapMetricsKernel_0053abe5:
        CALL SelectedGameHudVehicle
    minimapMetricsKernel_0053abea:
        MOV ecx, eax
    minimapMetricsKernel_0053abec:
        TEST ecx, ecx
    minimapMetricsKernel_0053abee:
        JE minimapMetricsKernel_0053ace0
    minimapMetricsKernel_0053abf4:
        PUSH eax
        MOV eax, dword ptr [minimapCurrent]
        CMP dword ptr [eax], 0
        POP eax
    minimapMetricsKernel_0053abfb:
        JE minimapMetricsKernel_0053ace0
    minimapMetricsKernel_0053ac01:
        FLD dword ptr [minimapLiteral_008fc6d8]
    minimapMetricsKernel_0053ac07:
        PUSH eax
        MOV eax, dword ptr [minimapWidth]
        FLD dword ptr [eax]
        POP eax
    minimapMetricsKernel_0053ac0d:
        FCOM st(1)
    minimapMetricsKernel_0053ac0f:
        FNSTSW ax
    minimapMetricsKernel_0053ac11:
        SAHF
    minimapMetricsKernel_0053ac12:
        JE minimapMetricsKernel_0053acc3
    minimapMetricsKernel_0053ac18:
        XOR edx, edx
    minimapMetricsKernel_0053ac1a:
        TEST edx, edx
    minimapMetricsKernel_0053ac1c:
        JNE minimapMetricsKernel_0053aca5
    minimapMetricsKernel_0053ac22:
        FSTP st(1)
    minimapMetricsKernel_0053ac24:
        FSTP st(0)
    minimapMetricsKernel_0053ac26:
        MOV edx, dword ptr [ecx]
    minimapMetricsKernel_0053ac28:
        CALL dword ptr [edx + 0x88]
    minimapMetricsKernel_0053ac2e:
        PUSH ecx
        MOV ecx, dword ptr [minimapCurrent]
        MOV eax, dword ptr [ecx]
        POP ecx
    minimapMetricsKernel_0053ac33:
        FLD dword ptr [eax + 0x10c]
    minimapMetricsKernel_0053ac39:
        FSUB st(1), st(0)
    minimapMetricsKernel_0053ac3b:
        FLD dword ptr [eax + 0x110]
    minimapMetricsKernel_0053ac41:
        FSUBRP st(1), st(0)
    minimapMetricsKernel_0053ac43:
        FDIVP st(1), st(0)
    minimapMetricsKernel_0053ac45:
        FADD dword ptr [minimapLiteral_008fc6d8]
    minimapMetricsKernel_0053ac4b:
        FSTP dword ptr [esp + 0x30]
    minimapMetricsKernel_0053ac4f:
        MOV ecx, dword ptr [esp + 0x30]
    minimapMetricsKernel_0053ac53:
        MOV edx, ecx
    minimapMetricsKernel_0053ac55:
        NOT edx
    minimapMetricsKernel_0053ac57:
        SAR edx, 0x1f
    minimapMetricsKernel_0053ac5a:
        AND ecx, edx
    minimapMetricsKernel_0053ac5c:
        MOV dword ptr [esp + 0x30], ecx
    minimapMetricsKernel_0053ac60:
        FLD dword ptr [minimapLiteral_008fc6e8]
    minimapMetricsKernel_0053ac66:
        FADD dword ptr [esp + 0x30]
    minimapMetricsKernel_0053ac6a:
        FSTP dword ptr [esp + 0x30]
    minimapMetricsKernel_0053ac6e:
        MOV edx, dword ptr [esp + 0x30]
    minimapMetricsKernel_0053ac72:
        MOV ebx, edx
    minimapMetricsKernel_0053ac74:
        SAR ebx, 0x1f
    minimapMetricsKernel_0053ac77:
        AND edx, ebx
    minimapMetricsKernel_0053ac79:
        MOV dword ptr [esp + 0x30], edx
    minimapMetricsKernel_0053ac7d:
        FLD dword ptr [minimapLiteral_008fc6dc]
    minimapMetricsKernel_0053ac83:
        FADD dword ptr [esp + 0x30]
    minimapMetricsKernel_0053ac87:
        FLD dword ptr [eax + 0x104]
    minimapMetricsKernel_0053ac8d:
        FLD dword ptr [eax + 0x108]
    minimapMetricsKernel_0053ac93:
        FSUB st(0), st(1)
    minimapMetricsKernel_0053ac95:
        FMULP st(2), st(0)
    minimapMetricsKernel_0053ac97:
        FADDP st(1), st(0)
    minimapMetricsKernel_0053ac99:
        FMUL dword ptr [minimapLiteral_008fc6e4]
    minimapMetricsKernel_0053ac9f:
        PUSH eax
        MOV eax, dword ptr [minimapWidth]
        FLD dword ptr [eax]
        POP eax
    minimapMetricsKernel_0053aca5:
        FXCH st(1)
    minimapMetricsKernel_0053aca7:
        FADD st(0), st(0)
    minimapMetricsKernel_0053aca9:
        FDIVR st(1), st(0)
    minimapMetricsKernel_0053acab:
        PUSH eax
        MOV eax, dword ptr [minimapHeight]
        FLD dword ptr [eax]
        POP eax
    minimapMetricsKernel_0053acb1:
        FDIVP st(1), st(0)
    minimapMetricsKernel_0053acb3:
        FXCH st(1)
    minimapMetricsKernel_0053acb5:
        FSTP dword ptr [esi + 0x34]
    minimapMetricsKernel_0053acb8:
        FSTP dword ptr [esi + 0x38]
    minimapMetricsKernel_0053acbb:
        ADD esp, 0x34
    minimapMetricsKernel_0053acbe:
        POP ebx
    minimapMetricsKernel_0053acbf:
        POP esi
    minimapMetricsKernel_0053acc0:
        RET 4
    minimapMetricsKernel_0053acc3:
        FXCH st(1)
    minimapMetricsKernel_0053acc5:
        PUSH eax
        MOV eax, dword ptr [minimapHeight]
        FCOM dword ptr [eax]
        POP eax
    minimapMetricsKernel_0053accb:
        FNSTSW ax
    minimapMetricsKernel_0053accd:
        SAHF
    minimapMetricsKernel_0053acce:
        FXCH st(1)
    minimapMetricsKernel_0053acd0:
        JNE minimapMetricsKernel_0053ac18
    minimapMetricsKernel_0053acd6:
        MOV edx, 1
    minimapMetricsKernel_0053acdb:
        JMP minimapMetricsKernel_0053ac1a
    minimapMetricsKernel_0053ace0:
        FLD dword ptr [minimapLiteral_008fc6d8]
    minimapMetricsKernel_0053ace6:
        PUSH eax
        MOV eax, dword ptr [minimapWidth]
        FLD dword ptr [eax]
        POP eax
    minimapMetricsKernel_0053acec:
        JMP minimapMetricsKernel_0053aca5
    minimapMetricsKernel_0053acee:
        FSTP st(1)
    minimapMetricsKernel_0053acf0:
        FSTP st(0)
    minimapMetricsKernel_0053acf2:
        FSTP st(0)
    minimapMetricsKernel_0053acf4:
        FLD dword ptr [minimapLiteral_008fc6d8]
    minimapMetricsKernel_0053acfa:
        FLD dword ptr [minimapLiteral_008fc6d8]
    minimapMetricsKernel_0053ad00:
        JMP minimapMetricsKernel_0053ab7f
    minimapMetricsKernel_0053ad05:
        XOR eax, eax
    minimapMetricsKernel_0053ad07:
        MOV edx, 0x3f800000
    minimapMetricsKernel_0053ad0c:
        MOV dword ptr [esi], eax
    minimapMetricsKernel_0053ad0e:
        MOV dword ptr [esi + 4], eax
    minimapMetricsKernel_0053ad11:
        MOV dword ptr [esi + 8], eax
    minimapMetricsKernel_0053ad14:
        MOV dword ptr [esi + 0xc], eax
    minimapMetricsKernel_0053ad17:
        MOV dword ptr [esi + 0x10], eax
    minimapMetricsKernel_0053ad1a:
        FLD dword ptr [minimapLiteral_008fc6d8]
    minimapMetricsKernel_0053ad20:
        FSINCOS
    minimapMetricsKernel_0053ad22:
        FSTP dword ptr [esi + 0x14]
    minimapMetricsKernel_0053ad25:
        FSTP dword ptr [esi + 0x18]
    minimapMetricsKernel_0053ad28:
        MOV dword ptr [esi + 0x1c], eax
    minimapMetricsKernel_0053ad2b:
        MOV dword ptr [esi + 0x20], eax
    minimapMetricsKernel_0053ad2e:
        MOV dword ptr [esi + 0x24], edx
    minimapMetricsKernel_0053ad31:
        MOV dword ptr [esi + 0x28], edx
    minimapMetricsKernel_0053ad34:
        MOV dword ptr [esi + 0x2c], eax
    minimapMetricsKernel_0053ad37:
        MOV dword ptr [esi + 0x30], eax
    minimapMetricsKernel_0053ad3a:
        MOV dword ptr [esi + 0x34], edx
    minimapMetricsKernel_0053ad3d:
        MOV dword ptr [esi + 0x38], edx
    minimapMetricsKernel_0053ad40:
        ADD esp, 0x34
    minimapMetricsKernel_0053ad43:
        POP ebx
    minimapMetricsKernel_0053ad44:
        POP esi
    minimapMetricsKernel_0053ad45:
        RET 4
    }
}
__declspec(naked) void __fastcall minimapRoadsKernel(NativeMinimapRecord*,void*,NativeMinimapMetrics*) { //0053ad48
    __asm {
    minimapRoadsKernel_0053ad48:
        PUSH esi
    minimapRoadsKernel_0053ad49:
        PUSH ebx
    minimapRoadsKernel_0053ad4a:
        SUB esp, 0xfc
    minimapRoadsKernel_0053ad50:
        MOV ebx, ecx
    minimapRoadsKernel_0053ad52:
        CALL CurrentGameCarPlayerPaths
    minimapRoadsKernel_0053ad57:
        MOV esi, eax
    minimapRoadsKernel_0053ad59:
        TEST esi, esi
    minimapRoadsKernel_0053ad5b:
        JE minimapRoadsKernel_0053b389
    minimapRoadsKernel_0053ad61:
        CMP dword ptr [esi + 0x14], 0
    minimapRoadsKernel_0053ad65:
        JNE minimapRoadsKernel_0053b389
    minimapRoadsKernel_0053ad6b:
        MOV ecx, 0xffffffff
    minimapRoadsKernel_0053ad70:
        CALL minimapSelectTexture
    minimapRoadsKernel_0053ad75:
        XOR eax, eax
    minimapRoadsKernel_0053ad77:
        CMP dword ptr [esi + 4], 0
    minimapRoadsKernel_0053ad7b:
        JLE minimapRoadsKernel_0053ae21
    minimapRoadsKernel_0053ad81:
        MOV dword ptr [esp + 8], ebx
    minimapRoadsKernel_0053ad85:
        MOV dword ptr [esp + 4], edi
    minimapRoadsKernel_0053ad89:
        MOV dword ptr [esp], ebp
    minimapRoadsKernel_0053ad8c:
        MOV ebp, esi
    minimapRoadsKernel_0053ad8e:
        MOV esi, eax
    minimapRoadsKernel_0053ad90:
        MOV edi, dword ptr [esp + 0x108]
    minimapRoadsKernel_0053ad97:
        MOV ebx, dword ptr [ebp + 8]
    minimapRoadsKernel_0053ad9a:
        MOV ebx, dword ptr [ebx + esi*4]
    minimapRoadsKernel_0053ad9d:
        MOV eax, dword ptr [ebx]
    minimapRoadsKernel_0053ad9f:
        LEA edx, [esp + 0xec]
    minimapRoadsKernel_0053ada6:
        MOV ecx, ebx
    minimapRoadsKernel_0053ada8:
        PUSH 0
    minimapRoadsKernel_0053adaa:
        PUSH edx
    minimapRoadsKernel_0053adab:
        CALL dword ptr [eax + 8]
    minimapRoadsKernel_0053adae:
        MOV edx, dword ptr [ebx]
    minimapRoadsKernel_0053adb0:
        MOV ecx, ebx
    minimapRoadsKernel_0053adb2:
        CALL dword ptr [edx + 4]
    minimapRoadsKernel_0053adb5:
        MOV eax, dword ptr [ebx]
    minimapRoadsKernel_0053adb7:
        ADD esp, -8
    minimapRoadsKernel_0053adba:
        LEA edx, [esp + 0xe8]
    minimapRoadsKernel_0053adc1:
        MOV dword ptr [esp], edx
    minimapRoadsKernel_0053adc4:
        MOV ecx, ebx
    minimapRoadsKernel_0053adc6:
        FSTP dword ptr [esp + 4]
    minimapRoadsKernel_0053adca:
        CALL dword ptr [eax + 8]
    minimapRoadsKernel_0053adcd:
        MOV byte ptr [esp + 0xf8], 0xa0
    minimapRoadsKernel_0053add5:
        LEA ebx, [esp + 0xec]
    minimapRoadsKernel_0053addc:
        LEA edx, [esp + 0xe0]
    minimapRoadsKernel_0053ade3:
        MOV byte ptr [esp + 0xf9], 0x10
    minimapRoadsKernel_0053adeb:
        MOV byte ptr [esp + 0xfa], 0xa
    minimapRoadsKernel_0053adf3:
        MOV byte ptr [esp + 0xfb], 0xf0
    minimapRoadsKernel_0053adfb:
        PUSH 2
    minimapRoadsKernel_0053adfd:
        PUSH dword ptr [esp + 0xfc]
    minimapRoadsKernel_0053ae04:
        PUSH edx
    minimapRoadsKernel_0053ae05:
        PUSH ebx
    minimapRoadsKernel_0053ae06:
        PUSH edi
    minimapRoadsKernel_0053ae07:
        MOV ecx, dword ptr [esp + 0x1c]
    minimapRoadsKernel_0053ae0b:
        CALL minimapRoadSegmentKernel
    minimapRoadsKernel_0053ae10:
        INC esi
    minimapRoadsKernel_0053ae11:
        CMP esi, dword ptr [ebp + 4]
    minimapRoadsKernel_0053ae14:
        JL minimapRoadsKernel_0053ad97
    minimapRoadsKernel_0053ae16:
        MOV ebx, dword ptr [esp + 8]
    minimapRoadsKernel_0053ae1a:
        MOV edi, dword ptr [esp + 4]
    minimapRoadsKernel_0053ae1e:
        MOV ebp, dword ptr [esp]
    minimapRoadsKernel_0053ae21:
        CALL SelectedGameHudVehicle
    minimapRoadsKernel_0053ae26:
        TEST eax, eax
    minimapRoadsKernel_0053ae28:
        JE minimapRoadsKernel_0053b389
    minimapRoadsKernel_0053ae2e:
        MOV eax, dword ptr [eax + 0x78c]
    minimapRoadsKernel_0053ae34:
        TEST eax, eax
    minimapRoadsKernel_0053ae36:
        JE minimapRoadsKernel_0053b389
    minimapRoadsKernel_0053ae3c:
        MOV esi, dword ptr [eax + 0x24]
    minimapRoadsKernel_0053ae3f:
        TEST esi, esi
    minimapRoadsKernel_0053ae41:
        JE minimapRoadsKernel_0053b389
    minimapRoadsKernel_0053ae47:
        MOV byte ptr [esp + 0xdc], 0x78
    minimapRoadsKernel_0053ae4f:
        LEA edx, [esp + 0xcc]
    minimapRoadsKernel_0053ae56:
        XOR eax, eax
    minimapRoadsKernel_0053ae58:
        MOV byte ptr [esp + 0xdd], 0x28
    minimapRoadsKernel_0053ae60:
        MOV ecx, esi
    minimapRoadsKernel_0053ae62:
        MOV byte ptr [esp + 0xde], 0x14
    minimapRoadsKernel_0053ae6a:
        MOV byte ptr [esp + 0xdf], 0xff
    minimapRoadsKernel_0053ae72:
        PUSH eax
    minimapRoadsKernel_0053ae73:
        PUSH eax
    minimapRoadsKernel_0053ae74:
        PUSH edx
    minimapRoadsKernel_0053ae75:
        CALL WriteGameCarPathPosition
    minimapRoadsKernel_0053ae7a:
        LEA edx, [esp + 0xb4]
    minimapRoadsKernel_0053ae81:
        XOR eax, eax
    minimapRoadsKernel_0053ae83:
        MOV ecx, esi
    minimapRoadsKernel_0053ae85:
        PUSH eax
    minimapRoadsKernel_0053ae86:
        PUSH eax
    minimapRoadsKernel_0053ae87:
        PUSH edx
    minimapRoadsKernel_0053ae88:
        CALL WriteGameCarPathTangent
    minimapRoadsKernel_0053ae8d:
        FLD dword ptr [esp + 0xb4]
    minimapRoadsKernel_0053ae94:
        XOR edx, edx
    minimapRoadsKernel_0053ae96:
        FST dword ptr [esp + 0x34]
    minimapRoadsKernel_0053ae9a:
        FMUL st(0), st(0)
    minimapRoadsKernel_0053ae9c:
        FLD dword ptr [esp + 0xb8]
    minimapRoadsKernel_0053aea3:
        FST dword ptr [esp + 0x24]
    minimapRoadsKernel_0053aea7:
        FLD dword ptr [esp + 0xbc]
    minimapRoadsKernel_0053aeae:
        FXCH st(1)
    minimapRoadsKernel_0053aeb0:
        FMUL st(0), st(0)
    minimapRoadsKernel_0053aeb2:
        FXCH st(1)
    minimapRoadsKernel_0053aeb4:
        FST dword ptr [esp + 0x30]
    minimapRoadsKernel_0053aeb8:
        FXCH st(1)
    minimapRoadsKernel_0053aeba:
        FADDP st(2), st(0)
    minimapRoadsKernel_0053aebc:
        FMUL st(0), st(0)
    minimapRoadsKernel_0053aebe:
        FADDP st(1), st(0)
    minimapRoadsKernel_0053aec0:
        FSQRT
    minimapRoadsKernel_0053aec2:
        FLD dword ptr [minimapLiteral_008fc6ec]
    minimapRoadsKernel_0053aec8:
        FCOM st(1)
    minimapRoadsKernel_0053aeca:
        FNSTSW ax
    minimapRoadsKernel_0053aecc:
        SAHF
    minimapRoadsKernel_0053aecd:
        JE minimapRoadsKernel_0053b3fb
    minimapRoadsKernel_0053aed3:
        FLD dword ptr [esp + 0x34]
    minimapRoadsKernel_0053aed7:
        FDIV st(0), st(2)
    minimapRoadsKernel_0053aed9:
        FSTP dword ptr [esp + 0x34]
    minimapRoadsKernel_0053aedd:
        FLD dword ptr [esp + 0x24]
    minimapRoadsKernel_0053aee1:
        FDIV st(0), st(2)
    minimapRoadsKernel_0053aee3:
        FSTP dword ptr [esp + 0x24]
    minimapRoadsKernel_0053aee7:
        FLD dword ptr [esp + 0x30]
    minimapRoadsKernel_0053aeeb:
        FDIVRP st(2), st(0)
    minimapRoadsKernel_0053aeed:
        FXCH st(1)
    minimapRoadsKernel_0053aeef:
        FSTP dword ptr [esp + 0x30]
    minimapRoadsKernel_0053aef3:
        FLD dword ptr [esp + 0x24]
    minimapRoadsKernel_0053aef7:
        FMUL st(0), st(1)
    minimapRoadsKernel_0053aef9:
        FLD dword ptr [esp + 0x30]
    minimapRoadsKernel_0053aefd:
        FLD st(0)
    minimapRoadsKernel_0053aeff:
        FSUBR st(0), st(2)
    minimapRoadsKernel_0053af01:
        FST dword ptr [esp + 0x48]
    minimapRoadsKernel_0053af05:
        FXCH st(1)
    minimapRoadsKernel_0053af07:
        FMUL st(0), st(3)
    minimapRoadsKernel_0053af09:
        FLD dword ptr [esp + 0x34]
    minimapRoadsKernel_0053af0d:
        FLD st(0)
    minimapRoadsKernel_0053af0f:
        FMUL st(0), st(5)
    minimapRoadsKernel_0053af11:
        FADDP st(2), st(0)
    minimapRoadsKernel_0053af13:
        FSUBRP st(3), st(0)
    minimapRoadsKernel_0053af15:
        FST dword ptr [esp + 0x44]
    minimapRoadsKernel_0053af19:
        FXCH st(1)
    minimapRoadsKernel_0053af1b:
        FMUL st(0), st(0)
    minimapRoadsKernel_0053af1d:
        FXCH st(2)
    minimapRoadsKernel_0053af1f:
        FST dword ptr [esp + 0x4c]
    minimapRoadsKernel_0053af23:
        FXCH st(1)
    minimapRoadsKernel_0053af25:
        FMUL st(0), st(0)
    minimapRoadsKernel_0053af27:
        FADDP st(2), st(0)
    minimapRoadsKernel_0053af29:
        FMUL st(0), st(0)
    minimapRoadsKernel_0053af2b:
        FADDP st(1), st(0)
    minimapRoadsKernel_0053af2d:
        FSQRT
    minimapRoadsKernel_0053af2f:
        FCOM st(1)
    minimapRoadsKernel_0053af31:
        FXCH st(1)
    minimapRoadsKernel_0053af33:
        FSTP st(0)
    minimapRoadsKernel_0053af35:
        FNSTSW ax
    minimapRoadsKernel_0053af37:
        SAHF
    minimapRoadsKernel_0053af38:
        JE minimapRoadsKernel_0053b3d6
    minimapRoadsKernel_0053af3e:
        FLD dword ptr [esp + 0x48]
    minimapRoadsKernel_0053af42:
        FDIV st(0), st(1)
    minimapRoadsKernel_0053af44:
        FSTP dword ptr [esp + 0x48]
    minimapRoadsKernel_0053af48:
        FLD dword ptr [esp + 0x44]
    minimapRoadsKernel_0053af4c:
        FDIV st(0), st(1)
    minimapRoadsKernel_0053af4e:
        FSTP dword ptr [esp + 0x44]
    minimapRoadsKernel_0053af52:
        FLD dword ptr [esp + 0x4c]
    minimapRoadsKernel_0053af56:
        FDIVRP st(1), st(0)
    minimapRoadsKernel_0053af58:
        FSTP dword ptr [esp + 0x4c]
    minimapRoadsKernel_0053af5c:
        LEA eax, [esp + 0xa0]
    minimapRoadsKernel_0053af63:
        MOV ecx, esi
    minimapRoadsKernel_0053af65:
        PUSH edx
    minimapRoadsKernel_0053af66:
        PUSH 0
    minimapRoadsKernel_0053af68:
        PUSH eax
    minimapRoadsKernel_0053af69:
        CALL WriteGameCarPathWidth
    minimapRoadsKernel_0053af6e:
        MOV eax, dword ptr [esi + 4]
    minimapRoadsKernel_0053af71:
        LEA edx, [esp + 0xc0]
    minimapRoadsKernel_0053af78:
        DEC eax
    minimapRoadsKernel_0053af79:
        PUSH dword ptr [esi + 0x20]
    minimapRoadsKernel_0053af7c:
        MOV ecx, esi
    minimapRoadsKernel_0053af7e:
        PUSH eax
    minimapRoadsKernel_0053af7f:
        PUSH edx
    minimapRoadsKernel_0053af80:
        CALL WriteGameCarPathPosition
    minimapRoadsKernel_0053af85:
        MOV eax, dword ptr [esi + 4]
    minimapRoadsKernel_0053af88:
        LEA edx, [esp + 0xa8]
    minimapRoadsKernel_0053af8f:
        DEC eax
    minimapRoadsKernel_0053af90:
        PUSH dword ptr [esi + 0x20]
    minimapRoadsKernel_0053af93:
        MOV ecx, esi
    minimapRoadsKernel_0053af95:
        PUSH eax
    minimapRoadsKernel_0053af96:
        PUSH edx
    minimapRoadsKernel_0053af97:
        CALL WriteGameCarPathTangent
    minimapRoadsKernel_0053af9c:
        FLD dword ptr [esp + 0xa8]
    minimapRoadsKernel_0053afa3:
        FST dword ptr [esp + 0x28]
    minimapRoadsKernel_0053afa7:
        FLD dword ptr [esp + 0xac]
    minimapRoadsKernel_0053afae:
        FXCH st(1)
    minimapRoadsKernel_0053afb0:
        FMUL st(0), st(0)
    minimapRoadsKernel_0053afb2:
        FXCH st(1)
    minimapRoadsKernel_0053afb4:
        FST dword ptr [esp + 0x20]
    minimapRoadsKernel_0053afb8:
        FMUL st(0), st(0)
    minimapRoadsKernel_0053afba:
        FLD dword ptr [esp + 0xb0]
    minimapRoadsKernel_0053afc1:
        FXCH st(1)
    minimapRoadsKernel_0053afc3:
        FADDP st(2), st(0)
    minimapRoadsKernel_0053afc5:
        FST dword ptr [esp + 0x2c]
    minimapRoadsKernel_0053afc9:
        FMUL st(0), st(0)
    minimapRoadsKernel_0053afcb:
        FADDP st(1), st(0)
    minimapRoadsKernel_0053afcd:
        FSQRT
    minimapRoadsKernel_0053afcf:
        FLD dword ptr [minimapLiteral_008fc6ec]
    minimapRoadsKernel_0053afd5:
        FCOM st(1)
    minimapRoadsKernel_0053afd7:
        FNSTSW ax
    minimapRoadsKernel_0053afd9:
        SAHF
    minimapRoadsKernel_0053afda:
        FSTP dword ptr [esp + 0x3c]
    minimapRoadsKernel_0053afde:
        JE minimapRoadsKernel_0053b3b1
    minimapRoadsKernel_0053afe4:
        FLD dword ptr [esp + 0x28]
    minimapRoadsKernel_0053afe8:
        FDIV st(0), st(1)
    minimapRoadsKernel_0053afea:
        FSTP dword ptr [esp + 0x28]
    minimapRoadsKernel_0053afee:
        FLD dword ptr [esp + 0x20]
    minimapRoadsKernel_0053aff2:
        FDIV st(0), st(1)
    minimapRoadsKernel_0053aff4:
        FSTP dword ptr [esp + 0x20]
    minimapRoadsKernel_0053aff8:
        FLD dword ptr [esp + 0x2c]
    minimapRoadsKernel_0053affc:
        FDIVRP st(1), st(0)
    minimapRoadsKernel_0053affe:
        FSTP dword ptr [esp + 0x2c]
    minimapRoadsKernel_0053b002:
        FLD dword ptr [esp + 0x20]
    minimapRoadsKernel_0053b006:
        FLD dword ptr [esp + 0x3c]
    minimapRoadsKernel_0053b00a:
        FMUL st(1), st(0)
    minimapRoadsKernel_0053b00c:
        FLD dword ptr [esp + 0x2c]
    minimapRoadsKernel_0053b010:
        FLD st(0)
    minimapRoadsKernel_0053b012:
        FSUBR st(0), st(3)
    minimapRoadsKernel_0053b014:
        FLD dword ptr [esp + 0x28]
    minimapRoadsKernel_0053b018:
        FLD st(0)
    minimapRoadsKernel_0053b01a:
        FMUL st(0), st(4)
    minimapRoadsKernel_0053b01c:
        FXCH st(3)
    minimapRoadsKernel_0053b01e:
        FMUL st(0), st(4)
    minimapRoadsKernel_0053b020:
        FADDP st(3), st(0)
    minimapRoadsKernel_0053b022:
        FSUBRP st(4), st(0)
    minimapRoadsKernel_0053b024:
        FXCH st(1)
    minimapRoadsKernel_0053b026:
        FST dword ptr [esp + 0x38]
    minimapRoadsKernel_0053b02a:
        FLD st(1)
    minimapRoadsKernel_0053b02c:
        FMUL st(0), st(0)
    minimapRoadsKernel_0053b02e:
        FXCH st(4)
    minimapRoadsKernel_0053b030:
        FST dword ptr [esp + 0x40]
    minimapRoadsKernel_0053b034:
        FXCH st(1)
    minimapRoadsKernel_0053b036:
        FMUL st(0), st(0)
    minimapRoadsKernel_0053b038:
        FADDP st(4), st(0)
    minimapRoadsKernel_0053b03a:
        FMUL st(0), st(0)
    minimapRoadsKernel_0053b03c:
        FADDP st(3), st(0)
    minimapRoadsKernel_0053b03e:
        FXCH st(2)
    minimapRoadsKernel_0053b040:
        FSQRT
    minimapRoadsKernel_0053b042:
        FCOM st(1)
    minimapRoadsKernel_0053b044:
        FXCH st(1)
    minimapRoadsKernel_0053b046:
        FSTP st(0)
    minimapRoadsKernel_0053b048:
        FNSTSW ax
    minimapRoadsKernel_0053b04a:
        SAHF
    minimapRoadsKernel_0053b04b:
        JE minimapRoadsKernel_0053b394
    minimapRoadsKernel_0053b051:
        FDIV st(1), st(0)
    minimapRoadsKernel_0053b053:
        FXCH st(1)
    minimapRoadsKernel_0053b055:
        FSTP dword ptr [esp + 0x3c]
    minimapRoadsKernel_0053b059:
        FLD dword ptr [esp + 0x38]
    minimapRoadsKernel_0053b05d:
        FDIV st(0), st(1)
    minimapRoadsKernel_0053b05f:
        FSTP dword ptr [esp + 0x38]
    minimapRoadsKernel_0053b063:
        FLD dword ptr [esp + 0x40]
    minimapRoadsKernel_0053b067:
        FDIVRP st(1), st(0)
    minimapRoadsKernel_0053b069:
        FSTP dword ptr [esp + 0x40]
    minimapRoadsKernel_0053b06d:
        MOV eax, dword ptr [esi + 4]
    minimapRoadsKernel_0053b070:
        LEA edx, [esp + 0x98]
    minimapRoadsKernel_0053b077:
        DEC eax
    minimapRoadsKernel_0053b078:
        PUSH dword ptr [esi + 0x20]
    minimapRoadsKernel_0053b07b:
        MOV ecx, esi
    minimapRoadsKernel_0053b07d:
        PUSH eax
    minimapRoadsKernel_0053b07e:
        PUSH edx
    minimapRoadsKernel_0053b07f:
        CALL WriteGameCarPathWidth
    minimapRoadsKernel_0053b084:
        FLD dword ptr [esp + 0xa0]
    minimapRoadsKernel_0053b08b:
        FLD dword ptr [esp + 0x48]
    minimapRoadsKernel_0053b08f:
        FLD st(0)
    minimapRoadsKernel_0053b091:
        FMUL st(0), st(2)
    minimapRoadsKernel_0053b093:
        FLD dword ptr [esp + 0x44]
    minimapRoadsKernel_0053b097:
        FLD st(0)
    minimapRoadsKernel_0053b099:
        FMUL st(0), st(4)
    minimapRoadsKernel_0053b09b:
        FLD dword ptr [esp + 0x4c]
    minimapRoadsKernel_0053b09f:
        FMUL st(5), st(0)
    minimapRoadsKernel_0053b0a1:
        FXCH st(3)
    minimapRoadsKernel_0053b0a3:
        FMUL dword ptr [minimapLiteral_008fc6f0]
    minimapRoadsKernel_0053b0a9:
        FXCH st(1)
    minimapRoadsKernel_0053b0ab:
        FMUL dword ptr [minimapLiteral_008fc6f0]
    minimapRoadsKernel_0053b0b1:
        FXCH st(5)
    minimapRoadsKernel_0053b0b3:
        FMUL dword ptr [minimapLiteral_008fc6f0]
    minimapRoadsKernel_0053b0b9:
        FLD dword ptr [esp + 0xcc]
    minimapRoadsKernel_0053b0c0:
        FADD st(2), st(0)
    minimapRoadsKernel_0053b0c2:
        FXCH st(2)
    minimapRoadsKernel_0053b0c4:
        FST dword ptr [esp + 0x18]
    minimapRoadsKernel_0053b0c8:
        FXCH st(6)
    minimapRoadsKernel_0053b0ca:
        FADD dword ptr [esp + 0xd0]
    minimapRoadsKernel_0053b0d1:
        FST dword ptr [esp + 0x1c]
    minimapRoadsKernel_0053b0d5:
        FLD dword ptr [esp + 0xd4]
    minimapRoadsKernel_0053b0dc:
        FADD st(2), st(0)
    minimapRoadsKernel_0053b0de:
        FXCH st(2)
    minimapRoadsKernel_0053b0e0:
        FST dword ptr [esp + 0x14]
    minimapRoadsKernel_0053b0e4:
        FXCH st(7)
    minimapRoadsKernel_0053b0e6:
        FSTP dword ptr [esp + 0x80]
    minimapRoadsKernel_0053b0ed:
        FSTP dword ptr [esp + 0x84]
    minimapRoadsKernel_0053b0f4:
        FXCH st(5)
    minimapRoadsKernel_0053b0f6:
        FSTP dword ptr [esp + 0x88]
    minimapRoadsKernel_0053b0fd:
        FLD dword ptr [esp + 0xa4]
    minimapRoadsKernel_0053b104:
        FMUL st(4), st(0)
    minimapRoadsKernel_0053b106:
        FMUL st(2), st(0)
    minimapRoadsKernel_0053b108:
        FMULP st(3), st(0)
    minimapRoadsKernel_0053b10a:
        FXCH st(3)
    minimapRoadsKernel_0053b10c:
        FMUL dword ptr [minimapLiteral_008fc6f0]
    minimapRoadsKernel_0053b112:
        FXCH st(1)
    minimapRoadsKernel_0053b114:
        FMUL dword ptr [minimapLiteral_008fc6f0]
    minimapRoadsKernel_0053b11a:
        FXCH st(3)
    minimapRoadsKernel_0053b11c:
        FADDP st(1), st(0)
    minimapRoadsKernel_0053b11e:
        FXCH st(1)
    minimapRoadsKernel_0053b120:
        FMUL dword ptr [minimapLiteral_008fc6f0]
    minimapRoadsKernel_0053b126:
        FADDP st(3), st(0)
    minimapRoadsKernel_0053b128:
        FST dword ptr [esp + 0x48]
    minimapRoadsKernel_0053b12c:
        FXCH st(1)
    minimapRoadsKernel_0053b12e:
        FADD dword ptr [esp + 0xd0]
    minimapRoadsKernel_0053b135:
        FST dword ptr [esp + 0x44]
    minimapRoadsKernel_0053b139:
        FXCH st(2)
    minimapRoadsKernel_0053b13b:
        FST dword ptr [esp + 0x4c]
    minimapRoadsKernel_0053b13f:
        FXCH st(1)
    minimapRoadsKernel_0053b141:
        FSTP dword ptr [esp + 0x8c]
    minimapRoadsKernel_0053b148:
        FXCH st(1)
    minimapRoadsKernel_0053b14a:
        FSTP dword ptr [esp + 0x90]
    minimapRoadsKernel_0053b151:
        FSTP dword ptr [esp + 0x94]
    minimapRoadsKernel_0053b158:
        FLD dword ptr [esp + 0x98]
    minimapRoadsKernel_0053b15f:
        FLD dword ptr [esp + 0x3c]
    minimapRoadsKernel_0053b163:
        FLD st(0)
    minimapRoadsKernel_0053b165:
        FMUL st(0), st(2)
    minimapRoadsKernel_0053b167:
        FLD dword ptr [esp + 0x38]
    minimapRoadsKernel_0053b16b:
        FLD st(0)
    minimapRoadsKernel_0053b16d:
        FMUL st(0), st(4)
    minimapRoadsKernel_0053b16f:
        FLD dword ptr [esp + 0x40]
    minimapRoadsKernel_0053b173:
        FMUL st(5), st(0)
    minimapRoadsKernel_0053b175:
        FXCH st(3)
    minimapRoadsKernel_0053b177:
        FMUL dword ptr [minimapLiteral_008fc6f0]
    minimapRoadsKernel_0053b17d:
        FXCH st(1)
    minimapRoadsKernel_0053b17f:
        FMUL dword ptr [minimapLiteral_008fc6f0]
    minimapRoadsKernel_0053b185:
        FXCH st(5)
    minimapRoadsKernel_0053b187:
        FMUL dword ptr [minimapLiteral_008fc6f0]
    minimapRoadsKernel_0053b18d:
        FLD dword ptr [esp + 0xc0]
    minimapRoadsKernel_0053b194:
        FADD st(2), st(0)
    minimapRoadsKernel_0053b196:
        FXCH st(2)
    minimapRoadsKernel_0053b198:
        FST dword ptr [esp + 0x10]
    minimapRoadsKernel_0053b19c:
        FXCH st(6)
    minimapRoadsKernel_0053b19e:
        FADD dword ptr [esp + 0xc4]
    minimapRoadsKernel_0053b1a5:
        FST dword ptr [esp + 0xc]
    minimapRoadsKernel_0053b1a9:
        FLD dword ptr [esp + 0xc8]
    minimapRoadsKernel_0053b1b0:
        FADD st(2), st(0)
    minimapRoadsKernel_0053b1b2:
        FXCH st(7)
    minimapRoadsKernel_0053b1b4:
        FSTP dword ptr [esp + 0x68]
    minimapRoadsKernel_0053b1b8:
        FSTP dword ptr [esp + 0x6c]
    minimapRoadsKernel_0053b1bc:
        FST dword ptr [esp + 0x70]
    minimapRoadsKernel_0053b1c0:
        FLD dword ptr [esp + 0x9c]
    minimapRoadsKernel_0053b1c7:
        FMUL st(5), st(0)
    minimapRoadsKernel_0053b1c9:
        FMUL st(3), st(0)
    minimapRoadsKernel_0053b1cb:
        FMULP st(4), st(0)
    minimapRoadsKernel_0053b1cd:
        FXCH st(4)
    minimapRoadsKernel_0053b1cf:
        FMUL dword ptr [minimapLiteral_008fc6f0]
    minimapRoadsKernel_0053b1d5:
        FADD st(0), st(1)
    minimapRoadsKernel_0053b1d7:
        FXCH st(2)
    minimapRoadsKernel_0053b1d9:
        FMUL dword ptr [minimapLiteral_008fc6f0]
    minimapRoadsKernel_0053b1df:
        FXCH st(3)
    minimapRoadsKernel_0053b1e1:
        FMUL dword ptr [minimapLiteral_008fc6f0]
    minimapRoadsKernel_0053b1e7:
        FXCH st(2)
    minimapRoadsKernel_0053b1e9:
        FST dword ptr [esp + 0x3c]
    minimapRoadsKernel_0053b1ed:
        FXCH st(2)
    minimapRoadsKernel_0053b1ef:
        FADD st(0), st(5)
    minimapRoadsKernel_0053b1f1:
        FLD dword ptr [esp + 0xc4]
    minimapRoadsKernel_0053b1f8:
        FADD st(4), st(0)
    minimapRoadsKernel_0053b1fa:
        FXCH st(4)
    minimapRoadsKernel_0053b1fc:
        FST dword ptr [esp + 0x38]
    minimapRoadsKernel_0053b200:
        FXCH st(1)
    minimapRoadsKernel_0053b202:
        FST dword ptr [esp + 0x40]
    minimapRoadsKernel_0053b206:
        FXCH st(3)
    minimapRoadsKernel_0053b208:
        FSTP dword ptr [esp + 0x74]
    minimapRoadsKernel_0053b20c:
        FSTP dword ptr [esp + 0x78]
    minimapRoadsKernel_0053b210:
        FXCH st(1)
    minimapRoadsKernel_0053b212:
        FSTP dword ptr [esp + 0x7c]
    minimapRoadsKernel_0053b216:
        FLD dword ptr [esp + 0xcc]
    minimapRoadsKernel_0053b21d:
        FSUBRP st(1), st(0)
    minimapRoadsKernel_0053b21f:
        FMUL st(0), st(0)
    minimapRoadsKernel_0053b221:
        FLD dword ptr [esp + 0xd0]
    minimapRoadsKernel_0053b228:
        FSUBRP st(2), st(0)
    minimapRoadsKernel_0053b22a:
        FXCH st(1)
    minimapRoadsKernel_0053b22c:
        FMUL st(0), st(0)
    minimapRoadsKernel_0053b22e:
        FLD dword ptr [esp + 0xd4]
    minimapRoadsKernel_0053b235:
        FSUBRP st(4), st(0)
    minimapRoadsKernel_0053b237:
        FADDP st(1), st(0)
    minimapRoadsKernel_0053b239:
        FXCH st(2)
    minimapRoadsKernel_0053b23b:
        FMUL st(0), st(0)
    minimapRoadsKernel_0053b23d:
        FADDP st(2), st(0)
    minimapRoadsKernel_0053b23f:
        FXCH st(1)
    minimapRoadsKernel_0053b241:
        FCOMP dword ptr [minimapLiteral_008fc6f4]
    minimapRoadsKernel_0053b247:
        FNSTSW ax
    minimapRoadsKernel_0053b249:
        SAHF
    minimapRoadsKernel_0053b24a:
        JAE minimapRoadsKernel_0053b31d
    minimapRoadsKernel_0053b250:
        FLD dword ptr [esp + 0x34]
    minimapRoadsKernel_0053b254:
        FMUL dword ptr [esp + 0x28]
    minimapRoadsKernel_0053b258:
        FLD dword ptr [esp + 0x24]
    minimapRoadsKernel_0053b25c:
        FMUL dword ptr [esp + 0x20]
    minimapRoadsKernel_0053b260:
        FADDP st(1), st(0)
    minimapRoadsKernel_0053b262:
        FLD dword ptr [esp + 0x30]
    minimapRoadsKernel_0053b266:
        FMUL dword ptr [esp + 0x2c]
    minimapRoadsKernel_0053b26a:
        FADDP st(1), st(0)
    minimapRoadsKernel_0053b26c:
        FCOMP dword ptr [minimapLiteral_008fc6ec]
    minimapRoadsKernel_0053b272:
        FNSTSW ax
    minimapRoadsKernel_0053b274:
        SAHF
    minimapRoadsKernel_0053b275:
        JBE minimapRoadsKernel_0053b31d
    minimapRoadsKernel_0053b27b:
        FLD dword ptr [esp + 0x18]
    minimapRoadsKernel_0053b27f:
        LEA edx, [esp + 0x5c]
    minimapRoadsKernel_0053b283:
        LEA eax, [esp + 0x50]
    minimapRoadsKernel_0053b287:
        FADD dword ptr [esp + 0x10]
    minimapRoadsKernel_0053b28b:
        MOV ecx, ebx
    minimapRoadsKernel_0053b28d:
        FLD dword ptr [esp + 0x1c]
    minimapRoadsKernel_0053b291:
        FADD dword ptr [esp + 0xc]
    minimapRoadsKernel_0053b295:
        FLD dword ptr [esp + 0x14]
    minimapRoadsKernel_0053b299:
        FADDP st(3), st(0)
    minimapRoadsKernel_0053b29b:
        FXCH st(1)
    minimapRoadsKernel_0053b29d:
        FMUL dword ptr [minimapLiteral_008fc6f8]
    minimapRoadsKernel_0053b2a3:
        FXCH st(1)
    minimapRoadsKernel_0053b2a5:
        FMUL dword ptr [minimapLiteral_008fc6f8]
    minimapRoadsKernel_0053b2ab:
        FXCH st(2)
    minimapRoadsKernel_0053b2ad:
        FMUL dword ptr [minimapLiteral_008fc6f8]
    minimapRoadsKernel_0053b2b3:
        FXCH st(1)
    minimapRoadsKernel_0053b2b5:
        FSTP dword ptr [esp + 0x5c]
    minimapRoadsKernel_0053b2b9:
        FXCH st(1)
    minimapRoadsKernel_0053b2bb:
        FSTP dword ptr [esp + 0x60]
    minimapRoadsKernel_0053b2bf:
        FSTP dword ptr [esp + 0x64]
    minimapRoadsKernel_0053b2c3:
        FLD dword ptr [esp + 0x48]
    minimapRoadsKernel_0053b2c7:
        FADD dword ptr [esp + 0x3c]
    minimapRoadsKernel_0053b2cb:
        FLD dword ptr [esp + 0x44]
    minimapRoadsKernel_0053b2cf:
        FADD dword ptr [esp + 0x38]
    minimapRoadsKernel_0053b2d3:
        FLD dword ptr [esp + 0x4c]
    minimapRoadsKernel_0053b2d7:
        FADD dword ptr [esp + 0x40]
    minimapRoadsKernel_0053b2db:
        FXCH st(2)
    minimapRoadsKernel_0053b2dd:
        FMUL dword ptr [minimapLiteral_008fc6f8]
    minimapRoadsKernel_0053b2e3:
        FXCH st(1)
    minimapRoadsKernel_0053b2e5:
        FMUL dword ptr [minimapLiteral_008fc6f8]
    minimapRoadsKernel_0053b2eb:
        FXCH st(2)
    minimapRoadsKernel_0053b2ed:
        FMUL dword ptr [minimapLiteral_008fc6f8]
    minimapRoadsKernel_0053b2f3:
        FXCH st(1)
    minimapRoadsKernel_0053b2f5:
        FSTP dword ptr [esp + 0x50]
    minimapRoadsKernel_0053b2f9:
        FXCH st(1)
    minimapRoadsKernel_0053b2fb:
        FSTP dword ptr [esp + 0x54]
    minimapRoadsKernel_0053b2ff:
        FSTP dword ptr [esp + 0x58]
    minimapRoadsKernel_0053b303:
        PUSH 4
    minimapRoadsKernel_0053b305:
        PUSH dword ptr [esp + 0xe0]
    minimapRoadsKernel_0053b30c:
        PUSH eax
    minimapRoadsKernel_0053b30d:
        PUSH edx
    minimapRoadsKernel_0053b30e:
        MOV esi, dword ptr [esp + 0x118]
    minimapRoadsKernel_0053b315:
        PUSH esi
    minimapRoadsKernel_0053b316:
        CALL minimapRoadSegmentKernel
    minimapRoadsKernel_0053b31b:
        JMP minimapRoadsKernel_0053b389
    minimapRoadsKernel_0053b31d:
        FSTP st(0)
    minimapRoadsKernel_0053b31f:
        LEA edx, [esp + 0x80]
    minimapRoadsKernel_0053b326:
        MOV ecx, ebx
    minimapRoadsKernel_0053b328:
        PUSH 4
    minimapRoadsKernel_0053b32a:
        PUSH dword ptr [esp + 0xe0]
    minimapRoadsKernel_0053b331:
        LEA eax, [esp + 0x94]
    minimapRoadsKernel_0053b338:
        PUSH eax
    minimapRoadsKernel_0053b339:
        PUSH edx
    minimapRoadsKernel_0053b33a:
        MOV esi, dword ptr [esp + 0x118]
    minimapRoadsKernel_0053b341:
        PUSH esi
    minimapRoadsKernel_0053b342:
        CALL minimapRoadSegmentKernel
    minimapRoadsKernel_0053b347:
        XOR eax, eax
    minimapRoadsKernel_0053b349:
        LEA esi, [esp + 0x68]
    minimapRoadsKernel_0053b34d:
        MOV ecx, ebx
    minimapRoadsKernel_0053b34f:
        MOV byte ptr [esp + 0xd8], al
    minimapRoadsKernel_0053b356:
        MOV byte ptr [esp + 0xd9], al
    minimapRoadsKernel_0053b35d:
        MOV byte ptr [esp + 0xda], 0xc8
    minimapRoadsKernel_0053b365:
        MOV byte ptr [esp + 0xdb], 0xff
    minimapRoadsKernel_0053b36d:
        PUSH 4
    minimapRoadsKernel_0053b36f:
        PUSH dword ptr [esp + 0xdc]
    minimapRoadsKernel_0053b376:
        LEA edx, [esp + 0x7c]
    minimapRoadsKernel_0053b37a:
        PUSH edx
    minimapRoadsKernel_0053b37b:
        PUSH esi
    minimapRoadsKernel_0053b37c:
        MOV eax, dword ptr [esp + 0x118]
    minimapRoadsKernel_0053b383:
        PUSH eax
    minimapRoadsKernel_0053b384:
        CALL minimapRoadSegmentKernel
    minimapRoadsKernel_0053b389:
        ADD esp, 0xfc
    minimapRoadsKernel_0053b38f:
        POP ebx
    minimapRoadsKernel_0053b390:
        POP esi
    minimapRoadsKernel_0053b391:
        RET 4
    minimapRoadsKernel_0053b394:
        FSTP st(0)
    minimapRoadsKernel_0053b396:
        FSTP st(0)
    minimapRoadsKernel_0053b398:
        FLD dword ptr [minimapLiteral_008fc6ec]
    minimapRoadsKernel_0053b39e:
        FSTP dword ptr [esp + 0x38]
    minimapRoadsKernel_0053b3a2:
        FLD dword ptr [minimapLiteral_008fc6ec]
    minimapRoadsKernel_0053b3a8:
        FSTP dword ptr [esp + 0x40]
    minimapRoadsKernel_0053b3ac:
        JMP minimapRoadsKernel_0053b06d
    minimapRoadsKernel_0053b3b1:
        FSTP st(0)
    minimapRoadsKernel_0053b3b3:
        FLD dword ptr [minimapLiteral_008fc6ec]
    minimapRoadsKernel_0053b3b9:
        FSTP dword ptr [esp + 0x28]
    minimapRoadsKernel_0053b3bd:
        FLD dword ptr [minimapLiteral_008fc6ec]
    minimapRoadsKernel_0053b3c3:
        FSTP dword ptr [esp + 0x20]
    minimapRoadsKernel_0053b3c7:
        FLD dword ptr [minimapLiteral_008fc6ec]
    minimapRoadsKernel_0053b3cd:
        FSTP dword ptr [esp + 0x2c]
    minimapRoadsKernel_0053b3d1:
        JMP minimapRoadsKernel_0053b002
    minimapRoadsKernel_0053b3d6:
        FSTP st(0)
    minimapRoadsKernel_0053b3d8:
        FLD dword ptr [minimapLiteral_008fc6ec]
    minimapRoadsKernel_0053b3de:
        FSTP dword ptr [esp + 0x48]
    minimapRoadsKernel_0053b3e2:
        FLD dword ptr [minimapLiteral_008fc6ec]
    minimapRoadsKernel_0053b3e8:
        FSTP dword ptr [esp + 0x44]
    minimapRoadsKernel_0053b3ec:
        FLD dword ptr [minimapLiteral_008fc6ec]
    minimapRoadsKernel_0053b3f2:
        FSTP dword ptr [esp + 0x4c]
    minimapRoadsKernel_0053b3f6:
        JMP minimapRoadsKernel_0053af5c
    minimapRoadsKernel_0053b3fb:
        FSTP st(1)
    minimapRoadsKernel_0053b3fd:
        FLD dword ptr [minimapLiteral_008fc6ec]
    minimapRoadsKernel_0053b403:
        FSTP dword ptr [esp + 0x34]
    minimapRoadsKernel_0053b407:
        FLD dword ptr [minimapLiteral_008fc6ec]
    minimapRoadsKernel_0053b40d:
        FSTP dword ptr [esp + 0x24]
    minimapRoadsKernel_0053b411:
        FLD dword ptr [minimapLiteral_008fc6ec]
    minimapRoadsKernel_0053b417:
        FSTP dword ptr [esp + 0x30]
    minimapRoadsKernel_0053b41b:
        JMP minimapRoadsKernel_0053aef3
    }
}
__declspec(naked) void __fastcall minimapRoadSegmentKernel(NativeMinimapRecord*,void*,NativeMinimapMetrics*,const NativeScoreVector*,const NativeScoreVector*,std::uint32_t,std::int32_t) { //0053b420
    __asm {
    minimapRoadSegmentKernel_0053b420:
        PUSH ebp
    minimapRoadSegmentKernel_0053b421:
        MOV ebp, esp
    minimapRoadSegmentKernel_0053b423:
        AND esp, 0xfffffff8
    minimapRoadSegmentKernel_0053b426:
        PUSH edi
    minimapRoadSegmentKernel_0053b427:
        PUSH esi
    minimapRoadSegmentKernel_0053b428:
        PUSH ebx
    minimapRoadSegmentKernel_0053b429:
        SUB esp, 0xa4
    minimapRoadSegmentKernel_0053b42f:
        MOV dword ptr [esp + 0x20], ecx
    minimapRoadSegmentKernel_0053b433:
        MOV edi, dword ptr [ebp + 8]
    minimapRoadSegmentKernel_0053b436:
        MOV esi, dword ptr [ebp + 0xc]
    minimapRoadSegmentKernel_0053b439:
        MOV ebx, dword ptr [ebp + 0x10]
    minimapRoadSegmentKernel_0053b43c:
        MOV eax, dword ptr [ebp + 0x18]
    minimapRoadSegmentKernel_0053b43f:
        MOV dword ptr [esp + 0x18], eax
    minimapRoadSegmentKernel_0053b443:
        CALL SelectedGameHudVehicle
    minimapRoadSegmentKernel_0053b448:
        MOV edx, dword ptr [esp + 0x20]
    minimapRoadSegmentKernel_0053b44c:
        MOVZX ecx, byte ptr [edx + 0x21d]
    minimapRoadSegmentKernel_0053b453:
        TEST ecx, ecx
    minimapRoadSegmentKernel_0053b455:
        JNE minimapRoadSegmentKernel_0053b7f4
    minimapRoadSegmentKernel_0053b45b:
        TEST eax, eax
    minimapRoadSegmentKernel_0053b45d:
        JE minimapRoadSegmentKernel_0053b8ce
    minimapRoadSegmentKernel_0053b463:
        MOV eax, dword ptr [esi]
    minimapRoadSegmentKernel_0053b465:
        MOV dword ptr [esp + 0x60], eax
    minimapRoadSegmentKernel_0053b469:
        MOV edx, dword ptr [esi + 4]
    minimapRoadSegmentKernel_0053b46c:
        MOV dword ptr [esp + 0x64], edx
    minimapRoadSegmentKernel_0053b470:
        MOV ecx, dword ptr [esi + 8]
    minimapRoadSegmentKernel_0053b473:
        MOV dword ptr [esp + 0x68], ecx
    minimapRoadSegmentKernel_0053b477:
        MOV esi, dword ptr [ebx]
    minimapRoadSegmentKernel_0053b479:
        MOV dword ptr [esp + 0x6c], esi
    minimapRoadSegmentKernel_0053b47d:
        MOV eax, dword ptr [ebx + 4]
    minimapRoadSegmentKernel_0053b480:
        XOR esi, esi
    minimapRoadSegmentKernel_0053b482:
        MOV dword ptr [esp + 0x70], eax
    minimapRoadSegmentKernel_0053b486:
        MOV ebx, dword ptr [ebx + 8]
    minimapRoadSegmentKernel_0053b489:
        MOV dword ptr [esp + 0x74], ebx
    minimapRoadSegmentKernel_0053b48d:
        XOR ebx, ebx
    minimapRoadSegmentKernel_0053b48f:
        LEA ecx, [esp + 0x90]
    minimapRoadSegmentKernel_0053b496:
        LEA eax, [esp + 0x60]
    minimapRoadSegmentKernel_0053b49a:
        LEA edx, [eax + ebx]
    minimapRoadSegmentKernel_0053b49d:
        PUSH edx
    minimapRoadSegmentKernel_0053b49e:
        PUSH edi
    minimapRoadSegmentKernel_0053b49f:
        PUSH ecx
    minimapRoadSegmentKernel_0053b4a0:
        MOV ecx, dword ptr [esp + 0x2c]
    minimapRoadSegmentKernel_0053b4a4:
        CALL minimapProjectKernel
    minimapRoadSegmentKernel_0053b4a9:
        FLD dword ptr [esp + 0x90]
    minimapRoadSegmentKernel_0053b4b0:
        ADD ebx, 0xc
    minimapRoadSegmentKernel_0053b4b3:
        FMUL dword ptr [edi + 0x24]
    minimapRoadSegmentKernel_0053b4b6:
        FST dword ptr [esp + 0x90]
    minimapRoadSegmentKernel_0053b4bd:
        FLD dword ptr [esp + 0x94]
    minimapRoadSegmentKernel_0053b4c4:
        FMUL dword ptr [edi + 0x28]
    minimapRoadSegmentKernel_0053b4c7:
        FST dword ptr [esp + 0x94]
    minimapRoadSegmentKernel_0053b4ce:
        FLD dword ptr [edi + 0x1c]
    minimapRoadSegmentKernel_0053b4d1:
        FADDP st(2), st(0)
    minimapRoadSegmentKernel_0053b4d3:
        FLD dword ptr [edi + 0x20]
    minimapRoadSegmentKernel_0053b4d6:
        FADDP st(1), st(0)
    minimapRoadSegmentKernel_0053b4d8:
        FXCH st(1)
    minimapRoadSegmentKernel_0053b4da:
        FSTP dword ptr [esp + 0x88]
    minimapRoadSegmentKernel_0053b4e1:
        FSTP dword ptr [esp + 0x8c]
    minimapRoadSegmentKernel_0053b4e8:
        MOV eax, dword ptr [esp + 0x88]
    minimapRoadSegmentKernel_0053b4ef:
        MOV edx, dword ptr [esp + 0x8c]
    minimapRoadSegmentKernel_0053b4f6:
        MOV dword ptr [esp + esi*8 + 0x78], eax
    minimapRoadSegmentKernel_0053b4fa:
        MOV dword ptr [esp + esi*8 + 0x7c], edx
    minimapRoadSegmentKernel_0053b4fe:
        INC esi
    minimapRoadSegmentKernel_0053b4ff:
        CMP esi, 2
    minimapRoadSegmentKernel_0053b502:
        JL minimapRoadSegmentKernel_0053b48f
    minimapRoadSegmentKernel_0053b504:
        FLD dword ptr [esp + 0x78]
    minimapRoadSegmentKernel_0053b508:
        FLD st(0)
    minimapRoadSegmentKernel_0053b50a:
        FLD dword ptr [esp + 0x80]
    minimapRoadSegmentKernel_0053b511:
        FSUB st(1), st(0)
    minimapRoadSegmentKernel_0053b513:
        FLD st(1)
    minimapRoadSegmentKernel_0053b515:
        FLD dword ptr [esp + 0x84]
    minimapRoadSegmentKernel_0053b51c:
        FXCH st(1)
    minimapRoadSegmentKernel_0053b51e:
        FMUL st(0), st(0)
    minimapRoadSegmentKernel_0053b520:
        FLD dword ptr [esp + 0x7c]
    minimapRoadSegmentKernel_0053b524:
        FLD st(0)
    minimapRoadSegmentKernel_0053b526:
        FSUB st(0), st(3)
    minimapRoadSegmentKernel_0053b528:
        FLD st(0)
    minimapRoadSegmentKernel_0053b52a:
        FMUL st(0), st(0)
    minimapRoadSegmentKernel_0053b52c:
        FADDP st(3), st(0)
    minimapRoadSegmentKernel_0053b52e:
        FXCH st(2)
    minimapRoadSegmentKernel_0053b530:
        FCOM dword ptr [minimapLiteral_008fc6fc]
    minimapRoadSegmentKernel_0053b536:
        FNSTSW ax
    minimapRoadSegmentKernel_0053b538:
        SAHF
    minimapRoadSegmentKernel_0053b539:
        JA minimapRoadSegmentKernel_0053b558
    minimapRoadSegmentKernel_0053b53b:
        FSTP st(5)
    minimapRoadSegmentKernel_0053b53d:
        FSTP st(1)
    minimapRoadSegmentKernel_0053b53f:
        FSTP st(4)
    minimapRoadSegmentKernel_0053b541:
        FSTP st(3)
    minimapRoadSegmentKernel_0053b543:
        FSTP st(2)
    minimapRoadSegmentKernel_0053b545:
        FSTP st(1)
    minimapRoadSegmentKernel_0053b547:
        FSTP st(0)
    minimapRoadSegmentKernel_0053b549:
        ADD esp, 0xa4
    minimapRoadSegmentKernel_0053b54f:
        POP ebx
    minimapRoadSegmentKernel_0053b550:
        POP esi
    minimapRoadSegmentKernel_0053b551:
        POP edi
    minimapRoadSegmentKernel_0053b552:
        MOV esp, ebp
    minimapRoadSegmentKernel_0053b554:
        POP ebp
    minimapRoadSegmentKernel_0053b555:
        RET 0x14
    minimapRoadSegmentKernel_0053b558:
        FSQRT
    minimapRoadSegmentKernel_0053b55a:
        FCOM dword ptr [minimapLiteral_008fc700]
    minimapRoadSegmentKernel_0053b560:
        FNSTSW ax
    minimapRoadSegmentKernel_0053b562:
        SAHF
    minimapRoadSegmentKernel_0053b563:
        JE minimapRoadSegmentKernel_0053b8dd
    minimapRoadSegmentKernel_0053b569:
        FDIV st(5), st(0)
    minimapRoadSegmentKernel_0053b56b:
        FDIVP st(2), st(0)
    minimapRoadSegmentKernel_0053b56d:
        FXCH st(2)
    minimapRoadSegmentKernel_0053b56f:
        FSTP dword ptr [esp + 0x28]
    minimapRoadSegmentKernel_0053b573:
        FLD st(4)
    minimapRoadSegmentKernel_0053b575:
        FLD st(2)
    minimapRoadSegmentKernel_0053b577:
        FXCH st(4)
    minimapRoadSegmentKernel_0053b579:
        FSTP dword ptr [esp + 0x2c]
    minimapRoadSegmentKernel_0053b57d:
        FLD st(4)
    minimapRoadSegmentKernel_0053b57f:
        FLD dword ptr [edi + 0x1c]
    minimapRoadSegmentKernel_0053b582:
        FSUB st(2), st(0)
    minimapRoadSegmentKernel_0053b584:
        FXCH st(1)
    minimapRoadSegmentKernel_0053b586:
        FMUL st(0), st(2)
    minimapRoadSegmentKernel_0053b588:
        FXCH st(2)
    minimapRoadSegmentKernel_0053b58a:
        FSTP dword ptr [esp + 0x1c]
    minimapRoadSegmentKernel_0053b58e:
        FLD st(2)
    minimapRoadSegmentKernel_0053b590:
        FXCH st(5)
    minimapRoadSegmentKernel_0053b592:
        FSUB dword ptr [edi + 0x20]
    minimapRoadSegmentKernel_0053b595:
        FMUL st(5), st(0)
    minimapRoadSegmentKernel_0053b597:
        FXCH st(5)
    minimapRoadSegmentKernel_0053b599:
        FADDP st(2), st(0)
    minimapRoadSegmentKernel_0053b59b:
        FXCH st(4)
    minimapRoadSegmentKernel_0053b59d:
        FSTP dword ptr [esp + 0x14]
    minimapRoadSegmentKernel_0053b5a1:
        FLD st(4)
    minimapRoadSegmentKernel_0053b5a3:
        FMUL st(0), st(1)
    minimapRoadSegmentKernel_0053b5a5:
        FXCH st(1)
    minimapRoadSegmentKernel_0053b5a7:
        FMUL st(0), st(2)
    minimapRoadSegmentKernel_0053b5a9:
        FXCH st(1)
    minimapRoadSegmentKernel_0053b5ab:
        FSUBP st(6), st(0)
    minimapRoadSegmentKernel_0053b5ad:
        FSUBP st(2), st(0)
    minimapRoadSegmentKernel_0053b5af:
        FXCH st(2)
    minimapRoadSegmentKernel_0053b5b1:
        FSUBP st(4), st(0)
    minimapRoadSegmentKernel_0053b5b3:
        FLD st(3)
    minimapRoadSegmentKernel_0053b5b5:
        FMUL st(0), st(0)
    minimapRoadSegmentKernel_0053b5b7:
        FXCH st(1)
    minimapRoadSegmentKernel_0053b5b9:
        FSUB dword ptr [edi + 0x20]
    minimapRoadSegmentKernel_0053b5bc:
        FLD st(0)
    minimapRoadSegmentKernel_0053b5be:
        FMUL st(0), st(0)
    minimapRoadSegmentKernel_0053b5c0:
        FADDP st(2), st(0)
    minimapRoadSegmentKernel_0053b5c2:
        FXCH st(1)
    minimapRoadSegmentKernel_0053b5c4:
        FST dword ptr [esp + 0x10]
    minimapRoadSegmentKernel_0053b5c8:
        FLD dword ptr [edi + 0x24]
    minimapRoadSegmentKernel_0053b5cb:
        FMUL st(0), st(0)
    minimapRoadSegmentKernel_0053b5cd:
        FXCH st(1)
    minimapRoadSegmentKernel_0053b5cf:
        FCOMP st(1)
    minimapRoadSegmentKernel_0053b5d1:
        FNSTSW ax
    minimapRoadSegmentKernel_0053b5d3:
        FSTP dword ptr [esp + 0x24]
    minimapRoadSegmentKernel_0053b5d7:
        SAHF
    minimapRoadSegmentKernel_0053b5d8:
        FLD dword ptr [esp + 0x2c]
    minimapRoadSegmentKernel_0053b5dc:
        FLD dword ptr [esp + 0x28]
    minimapRoadSegmentKernel_0053b5e0:
        JB minimapRoadSegmentKernel_0053b5fd
    minimapRoadSegmentKernel_0053b5e2:
        FSTP st(4)
    minimapRoadSegmentKernel_0053b5e4:
        FSTP st(2)
    minimapRoadSegmentKernel_0053b5e6:
        FSTP st(3)
    minimapRoadSegmentKernel_0053b5e8:
        FSTP st(2)
    minimapRoadSegmentKernel_0053b5ea:
        FSTP st(0)
    minimapRoadSegmentKernel_0053b5ec:
        FSTP st(0)
    minimapRoadSegmentKernel_0053b5ee:
        ADD esp, 0xa4
    minimapRoadSegmentKernel_0053b5f4:
        POP ebx
    minimapRoadSegmentKernel_0053b5f5:
        POP esi
    minimapRoadSegmentKernel_0053b5f6:
        POP edi
    minimapRoadSegmentKernel_0053b5f7:
        MOV esp, ebp
    minimapRoadSegmentKernel_0053b5f9:
        POP ebp
    minimapRoadSegmentKernel_0053b5fa:
        RET 0x14
    minimapRoadSegmentKernel_0053b5fd:
        FLD dword ptr [esp + 0x1c]
    minimapRoadSegmentKernel_0053b601:
        FMUL st(0), st(0)
    minimapRoadSegmentKernel_0053b603:
        FLD dword ptr [esp + 0x14]
    minimapRoadSegmentKernel_0053b607:
        FMUL st(0), st(0)
    minimapRoadSegmentKernel_0053b609:
        FADDP st(1), st(0)
    minimapRoadSegmentKernel_0053b60b:
        FST dword ptr [esp + 0x1c]
    minimapRoadSegmentKernel_0053b60f:
        FSTP dword ptr [esp + 0x48]
    minimapRoadSegmentKernel_0053b613:
        FXCH st(1)
    minimapRoadSegmentKernel_0053b615:
        FSUB dword ptr [edi + 0x1c]
    minimapRoadSegmentKernel_0053b618:
        FMUL st(0), st(0)
    minimapRoadSegmentKernel_0053b61a:
        FXCH st(1)
    minimapRoadSegmentKernel_0053b61c:
        FSUB dword ptr [edi + 0x20]
    minimapRoadSegmentKernel_0053b61f:
        FMUL st(0), st(0)
    minimapRoadSegmentKernel_0053b621:
        FADDP st(1), st(0)
    minimapRoadSegmentKernel_0053b623:
        FST dword ptr [esp + 0x4c]
    minimapRoadSegmentKernel_0053b627:
        FLD dword ptr [edi + 0x1c]
    minimapRoadSegmentKernel_0053b62a:
        FADD st(0), st(5)
    minimapRoadSegmentKernel_0053b62c:
        FLD dword ptr [edi + 0x20]
    minimapRoadSegmentKernel_0053b62f:
        FADD st(0), st(3)
    minimapRoadSegmentKernel_0053b631:
        FXCH st(1)
    minimapRoadSegmentKernel_0053b633:
        FSUBR dword ptr [esp + 0x78]
    minimapRoadSegmentKernel_0053b637:
        FXCH st(1)
    minimapRoadSegmentKernel_0053b639:
        FSUBR dword ptr [esp + 0x7c]
    minimapRoadSegmentKernel_0053b63d:
        FXCH st(1)
    minimapRoadSegmentKernel_0053b63f:
        FMUL st(0), st(5)
    minimapRoadSegmentKernel_0053b641:
        FXCH st(1)
    minimapRoadSegmentKernel_0053b643:
        FMUL st(0), st(4)
    minimapRoadSegmentKernel_0053b645:
        FADDP st(1), st(0)
    minimapRoadSegmentKernel_0053b647:
        FCOMP dword ptr [minimapLiteral_008fc700]
    minimapRoadSegmentKernel_0053b64d:
        FNSTSW ax
    minimapRoadSegmentKernel_0053b64f:
        SAHF
    minimapRoadSegmentKernel_0053b650:
        JBE minimapRoadSegmentKernel_0053b659
    minimapRoadSegmentKernel_0053b652:
        MOV eax, 1
    minimapRoadSegmentKernel_0053b657:
        JMP minimapRoadSegmentKernel_0053b65e
    minimapRoadSegmentKernel_0053b659:
        MOV eax, 0xffffffff
    minimapRoadSegmentKernel_0053b65e:
        MOV dword ptr [esp], eax
    minimapRoadSegmentKernel_0053b661:
        FILD dword ptr [esp]
    minimapRoadSegmentKernel_0053b664:
        FST dword ptr [esp + 0x14]
    minimapRoadSegmentKernel_0053b668:
        FSTP dword ptr [esp + 0x40]
    minimapRoadSegmentKernel_0053b66c:
        FLD dword ptr [edi + 0x1c]
    minimapRoadSegmentKernel_0053b66f:
        FADD st(0), st(5)
    minimapRoadSegmentKernel_0053b671:
        FLD dword ptr [edi + 0x20]
    minimapRoadSegmentKernel_0053b674:
        FADD st(0), st(3)
    minimapRoadSegmentKernel_0053b676:
        FXCH st(1)
    minimapRoadSegmentKernel_0053b678:
        FSUBR dword ptr [esp + 0x80]
    minimapRoadSegmentKernel_0053b67f:
        FMUL st(0), st(5)
    minimapRoadSegmentKernel_0053b681:
        FXCH st(1)
    minimapRoadSegmentKernel_0053b683:
        FSUBR dword ptr [esp + 0x84]
    minimapRoadSegmentKernel_0053b68a:
        FMUL st(0), st(4)
    minimapRoadSegmentKernel_0053b68c:
        FADDP st(1), st(0)
    minimapRoadSegmentKernel_0053b68e:
        FCOMP dword ptr [minimapLiteral_008fc700]
    minimapRoadSegmentKernel_0053b694:
        FNSTSW ax
    minimapRoadSegmentKernel_0053b696:
        SAHF
    minimapRoadSegmentKernel_0053b697:
        JBE minimapRoadSegmentKernel_0053b6a0
    minimapRoadSegmentKernel_0053b699:
        MOV eax, 1
    minimapRoadSegmentKernel_0053b69e:
        JMP minimapRoadSegmentKernel_0053b6a5
    minimapRoadSegmentKernel_0053b6a0:
        MOV eax, 0xffffffff
    minimapRoadSegmentKernel_0053b6a5:
        MOV dword ptr [esp + 8], eax
    minimapRoadSegmentKernel_0053b6a9:
        FILD dword ptr [esp + 8]
    minimapRoadSegmentKernel_0053b6ad:
        FSTP dword ptr [esp + 0x44]
    minimapRoadSegmentKernel_0053b6b1:
        FLD dword ptr [esp + 0x1c]
    minimapRoadSegmentKernel_0053b6b5:
        FCOMP dword ptr [esp + 0x24]
    minimapRoadSegmentKernel_0053b6b9:
        FNSTSW ax
    minimapRoadSegmentKernel_0053b6bb:
        SAHF
    minimapRoadSegmentKernel_0053b6bc:
        JAE minimapRoadSegmentKernel_0053b6c2
    minimapRoadSegmentKernel_0053b6be:
        FSTP st(0)
    minimapRoadSegmentKernel_0053b6c0:
        JMP minimapRoadSegmentKernel_0053b6dc
    minimapRoadSegmentKernel_0053b6c2:
        FCOMP dword ptr [esp + 0x24]
    minimapRoadSegmentKernel_0053b6c6:
        FNSTSW ax
    minimapRoadSegmentKernel_0053b6c8:
        SAHF
    minimapRoadSegmentKernel_0053b6c9:
        JB minimapRoadSegmentKernel_0053b6dc
    minimapRoadSegmentKernel_0053b6cb:
        FLD dword ptr [esp + 0x40]
    minimapRoadSegmentKernel_0053b6cf:
        FCOMP dword ptr [esp + 0x44]
    minimapRoadSegmentKernel_0053b6d3:
        FNSTSW ax
    minimapRoadSegmentKernel_0053b6d5:
        SAHF
    minimapRoadSegmentKernel_0053b6d6:
        JE minimapRoadSegmentKernel_0053b8f8
    minimapRoadSegmentKernel_0053b6dc:
        FLD dword ptr [esp + 0x24]
    minimapRoadSegmentKernel_0053b6e0:
        FCOMP dword ptr [esp + 0x48]
    minimapRoadSegmentKernel_0053b6e4:
        FNSTSW ax
    minimapRoadSegmentKernel_0053b6e6:
        SAHF
    minimapRoadSegmentKernel_0053b6e7:
        JAE minimapRoadSegmentKernel_0053b733
    minimapRoadSegmentKernel_0053b6e9:
        FST dword ptr [esp + 0x30]
    minimapRoadSegmentKernel_0053b6ed:
        FLD st(2)
    minimapRoadSegmentKernel_0053b6ef:
        FLD dword ptr [esp + 0x24]
    minimapRoadSegmentKernel_0053b6f3:
        FST dword ptr [esp + 0x24]
    minimapRoadSegmentKernel_0053b6f7:
        FSUB dword ptr [esp + 0x10]
    minimapRoadSegmentKernel_0053b6fb:
        FSQRT
    minimapRoadSegmentKernel_0053b6fd:
        FMUL st(1), st(0)
    minimapRoadSegmentKernel_0053b6ff:
        FMUL st(0), st(3)
    minimapRoadSegmentKernel_0053b701:
        FLD dword ptr [edi + 0x1c]
    minimapRoadSegmentKernel_0053b704:
        FADD st(0), st(6)
    minimapRoadSegmentKernel_0053b706:
        FLD dword ptr [edi + 0x20]
    minimapRoadSegmentKernel_0053b709:
        FADDP st(4), st(0)
    minimapRoadSegmentKernel_0053b70b:
        FLD dword ptr [esp + 0x14]
    minimapRoadSegmentKernel_0053b70f:
        FMUL st(3), st(0)
    minimapRoadSegmentKernel_0053b711:
        FMULP st(2), st(0)
    minimapRoadSegmentKernel_0053b713:
        FADDP st(2), st(0)
    minimapRoadSegmentKernel_0053b715:
        FADDP st(2), st(0)
    minimapRoadSegmentKernel_0053b717:
        FSTP dword ptr [esp + 0x38]
    minimapRoadSegmentKernel_0053b71b:
        MOV eax, dword ptr [esp + 0x38]
    minimapRoadSegmentKernel_0053b71f:
        FSTP dword ptr [esp + 0x3c]
    minimapRoadSegmentKernel_0053b723:
        MOV edx, dword ptr [esp + 0x3c]
    minimapRoadSegmentKernel_0053b727:
        MOV dword ptr [esp + 0x78], eax
    minimapRoadSegmentKernel_0053b72b:
        MOV dword ptr [esp + 0x7c], edx
    minimapRoadSegmentKernel_0053b72f:
        FLD dword ptr [esp + 0x30]
    minimapRoadSegmentKernel_0053b733:
        FLD dword ptr [esp + 0x24]
    minimapRoadSegmentKernel_0053b737:
        FCOMP dword ptr [esp + 0x4c]
    minimapRoadSegmentKernel_0053b73b:
        FNSTSW ax
    minimapRoadSegmentKernel_0053b73d:
        SAHF
    minimapRoadSegmentKernel_0053b73e:
        JAE minimapRoadSegmentKernel_0053b792
    minimapRoadSegmentKernel_0053b740:
        FLD dword ptr [esp + 0x24]
    minimapRoadSegmentKernel_0053b744:
        FSUB dword ptr [esp + 0x10]
    minimapRoadSegmentKernel_0053b748:
        FSQRT
    minimapRoadSegmentKernel_0053b74a:
        FMUL st(3), st(0)
    minimapRoadSegmentKernel_0053b74c:
        FMULP st(2), st(0)
    minimapRoadSegmentKernel_0053b74e:
        FXCH st(3)
    minimapRoadSegmentKernel_0053b750:
        FADD dword ptr [edi + 0x1c]
    minimapRoadSegmentKernel_0053b753:
        FXCH st(3)
    minimapRoadSegmentKernel_0053b755:
        FADD dword ptr [edi + 0x20]
    minimapRoadSegmentKernel_0053b758:
        FLD dword ptr [esp + 0x44]
    minimapRoadSegmentKernel_0053b75c:
        FMUL st(3), st(0)
    minimapRoadSegmentKernel_0053b75e:
        FMULP st(2), st(0)
    minimapRoadSegmentKernel_0053b760:
        FXCH st(2)
    minimapRoadSegmentKernel_0053b762:
        FADD st(3), st(0)
    minimapRoadSegmentKernel_0053b764:
        FXCH st(1)
    minimapRoadSegmentKernel_0053b766:
        FADD st(2), st(0)
    minimapRoadSegmentKernel_0053b768:
        FXCH st(3)
    minimapRoadSegmentKernel_0053b76a:
        FST dword ptr [esp + 0x38]
    minimapRoadSegmentKernel_0053b76e:
        MOV eax, dword ptr [esp + 0x38]
    minimapRoadSegmentKernel_0053b772:
        FXCH st(2)
    minimapRoadSegmentKernel_0053b774:
        FST dword ptr [esp + 0x3c]
    minimapRoadSegmentKernel_0053b778:
        MOV edx, dword ptr [esp + 0x3c]
    minimapRoadSegmentKernel_0053b77c:
        MOV dword ptr [esp + 0x80], eax
    minimapRoadSegmentKernel_0053b783:
        MOV dword ptr [esp + 0x84], edx
    minimapRoadSegmentKernel_0053b78a:
        FXCH st(1)
    minimapRoadSegmentKernel_0053b78c:
        FXCH st(2)
    minimapRoadSegmentKernel_0053b78e:
        FXCH st(3)
    minimapRoadSegmentKernel_0053b790:
        FXCH st(1)
    minimapRoadSegmentKernel_0053b792:
        FSTP st(0)
    minimapRoadSegmentKernel_0053b794:
        FSTP st(2)
    minimapRoadSegmentKernel_0053b796:
        FSTP st(1)
    minimapRoadSegmentKernel_0053b798:
        FSTP st(0)
    minimapRoadSegmentKernel_0053b79a:
        LEA ecx, [ebp + 0x14]
    minimapRoadSegmentKernel_0053b79d:
        CALL minimapSetColor
    minimapRoadSegmentKernel_0053b7a2:
        ADD esp, -0x14
    minimapRoadSegmentKernel_0053b7a5:
        MOV eax, dword ptr [esp + 0x8c]
    minimapRoadSegmentKernel_0053b7ac:
        MOV edx, dword ptr [esp + 0x90]
    minimapRoadSegmentKernel_0053b7b3:
        MOV dword ptr [esp], eax
    minimapRoadSegmentKernel_0053b7b6:
        MOV ecx, dword ptr [esp + 0x94]
    minimapRoadSegmentKernel_0053b7bd:
        MOV ebx, dword ptr [esp + 0x98]
    minimapRoadSegmentKernel_0053b7c4:
        MOV dword ptr [esp + 4], edx
    minimapRoadSegmentKernel_0053b7c8:
        MOV esi, dword ptr [esp + 0x2c]
    minimapRoadSegmentKernel_0053b7cc:
        MOV dword ptr [esp + 8], ecx
    minimapRoadSegmentKernel_0053b7d0:
        MOV dword ptr [esp + 0xc], ebx
    minimapRoadSegmentKernel_0053b7d4:
        MOV dword ptr [esp + 0x1c], esi
    minimapRoadSegmentKernel_0053b7d8:
        FILD dword ptr [esp + 0x1c]
    minimapRoadSegmentKernel_0053b7dc:
        FSTP dword ptr [esp + 0x10]
    minimapRoadSegmentKernel_0053b7e0:
        CALL DrawGameGuiThickLine
    minimapRoadSegmentKernel_0053b7e5:
        ADD esp, 0xa4
    minimapRoadSegmentKernel_0053b7eb:
        POP ebx
    minimapRoadSegmentKernel_0053b7ec:
        POP esi
    minimapRoadSegmentKernel_0053b7ed:
        POP edi
    minimapRoadSegmentKernel_0053b7ee:
        MOV esp, ebp
    minimapRoadSegmentKernel_0053b7f0:
        POP ebp
    minimapRoadSegmentKernel_0053b7f1:
        RET 0x14
    minimapRoadSegmentKernel_0053b7f4:
        LEA ecx, [ebp + 0x14]
    minimapRoadSegmentKernel_0053b7f7:
        CALL minimapSetColor
    minimapRoadSegmentKernel_0053b7fc:
        XOR edx, edx
    minimapRoadSegmentKernel_0053b7fe:
        MOV ecx, dword ptr [esp + 0x20]
    minimapRoadSegmentKernel_0053b802:
        FLD dword ptr [esi]
    minimapRoadSegmentKernel_0053b804:
        FLD dword ptr [esi + 8]
    minimapRoadSegmentKernel_0053b807:
        FSTP dword ptr [esp + 0x10]
    minimapRoadSegmentKernel_0053b80b:
        FSTP dword ptr [esp + 0x14]
    minimapRoadSegmentKernel_0053b80f:
        JMP minimapRoadSegmentKernel_0053b81e
    minimapRoadSegmentKernel_0053b811:
        FLD dword ptr [ebx]
    minimapRoadSegmentKernel_0053b813:
        FSTP dword ptr [esp + 0x14]
    minimapRoadSegmentKernel_0053b817:
        FLD dword ptr [ebx + 8]
    minimapRoadSegmentKernel_0053b81a:
        FSTP dword ptr [esp + 0x10]
    minimapRoadSegmentKernel_0053b81e:
        FLD dword ptr [esp + 0x10]
    minimapRoadSegmentKernel_0053b822:
        FLD dword ptr [esp + 0x14]
    minimapRoadSegmentKernel_0053b826:
        FPATAN
    minimapRoadSegmentKernel_0053b828:
        FADD dword ptr [ecx + 0x230]
    minimapRoadSegmentKernel_0053b82e:
        FSINCOS
    minimapRoadSegmentKernel_0053b830:
        FLD dword ptr [esp + 0x14]
    minimapRoadSegmentKernel_0053b834:
        FMUL st(0), st(0)
    minimapRoadSegmentKernel_0053b836:
        FLD dword ptr [esp + 0x10]
    minimapRoadSegmentKernel_0053b83a:
        FMUL st(0), st(0)
    minimapRoadSegmentKernel_0053b83c:
        FADDP st(1), st(0)
    minimapRoadSegmentKernel_0053b83e:
        FSQRT
    minimapRoadSegmentKernel_0053b840:
        FMUL st(1), st(0)
    minimapRoadSegmentKernel_0053b842:
        FMULP st(2), st(0)
    minimapRoadSegmentKernel_0053b844:
        FMUL dword ptr [ecx + 0x220]
    minimapRoadSegmentKernel_0053b84a:
        FXCH st(1)
    minimapRoadSegmentKernel_0053b84c:
        FMUL dword ptr [ecx + 0x224]
    minimapRoadSegmentKernel_0053b852:
        FXCH st(1)
    minimapRoadSegmentKernel_0053b854:
        FADD dword ptr [ecx + 0x228]
    minimapRoadSegmentKernel_0053b85a:
        FSTP dword ptr [esp + 0x98]
    minimapRoadSegmentKernel_0053b861:
        FADD dword ptr [ecx + 0x22c]
    minimapRoadSegmentKernel_0053b867:
        MOV eax, dword ptr [esp + 0x98]
    minimapRoadSegmentKernel_0053b86e:
        FSTP dword ptr [esp + 0x9c]
    minimapRoadSegmentKernel_0053b875:
        MOV edi, dword ptr [esp + 0x9c]
    minimapRoadSegmentKernel_0053b87c:
        MOV dword ptr [esp + edx*8 + 0x50], eax
    minimapRoadSegmentKernel_0053b880:
        MOV dword ptr [esp + edx*8 + 0x54], edi
    minimapRoadSegmentKernel_0053b884:
        INC edx
    minimapRoadSegmentKernel_0053b885:
        CMP edx, 2
    minimapRoadSegmentKernel_0053b888:
        JGE minimapRoadSegmentKernel_0053b897
    minimapRoadSegmentKernel_0053b88a:
        TEST edx, edx
    minimapRoadSegmentKernel_0053b88c:
        JE minimapRoadSegmentKernel_0053b802
    minimapRoadSegmentKernel_0053b892:
        JMP minimapRoadSegmentKernel_0053b811
    minimapRoadSegmentKernel_0053b897:
        ADD esp, -0x14
    minimapRoadSegmentKernel_0053b89a:
        MOV eax, dword ptr [esp + 0x64]
    minimapRoadSegmentKernel_0053b89e:
        MOV edx, dword ptr [esp + 0x68]
    minimapRoadSegmentKernel_0053b8a2:
        MOV dword ptr [esp], eax
    minimapRoadSegmentKernel_0053b8a5:
        MOV ecx, dword ptr [esp + 0x6c]
    minimapRoadSegmentKernel_0053b8a9:
        MOV ebx, dword ptr [esp + 0x70]
    minimapRoadSegmentKernel_0053b8ad:
        MOV dword ptr [esp + 4], edx
    minimapRoadSegmentKernel_0053b8b1:
        MOV esi, dword ptr [esp + 0x2c]
    minimapRoadSegmentKernel_0053b8b5:
        MOV dword ptr [esp + 8], ecx
    minimapRoadSegmentKernel_0053b8b9:
        MOV dword ptr [esp + 0xc], ebx
    minimapRoadSegmentKernel_0053b8bd:
        MOV dword ptr [esp + 0x1c], esi
    minimapRoadSegmentKernel_0053b8c1:
        FILD dword ptr [esp + 0x1c]
    minimapRoadSegmentKernel_0053b8c5:
        FSTP dword ptr [esp + 0x10]
    minimapRoadSegmentKernel_0053b8c9:
        CALL DrawGameGuiThickLine
    minimapRoadSegmentKernel_0053b8ce:
        ADD esp, 0xa4
    minimapRoadSegmentKernel_0053b8d4:
        POP ebx
    minimapRoadSegmentKernel_0053b8d5:
        POP esi
    minimapRoadSegmentKernel_0053b8d6:
        POP edi
    minimapRoadSegmentKernel_0053b8d7:
        MOV esp, ebp
    minimapRoadSegmentKernel_0053b8d9:
        POP ebp
    minimapRoadSegmentKernel_0053b8da:
        RET 0x14
    minimapRoadSegmentKernel_0053b8dd:
        FSTP st(5)
    minimapRoadSegmentKernel_0053b8df:
        FSTP st(1)
    minimapRoadSegmentKernel_0053b8e1:
        FSTP st(3)
    minimapRoadSegmentKernel_0053b8e3:
        FLD dword ptr [minimapLiteral_008fc700]
    minimapRoadSegmentKernel_0053b8e9:
        FLD dword ptr [minimapLiteral_008fc700]
    minimapRoadSegmentKernel_0053b8ef:
        FXCH st(1)
    minimapRoadSegmentKernel_0053b8f1:
        FXCH st(4)
    minimapRoadSegmentKernel_0053b8f3:
        JMP minimapRoadSegmentKernel_0053b56d
    minimapRoadSegmentKernel_0053b8f8:
        FSTP st(2)
    minimapRoadSegmentKernel_0053b8fa:
        FSTP st(0)
    minimapRoadSegmentKernel_0053b8fc:
        FSTP st(1)
    minimapRoadSegmentKernel_0053b8fe:
        FSTP st(0)
    minimapRoadSegmentKernel_0053b900:
        ADD esp, 0xa4
    minimapRoadSegmentKernel_0053b906:
        POP ebx
    minimapRoadSegmentKernel_0053b907:
        POP esi
    minimapRoadSegmentKernel_0053b908:
        POP edi
    minimapRoadSegmentKernel_0053b909:
        MOV esp, ebp
    minimapRoadSegmentKernel_0053b90b:
        POP ebp
    minimapRoadSegmentKernel_0053b90c:
        RET 0x14
    }
}
__declspec(naked) void __fastcall minimapCheckpointsKernel(NativeMinimapRecord*,void*,NativeMinimapMetrics*) { //0053b910
    __asm {
    minimapCheckpointsKernel_0053b910:
        PUSH ebp
    minimapCheckpointsKernel_0053b911:
        MOV ebp, esp
    minimapCheckpointsKernel_0053b913:
        AND esp, 0xfffffff8
    minimapCheckpointsKernel_0053b916:
        PUSH edi
    minimapCheckpointsKernel_0053b917:
        PUSH esi
    minimapCheckpointsKernel_0053b918:
        PUSH ebx
    minimapCheckpointsKernel_0053b919:
        SUB esp, 0x104
    minimapCheckpointsKernel_0053b91f:
        MOV ebx, ecx
    minimapCheckpointsKernel_0053b921:
        CALL SelectedGameHudVehicle
    minimapCheckpointsKernel_0053b926:
        MOV edi, eax
    minimapCheckpointsKernel_0053b928:
        CALL CurrentGameCarPlayerPaths
    minimapCheckpointsKernel_0053b92d:
        MOV edx, dword ptr [ebx + 0x1b4]
    minimapCheckpointsKernel_0053b933:
        CMP edx, -1
    minimapCheckpointsKernel_0053b936:
        JE minimapCheckpointsKernel_0053c287
    minimapCheckpointsKernel_0053b93c:
        TEST eax, eax
    minimapCheckpointsKernel_0053b93e:
        JE minimapCheckpointsKernel_0053c287
    minimapCheckpointsKernel_0053b944:
        MOVZX edx, byte ptr [ebx + 0x21d]
    minimapCheckpointsKernel_0053b94b:
        TEST edx, edx
    minimapCheckpointsKernel_0053b94d:
        JNE minimapCheckpointsKernel_0053c005
    minimapCheckpointsKernel_0053b953:
        TEST edi, edi
    minimapCheckpointsKernel_0053b955:
        JE minimapCheckpointsKernel_0053b969
    minimapCheckpointsKernel_0053b957:
        MOV edx, dword ptr [edi + 0x78c]
    minimapCheckpointsKernel_0053b95d:
        TEST edx, edx
    minimapCheckpointsKernel_0053b95f:
        JE minimapCheckpointsKernel_0053b969
    minimapCheckpointsKernel_0053b961:
        MOV esi, dword ptr [eax + 0x14]
    minimapCheckpointsKernel_0053b964:
        CMP esi, dword ptr [edx + 0x4c]
    minimapCheckpointsKernel_0053b967:
        JE minimapCheckpointsKernel_0053b978
    minimapCheckpointsKernel_0053b969:
        ADD esp, 0x104
    minimapCheckpointsKernel_0053b96f:
        POP ebx
    minimapCheckpointsKernel_0053b970:
        POP esi
    minimapCheckpointsKernel_0053b971:
        POP edi
    minimapCheckpointsKernel_0053b972:
        MOV esp, ebp
    minimapCheckpointsKernel_0053b974:
        POP ebp
    minimapCheckpointsKernel_0053b975:
        RET 4
    minimapCheckpointsKernel_0053b978:
        DEC esi
    minimapCheckpointsKernel_0053b979:
        TEST esi, esi
    minimapCheckpointsKernel_0053b97b:
        JL minimapCheckpointsKernel_0053c287
    minimapCheckpointsKernel_0053b981:
        MOV dword ptr [esp + 0xc], ebx
    minimapCheckpointsKernel_0053b985:
        MOV ebx, eax
    minimapCheckpointsKernel_0053b987:
        JMP minimapCheckpointsKernel_0053b98f
    minimapCheckpointsKernel_0053b989:
        MOV edx, dword ptr [edi + 0x78c]
    minimapCheckpointsKernel_0053b98f:
        MOVZX ecx, byte ptr [ebx + 0x20]
    minimapCheckpointsKernel_0053b993:
        TEST ecx, ecx
    minimapCheckpointsKernel_0053b995:
        JE minimapCheckpointsKernel_0053b9a2
    minimapCheckpointsKernel_0053b997:
        CMP esi, dword ptr [edx + 0x68]
    minimapCheckpointsKernel_0053b99a:
        JNE minimapCheckpointsKernel_0053bff7
    minimapCheckpointsKernel_0053b9a0:
        JMP minimapCheckpointsKernel_0053b9b1
    minimapCheckpointsKernel_0053b9a2:
        MOV edx, dword ptr [edx + 0x50]
    minimapCheckpointsKernel_0053b9a5:
        MOVZX ecx, byte ptr [esi + edx]
    minimapCheckpointsKernel_0053b9a9:
        TEST ecx, ecx
    minimapCheckpointsKernel_0053b9ab:
        JNE minimapCheckpointsKernel_0053bff7
    minimapCheckpointsKernel_0053b9b1:
        MOV edx, dword ptr [ebx + 0x18]
    minimapCheckpointsKernel_0053b9b4:
        LEA ecx, [esi + esi*4]
    minimapCheckpointsKernel_0053b9b7:
        ADD ecx, ecx
    minimapCheckpointsKernel_0053b9b9:
        ADD ecx, ecx
    minimapCheckpointsKernel_0053b9bb:
        SUB ecx, esi
    minimapCheckpointsKernel_0053b9bd:
        FLD dword ptr [edx + ecx*8 + 0x24]
    minimapCheckpointsKernel_0053b9c1:
        FADD dword ptr [edx + ecx*8 + 0x30]
    minimapCheckpointsKernel_0053b9c5:
        FLD dword ptr [edx + ecx*8 + 0x28]
    minimapCheckpointsKernel_0053b9c9:
        FADD dword ptr [edx + ecx*8 + 0x34]
    minimapCheckpointsKernel_0053b9cd:
        FLD dword ptr [edx + ecx*8 + 0x2c]
    minimapCheckpointsKernel_0053b9d1:
        FADD dword ptr [edx + ecx*8 + 0x38]
    minimapCheckpointsKernel_0053b9d5:
        FLD dword ptr [minimapLiteral_008fc704]
    minimapCheckpointsKernel_0053b9db:
        FMUL st(3), st(0)
    minimapCheckpointsKernel_0053b9dd:
        FMUL st(2), st(0)
    minimapCheckpointsKernel_0053b9df:
        FMULP st(1), st(0)
    minimapCheckpointsKernel_0053b9e1:
        LEA ecx, [esp + 0xf4]
    minimapCheckpointsKernel_0053b9e8:
        LEA edx, [esp + 0x94]
    minimapCheckpointsKernel_0053b9ef:
        FXCH st(2)
    minimapCheckpointsKernel_0053b9f1:
        FSTP dword ptr [esp + 0x94]
    minimapCheckpointsKernel_0053b9f8:
        FSTP dword ptr [esp + 0x98]
    minimapCheckpointsKernel_0053b9ff:
        FSTP dword ptr [esp + 0x9c]
    minimapCheckpointsKernel_0053ba06:
        PUSH edx
    minimapCheckpointsKernel_0053ba07:
        MOV edx, dword ptr [ebp + 8]
    minimapCheckpointsKernel_0053ba0a:
        PUSH edx
    minimapCheckpointsKernel_0053ba0b:
        PUSH ecx
    minimapCheckpointsKernel_0053ba0c:
        MOV ecx, dword ptr [esp + 0x18]
    minimapCheckpointsKernel_0053ba10:
        CALL minimapProjectKernel
    minimapCheckpointsKernel_0053ba15:
        FLD dword ptr [esp + 0xf4]
    minimapCheckpointsKernel_0053ba1c:
        FLD st(0)
    minimapCheckpointsKernel_0053ba1e:
        FMUL st(0), st(0)
    minimapCheckpointsKernel_0053ba20:
        FLD dword ptr [esp + 0xf8]
    minimapCheckpointsKernel_0053ba27:
        FLD st(0)
    minimapCheckpointsKernel_0053ba29:
        FMUL st(0), st(0)
    minimapCheckpointsKernel_0053ba2b:
        FADDP st(2), st(0)
    minimapCheckpointsKernel_0053ba2d:
        FXCH st(1)
    minimapCheckpointsKernel_0053ba2f:
        FSQRT
    minimapCheckpointsKernel_0053ba31:
        FCOMP dword ptr [minimapLiteral_008fc70c]
    minimapCheckpointsKernel_0053ba37:
        FNSTSW ax
    minimapCheckpointsKernel_0053ba39:
        SAHF
    minimapCheckpointsKernel_0053ba3a:
        JA minimapCheckpointsKernel_0053bcb6
    minimapCheckpointsKernel_0053ba40:
        MOV edx, dword ptr [ebp + 8]
    minimapCheckpointsKernel_0053ba43:
        FXCH st(1)
    minimapCheckpointsKernel_0053ba45:
        FMUL dword ptr [edx + 0x24]
    minimapCheckpointsKernel_0053ba48:
        FST dword ptr [esp + 0xf4]
    minimapCheckpointsKernel_0053ba4f:
        FXCH st(1)
    minimapCheckpointsKernel_0053ba51:
        FMUL dword ptr [edx + 0x28]
    minimapCheckpointsKernel_0053ba54:
        FST dword ptr [esp + 0xf8]
    minimapCheckpointsKernel_0053ba5b:
        FXCH st(1)
    minimapCheckpointsKernel_0053ba5d:
        FADD dword ptr [edx + 0x1c]
    minimapCheckpointsKernel_0053ba60:
        FXCH st(1)
    minimapCheckpointsKernel_0053ba62:
        FADD dword ptr [edx + 0x20]
    minimapCheckpointsKernel_0053ba65:
        MOV edx, dword ptr [esp + 0xc]
    minimapCheckpointsKernel_0053ba69:
        LEA ecx, [edx + 0x1b0]
    minimapCheckpointsKernel_0053ba6f:
        FXCH st(1)
    minimapCheckpointsKernel_0053ba71:
        FSTP dword ptr [esp + 0x30]
    minimapCheckpointsKernel_0053ba75:
        FSTP dword ptr [esp + 0x34]
    minimapCheckpointsKernel_0053ba79:
        MOV dword ptr [esp + 4], ecx
    minimapCheckpointsKernel_0053ba7d:
        CALL minimapPictureSizeKernel
    minimapCheckpointsKernel_0053ba82:
        MOV edx, dword ptr [esp + 0xc]
    minimapCheckpointsKernel_0053ba86:
        MOV ecx, dword ptr [ebp + 8]
    minimapCheckpointsKernel_0053ba89:
        MOV dword ptr [esp + 0x58], edx
    minimapCheckpointsKernel_0053ba8d:
        MOV edx, dword ptr [edx + 0x1d8]
    minimapCheckpointsKernel_0053ba93:
        MOV dword ptr [esp + 0x5c], ecx
    minimapCheckpointsKernel_0053ba97:
        MOV ecx, dword ptr [esp + 4]
    minimapCheckpointsKernel_0053ba9b:
        MOV dword ptr [esp + 0x60], ecx
    minimapCheckpointsKernel_0053ba9f:
        LEA ecx, [esp + 0x30]
    minimapCheckpointsKernel_0053baa3:
        MOV dword ptr [esp + 0x64], ecx
    minimapCheckpointsKernel_0053baa7:
        MOV dword ptr [esp + 0x68], eax
    minimapCheckpointsKernel_0053baab:
        MOV dword ptr [esp + 0x6c], 0
    minimapCheckpointsKernel_0053bab3:
        MOV dword ptr [esp + 0x70], edx
    minimapCheckpointsKernel_0053bab7:
        FLD dword ptr [eax]
    minimapCheckpointsKernel_0053bab9:
        FDIV dword ptr [minimapLiteral_008fc708]
    minimapCheckpointsKernel_0053babf:
        FLD dword ptr [eax + 4]
    minimapCheckpointsKernel_0053bac2:
        FLD st(1)
    minimapCheckpointsKernel_0053bac4:
        FCHS
    minimapCheckpointsKernel_0053bac6:
        FXCH st(1)
    minimapCheckpointsKernel_0053bac8:
        FDIV dword ptr [minimapLiteral_008fc708]
    minimapCheckpointsKernel_0053bace:
        FLD st(0)
    minimapCheckpointsKernel_0053bad0:
        FCHS
    minimapCheckpointsKernel_0053bad2:
        FXCH st(2)
    minimapCheckpointsKernel_0053bad4:
        FST dword ptr [esp + 0x74]
    minimapCheckpointsKernel_0053bad8:
        FLD st(0)
    minimapCheckpointsKernel_0053bada:
        FLD st(3)
    minimapCheckpointsKernel_0053badc:
        FXCH st(4)
    minimapCheckpointsKernel_0053bade:
        FST dword ptr [esp + 0x18]
    minimapCheckpointsKernel_0053bae2:
        FST dword ptr [esp + 0x78]
    minimapCheckpointsKernel_0053bae6:
        FXCH st(2)
    minimapCheckpointsKernel_0053bae8:
        FST dword ptr [esp + 0x7c]
    minimapCheckpointsKernel_0053baec:
        FXCH st(3)
    minimapCheckpointsKernel_0053baee:
        FST dword ptr [esp + 0x80]
    minimapCheckpointsKernel_0053baf5:
        FXCH st(5)
    minimapCheckpointsKernel_0053baf7:
        FST dword ptr [esp + 0x84]
    minimapCheckpointsKernel_0053bafe:
        FXCH st(5)
    minimapCheckpointsKernel_0053bb00:
        FST dword ptr [esp + 0x88]
    minimapCheckpointsKernel_0053bb07:
        FXCH st(5)
    minimapCheckpointsKernel_0053bb09:
        FST dword ptr [esp + 0x8c]
    minimapCheckpointsKernel_0053bb10:
        FXCH st(2)
    minimapCheckpointsKernel_0053bb12:
        FST dword ptr [esp + 0x90]
    minimapCheckpointsKernel_0053bb19:
        FLD dword ptr [minimapLiteral_008fc710]
    minimapCheckpointsKernel_0053bb1f:
        FSINCOS
    minimapCheckpointsKernel_0053bb21:
        FMUL st(3), st(0)
    minimapCheckpointsKernel_0053bb23:
        FXCH st(1)
    minimapCheckpointsKernel_0053bb25:
        FMUL st(6), st(0)
    minimapCheckpointsKernel_0053bb27:
        FXCH st(3)
    minimapCheckpointsKernel_0053bb29:
        FADD dword ptr [esp + 0x30]
    minimapCheckpointsKernel_0053bb2d:
        FADDP st(6), st(0)
    minimapCheckpointsKernel_0053bb2f:
        FLD st(4)
    minimapCheckpointsKernel_0053bb31:
        FCHS
    minimapCheckpointsKernel_0053bb33:
        FMUL st(0), st(3)
    minimapCheckpointsKernel_0053bb35:
        FXCH st(1)
    minimapCheckpointsKernel_0053bb37:
        FMUL st(2), st(0)
    minimapCheckpointsKernel_0053bb39:
        FXCH st(1)
    minimapCheckpointsKernel_0053bb3b:
        FADD dword ptr [esp + 0x34]
    minimapCheckpointsKernel_0053bb3f:
        FADDP st(2), st(0)
    minimapCheckpointsKernel_0053bb41:
        FXCH st(5)
    minimapCheckpointsKernel_0053bb43:
        FSTP dword ptr [esp + 0xcc]
    minimapCheckpointsKernel_0053bb4a:
        MOV edx, dword ptr [esp + 0xcc]
    minimapCheckpointsKernel_0053bb51:
        FLD st(3)
    minimapCheckpointsKernel_0053bb53:
        FXCH st(1)
    minimapCheckpointsKernel_0053bb55:
        FSTP dword ptr [esp + 0xd0]
    minimapCheckpointsKernel_0053bb5c:
        FMUL st(0), st(4)
    minimapCheckpointsKernel_0053bb5e:
        FLD st(5)
    minimapCheckpointsKernel_0053bb60:
        MOV dword ptr [esp + 0x74], edx
    minimapCheckpointsKernel_0053bb64:
        MOV edx, dword ptr [esp + 0xd0]
    minimapCheckpointsKernel_0053bb6b:
        FMUL st(0), st(2)
    minimapCheckpointsKernel_0053bb6d:
        MOV dword ptr [esp + 0x78], edx
    minimapCheckpointsKernel_0053bb71:
        MOV edx, dword ptr [esp + 0x64]
    minimapCheckpointsKernel_0053bb75:
        FXCH st(4)
    minimapCheckpointsKernel_0053bb77:
        FCHS
    minimapCheckpointsKernel_0053bb79:
        FXCH st(1)
    minimapCheckpointsKernel_0053bb7b:
        FADD dword ptr [edx]
    minimapCheckpointsKernel_0053bb7d:
        FADDP st(4), st(0)
    minimapCheckpointsKernel_0053bb7f:
        FMUL st(0), st(1)
    minimapCheckpointsKernel_0053bb81:
        FADD dword ptr [edx + 4]
    minimapCheckpointsKernel_0053bb84:
        FLD st(5)
    minimapCheckpointsKernel_0053bb86:
        FMUL st(0), st(5)
    minimapCheckpointsKernel_0053bb88:
        FADDP st(1), st(0)
    minimapCheckpointsKernel_0053bb8a:
        FLD st(5)
    minimapCheckpointsKernel_0053bb8c:
        FMUL st(0), st(2)
    minimapCheckpointsKernel_0053bb8e:
        FXCH st(4)
    minimapCheckpointsKernel_0053bb90:
        FSTP dword ptr [esp + 0xcc]
    minimapCheckpointsKernel_0053bb97:
        MOV edx, dword ptr [esp + 0xcc]
    minimapCheckpointsKernel_0053bb9e:
        FLD st(2)
    minimapCheckpointsKernel_0053bba0:
        FXCH st(1)
    minimapCheckpointsKernel_0053bba2:
        FSTP dword ptr [esp + 0xd0]
    minimapCheckpointsKernel_0053bba9:
        FMUL st(0), st(4)
    minimapCheckpointsKernel_0053bbab:
        FXCH st(4)
    minimapCheckpointsKernel_0053bbad:
        FMUL st(5), st(0)
    minimapCheckpointsKernel_0053bbaf:
        MOV dword ptr [esp + 0x7c], edx
    minimapCheckpointsKernel_0053bbb3:
        MOV edx, dword ptr [esp + 0xd0]
    minimapCheckpointsKernel_0053bbba:
        FLD st(2)
    minimapCheckpointsKernel_0053bbbc:
        MOV dword ptr [esp + 0x80], edx
    minimapCheckpointsKernel_0053bbc3:
        MOV edx, dword ptr [esp + 0x64]
    minimapCheckpointsKernel_0053bbc7:
        FMUL st(0), st(1)
    minimapCheckpointsKernel_0053bbc9:
        FXCH st(5)
    minimapCheckpointsKernel_0053bbcb:
        FADD dword ptr [edx]
    minimapCheckpointsKernel_0053bbcd:
        FADDP st(4), st(0)
    minimapCheckpointsKernel_0053bbcf:
        FLD st(2)
    minimapCheckpointsKernel_0053bbd1:
        FCHS
    minimapCheckpointsKernel_0053bbd3:
        FMUL st(0), st(2)
    minimapCheckpointsKernel_0053bbd5:
        FXCH st(3)
    minimapCheckpointsKernel_0053bbd7:
        FCHS
    minimapCheckpointsKernel_0053bbd9:
        FXCH st(3)
    minimapCheckpointsKernel_0053bbdb:
        FADD dword ptr [edx + 4]
    minimapCheckpointsKernel_0053bbde:
        FADDP st(6), st(0)
    minimapCheckpointsKernel_0053bbe0:
        FXCH st(1)
    minimapCheckpointsKernel_0053bbe2:
        FMUL st(2), st(0)
    minimapCheckpointsKernel_0053bbe4:
        FXCH st(3)
    minimapCheckpointsKernel_0053bbe6:
        FSTP dword ptr [esp + 0xcc]
    minimapCheckpointsKernel_0053bbed:
        MOV edx, dword ptr [esp + 0xcc]
    minimapCheckpointsKernel_0053bbf4:
        FXCH st(4)
    minimapCheckpointsKernel_0053bbf6:
        FSTP dword ptr [esp + 0xd0]
    minimapCheckpointsKernel_0053bbfd:
        MOV dword ptr [esp + 0x84], edx
    minimapCheckpointsKernel_0053bc04:
        MOV edx, dword ptr [esp + 0xd0]
    minimapCheckpointsKernel_0053bc0b:
        MOV dword ptr [esp + 0x88], edx
    minimapCheckpointsKernel_0053bc12:
        MOV edx, dword ptr [esp + 0x64]
    minimapCheckpointsKernel_0053bc16:
        FXCH st(2)
    minimapCheckpointsKernel_0053bc18:
        FADD dword ptr [edx]
    minimapCheckpointsKernel_0053bc1a:
        FLD dword ptr [esp + 0x18]
    minimapCheckpointsKernel_0053bc1e:
        FLD st(0)
    minimapCheckpointsKernel_0053bc20:
        FMULP st(3), st(0)
    minimapCheckpointsKernel_0053bc22:
        FXCH st(2)
    minimapCheckpointsKernel_0053bc24:
        FADDP st(1), st(0)
    minimapCheckpointsKernel_0053bc26:
        FXCH st(3)
    minimapCheckpointsKernel_0053bc28:
        FMULP st(1), st(0)
    minimapCheckpointsKernel_0053bc2a:
        FXCH st(1)
    minimapCheckpointsKernel_0053bc2c:
        FADD dword ptr [edx + 4]
    minimapCheckpointsKernel_0053bc2f:
        FADDP st(1), st(0)
    minimapCheckpointsKernel_0053bc31:
        FXCH st(1)
    minimapCheckpointsKernel_0053bc33:
        FSTP dword ptr [esp + 0xcc]
    minimapCheckpointsKernel_0053bc3a:
        MOV edx, dword ptr [esp + 0xcc]
    minimapCheckpointsKernel_0053bc41:
        FSTP dword ptr [esp + 0xd0]
    minimapCheckpointsKernel_0053bc48:
        MOV dword ptr [esp + 0x8c], edx
    minimapCheckpointsKernel_0053bc4f:
        MOV edx, dword ptr [esp + 0xd0]
    minimapCheckpointsKernel_0053bc56:
        MOV dword ptr [esp + 0x90], edx
    minimapCheckpointsKernel_0053bc5d:
        MOV edx, dword ptr [esp + 0x60]
    minimapCheckpointsKernel_0053bc61:
        MOV ecx, dword ptr [edx + 4]
    minimapCheckpointsKernel_0053bc64:
        CALL minimapSelectTexture
    minimapCheckpointsKernel_0053bc69:
        LEA ecx, [esp + 0x70]
    minimapCheckpointsKernel_0053bc6d:
        CALL minimapSetColor
    minimapCheckpointsKernel_0053bc72:
        MOV dword ptr [esp + 0x24], esi
    minimapCheckpointsKernel_0053bc76:
        MOV esi, dword ptr [esp + 0x60]
    minimapCheckpointsKernel_0053bc7a:
        LEA eax, [esi + 8]
    minimapCheckpointsKernel_0053bc7d:
        LEA ecx, [esi + 0x10]
    minimapCheckpointsKernel_0053bc80:
        LEA edx, [esi + 0x18]
    minimapCheckpointsKernel_0053bc83:
        ADD esi, 0x20
    minimapCheckpointsKernel_0053bc86:
        PUSH esi
    minimapCheckpointsKernel_0053bc87:
        PUSH edx
    minimapCheckpointsKernel_0053bc88:
        PUSH ecx
    minimapCheckpointsKernel_0053bc89:
        PUSH eax
    minimapCheckpointsKernel_0053bc8a:
        LEA edx, [esp + 0x9c]
    minimapCheckpointsKernel_0053bc91:
        PUSH edx
    minimapCheckpointsKernel_0053bc92:
        LEA edx, [esp + 0x98]
    minimapCheckpointsKernel_0053bc99:
        PUSH edx
    minimapCheckpointsKernel_0053bc9a:
        LEA ecx, [esp + 0x8c]
    minimapCheckpointsKernel_0053bca1:
        LEA edx, [esp + 0x94]
    minimapCheckpointsKernel_0053bca8:
        MOV esi, dword ptr [esp + 0x3c]
    minimapCheckpointsKernel_0053bcac:
        CALL DrawGameGuiQuad
    minimapCheckpointsKernel_0053bcb1:
        JMP minimapCheckpointsKernel_0053bff7
    minimapCheckpointsKernel_0053bcb6:
        FSTP st(1)
    minimapCheckpointsKernel_0053bcb8:
        FSTP st(0)
    minimapCheckpointsKernel_0053bcba:
        MOV edx, dword ptr [esp + 0xc]
    minimapCheckpointsKernel_0053bcbe:
        MOV ecx, dword ptr [edx + 0x1e8]
    minimapCheckpointsKernel_0053bcc4:
        CALL minimapSelectTexture
    minimapCheckpointsKernel_0053bcc9:
        MOV edx, dword ptr [esp + 0xc]
    minimapCheckpointsKernel_0053bccd:
        MOV ecx, dword ptr [edx + 0x20c]
    minimapCheckpointsKernel_0053bcd3:
        TEST edi, edi
    minimapCheckpointsKernel_0053bcd5:
        MOV dword ptr [esp + 0xa0], ecx
    minimapCheckpointsKernel_0053bcdc:
        JE minimapCheckpointsKernel_0053c296
    minimapCheckpointsKernel_0053bce2:
        FLD dword ptr [edi + 0x180]
    minimapCheckpointsKernel_0053bce8:
        FLD dword ptr [edi + 0x184]
    minimapCheckpointsKernel_0053bcee:
        FLD dword ptr [edi + 0x188]
    minimapCheckpointsKernel_0053bcf4:
        FXCH st(2)
    minimapCheckpointsKernel_0053bcf6:
        FXCH st(1)
    minimapCheckpointsKernel_0053bcf8:
        FXCH st(1)
    minimapCheckpointsKernel_0053bcfa:
        FSUB dword ptr [esp + 0x94]
    minimapCheckpointsKernel_0053bd01:
        FMUL st(0), st(0)
    minimapCheckpointsKernel_0053bd03:
        FXCH st(1)
    minimapCheckpointsKernel_0053bd05:
        FSUB dword ptr [esp + 0x98]
    minimapCheckpointsKernel_0053bd0c:
        FMUL st(0), st(0)
    minimapCheckpointsKernel_0053bd0e:
        FADDP st(1), st(0)
    minimapCheckpointsKernel_0053bd10:
        FXCH st(1)
    minimapCheckpointsKernel_0053bd12:
        FSUB dword ptr [esp + 0x9c]
    minimapCheckpointsKernel_0053bd19:
        FMUL st(0), st(0)
    minimapCheckpointsKernel_0053bd1b:
        FADDP st(1), st(0)
    minimapCheckpointsKernel_0053bd1d:
        FSQRT
    minimapCheckpointsKernel_0053bd1f:
        FLD dword ptr [minimapLiteral_008fc70c]
    minimapCheckpointsKernel_0053bd25:
        FSTP dword ptr [esp]
    minimapCheckpointsKernel_0053bd28:
        FLD dword ptr [minimapLiteral_008fc714]
    minimapCheckpointsKernel_0053bd2e:
        FCOM st(1)
    minimapCheckpointsKernel_0053bd30:
        FNSTSW ax
    minimapCheckpointsKernel_0053bd32:
        SAHF
    minimapCheckpointsKernel_0053bd33:
        JAE minimapCheckpointsKernel_0053bd44
    minimapCheckpointsKernel_0053bd35:
        FSTP st(0)
    minimapCheckpointsKernel_0053bd37:
        FSTP st(0)
    minimapCheckpointsKernel_0053bd39:
        FLD dword ptr [minimapLiteral_008fc704]
    minimapCheckpointsKernel_0053bd3f:
        FSTP dword ptr [esp]
    minimapCheckpointsKernel_0053bd42:
        JMP minimapCheckpointsKernel_0053bd6c
    minimapCheckpointsKernel_0053bd44:
        FXCH st(1)
    minimapCheckpointsKernel_0053bd46:
        FCOM dword ptr [minimapLiteral_008fc718]
    minimapCheckpointsKernel_0053bd4c:
        FNSTSW ax
    minimapCheckpointsKernel_0053bd4e:
        SAHF
    minimapCheckpointsKernel_0053bd4f:
        JBE minimapCheckpointsKernel_0053c2be
    minimapCheckpointsKernel_0053bd55:
        FLD dword ptr [minimapLiteral_008fc704]
    minimapCheckpointsKernel_0053bd5b:
        FXCH st(2)
    minimapCheckpointsKernel_0053bd5d:
        FSUBRP st(1), st(0)
    minimapCheckpointsKernel_0053bd5f:
        FDIV dword ptr [minimapLiteral_008fc71c]
    minimapCheckpointsKernel_0053bd65:
        FMUL st(0), st(1)
    minimapCheckpointsKernel_0053bd67:
        FADDP st(1), st(0)
    minimapCheckpointsKernel_0053bd69:
        FSTP dword ptr [esp]
    minimapCheckpointsKernel_0053bd6c:
        LEA ecx, [esp + 0xa0]
    minimapCheckpointsKernel_0053bd73:
        CALL minimapSetColor
    minimapCheckpointsKernel_0053bd78:
        MOV edx, dword ptr [esp + 0xc]
    minimapCheckpointsKernel_0053bd7c:
        LEA ecx, [edx + 0x1e4]
    minimapCheckpointsKernel_0053bd82:
        CALL minimapPictureSizeKernel
    minimapCheckpointsKernel_0053bd87:
        FLD dword ptr [eax]
    minimapCheckpointsKernel_0053bd89:
        FLD dword ptr [eax + 4]
    minimapCheckpointsKernel_0053bd8c:
        FLD dword ptr [minimapLiteral_008fc704]
    minimapCheckpointsKernel_0053bd92:
        FMUL st(2), st(0)
    minimapCheckpointsKernel_0053bd94:
        FMULP st(1), st(0)
    minimapCheckpointsKernel_0053bd96:
        FSTP dword ptr [esp + 8]
    minimapCheckpointsKernel_0053bd9a:
        FLD dword ptr [esp + 0xf4]
    minimapCheckpointsKernel_0053bda1:
        FLD dword ptr [esp + 0xf8]
    minimapCheckpointsKernel_0053bda8:
        FLD st(1)
    minimapCheckpointsKernel_0053bdaa:
        FMUL st(0), st(0)
    minimapCheckpointsKernel_0053bdac:
        FLD st(1)
    minimapCheckpointsKernel_0053bdae:
        FMUL st(0), st(0)
    minimapCheckpointsKernel_0053bdb0:
        FADDP st(1), st(0)
    minimapCheckpointsKernel_0053bdb2:
        FSQRT
    minimapCheckpointsKernel_0053bdb4:
        FLD dword ptr [minimapLiteral_008fc710]
    minimapCheckpointsKernel_0053bdba:
        FCOM st(1)
    minimapCheckpointsKernel_0053bdbc:
        FNSTSW ax
    minimapCheckpointsKernel_0053bdbe:
        SAHF
    minimapCheckpointsKernel_0053bdbf:
        JE minimapCheckpointsKernel_0053c2ad
    minimapCheckpointsKernel_0053bdc5:
        FSTP st(0)
    minimapCheckpointsKernel_0053bdc7:
        FDIV st(2), st(0)
    minimapCheckpointsKernel_0053bdc9:
        FDIVP st(1), st(0)
    minimapCheckpointsKernel_0053bdcb:
        MOV dword ptr [esp + 0x24], esi
    minimapCheckpointsKernel_0053bdcf:
        MOV edx, dword ptr [ebp + 8]
    minimapCheckpointsKernel_0053bdd2:
        MOV eax, dword ptr [esp + 0xc]
    minimapCheckpointsKernel_0053bdd6:
        FXCH st(2)
    minimapCheckpointsKernel_0053bdd8:
        FST dword ptr [esp + 0x18]
    minimapCheckpointsKernel_0053bddc:
        FCHS
    minimapCheckpointsKernel_0053bdde:
        FLD dword ptr [edx + 0x24]
    minimapCheckpointsKernel_0053bde1:
        LEA ecx, [eax + 0x1ec]
    minimapCheckpointsKernel_0053bde7:
        LEA esi, [eax + 0x1fc]
    minimapCheckpointsKernel_0053bded:
        FMUL dword ptr [eax + 0x218]
    minimapCheckpointsKernel_0053bdf3:
        FMULP st(2), st(0)
    minimapCheckpointsKernel_0053bdf5:
        FLD st(1)
    minimapCheckpointsKernel_0053bdf7:
        FXCH st(2)
    minimapCheckpointsKernel_0053bdf9:
        FST dword ptr [esp + 0xf4]
    minimapCheckpointsKernel_0053be00:
        FXCH st(2)
    minimapCheckpointsKernel_0053be02:
        FMUL st(0), st(0)
    minimapCheckpointsKernel_0053be04:
        FLD dword ptr [edx + 0x28]
    minimapCheckpointsKernel_0053be07:
        FMUL dword ptr [eax + 0x218]
    minimapCheckpointsKernel_0053be0d:
        FMULP st(4), st(0)
    minimapCheckpointsKernel_0053be0f:
        FLD st(3)
    minimapCheckpointsKernel_0053be11:
        FMUL st(0), st(0)
    minimapCheckpointsKernel_0053be13:
        FXCH st(4)
    minimapCheckpointsKernel_0053be15:
        FST dword ptr [esp + 0xf8]
    minimapCheckpointsKernel_0053be1c:
        FXCH st(4)
    minimapCheckpointsKernel_0053be1e:
        FADDP st(1), st(0)
    minimapCheckpointsKernel_0053be20:
        FSQRT
    minimapCheckpointsKernel_0053be22:
        FLD dword ptr [edx + 0x1c]
    minimapCheckpointsKernel_0053be25:
        FADD st(0), st(3)
    minimapCheckpointsKernel_0053be27:
        FXCH st(3)
    minimapCheckpointsKernel_0053be29:
        FCHS
    minimapCheckpointsKernel_0053be2b:
        FXCH st(3)
    minimapCheckpointsKernel_0053be2d:
        FST dword ptr [esp + 0x28]
    minimapCheckpointsKernel_0053be31:
        FXCH st(1)
    minimapCheckpointsKernel_0053be33:
        FDIV st(3), st(0)
    minimapCheckpointsKernel_0053be35:
        FLD dword ptr [edx + 0x20]
    minimapCheckpointsKernel_0053be38:
        FADD st(0), st(5)
    minimapCheckpointsKernel_0053be3a:
        FXCH st(5)
    minimapCheckpointsKernel_0053be3c:
        FCHS
    minimapCheckpointsKernel_0053be3e:
        FLD dword ptr [esp + 8]
    minimapCheckpointsKernel_0053be42:
        FCHS
    minimapCheckpointsKernel_0053be44:
        FXCH st(2)
    minimapCheckpointsKernel_0053be46:
        FDIVP st(1), st(0)
    minimapCheckpointsKernel_0053be48:
        FXCH st(1)
    minimapCheckpointsKernel_0053be4a:
        FST dword ptr [esp + 0x2c]
    minimapCheckpointsKernel_0053be4e:
        FLD dword ptr [esp]
    minimapCheckpointsKernel_0053be51:
        FLD st(0)
    minimapCheckpointsKernel_0053be53:
        FMUL st(0), st(5)
    minimapCheckpointsKernel_0053be55:
        FST dword ptr [esp + 0x38]
    minimapCheckpointsKernel_0053be59:
        FXCH st(2)
    minimapCheckpointsKernel_0053be5b:
        FMULP st(1), st(0)
    minimapCheckpointsKernel_0053be5d:
        FLD st(1)
    minimapCheckpointsKernel_0053be5f:
        FXCH st(1)
    minimapCheckpointsKernel_0053be61:
        FST dword ptr [esp + 0x3c]
    minimapCheckpointsKernel_0053be65:
        FXCH st(1)
    minimapCheckpointsKernel_0053be67:
        FMUL st(0), st(3)
    minimapCheckpointsKernel_0053be69:
        FADDP st(4), st(0)
    minimapCheckpointsKernel_0053be6b:
        FLD st(0)
    minimapCheckpointsKernel_0053be6d:
        FMUL st(0), st(6)
    minimapCheckpointsKernel_0053be6f:
        FADDP st(4), st(0)
    minimapCheckpointsKernel_0053be71:
        FXCH st(1)
    minimapCheckpointsKernel_0053be73:
        FCHS
    minimapCheckpointsKernel_0053be75:
        FMUL st(0), st(5)
    minimapCheckpointsKernel_0053be77:
        FADD st(0), st(6)
    minimapCheckpointsKernel_0053be79:
        FXCH st(1)
    minimapCheckpointsKernel_0053be7b:
        FMUL st(0), st(2)
    minimapCheckpointsKernel_0053be7d:
        FADDP st(1), st(0)
    minimapCheckpointsKernel_0053be7f:
        FXCH st(2)
    minimapCheckpointsKernel_0053be81:
        FSTP dword ptr [esp + 0xc4]
    minimapCheckpointsKernel_0053be88:
        MOV edx, dword ptr [esp + 0xc4]
    minimapCheckpointsKernel_0053be8f:
        FXCH st(1)
    minimapCheckpointsKernel_0053be91:
        FSTP dword ptr [esp + 0xc8]
    minimapCheckpointsKernel_0053be98:
        MOV dword ptr [esp + 0x38], edx
    minimapCheckpointsKernel_0053be9c:
        MOV edx, dword ptr [esp + 0xc8]
    minimapCheckpointsKernel_0053bea3:
        MOV dword ptr [esp + 0x3c], edx
    minimapCheckpointsKernel_0053bea7:
        FLD dword ptr [esp]
    minimapCheckpointsKernel_0053beaa:
        FMUL st(2), st(0)
    minimapCheckpointsKernel_0053beac:
        FLD st(2)
    minimapCheckpointsKernel_0053beae:
        FXCH st(3)
    minimapCheckpointsKernel_0053beb0:
        FST dword ptr [esp + 0x40]
    minimapCheckpointsKernel_0053beb4:
        FXCH st(2)
    minimapCheckpointsKernel_0053beb6:
        FMUL st(3), st(0)
    minimapCheckpointsKernel_0053beb8:
        FXCH st(2)
    minimapCheckpointsKernel_0053beba:
        FCHS
    minimapCheckpointsKernel_0053bebc:
        FLD dword ptr [esp + 8]
    minimapCheckpointsKernel_0053bec0:
        FMUL st(0), st(2)
    minimapCheckpointsKernel_0053bec2:
        FLD st(0)
    minimapCheckpointsKernel_0053bec4:
        FXCH st(1)
    minimapCheckpointsKernel_0053bec6:
        FST dword ptr [esp + 0x44]
    minimapCheckpointsKernel_0053beca:
        FXCH st(1)
    minimapCheckpointsKernel_0053becc:
        FMUL st(0), st(6)
    minimapCheckpointsKernel_0053bece:
        FXCH st(2)
    minimapCheckpointsKernel_0053bed0:
        FMUL st(0), st(6)
    minimapCheckpointsKernel_0053bed2:
        FXCH st(5)
    minimapCheckpointsKernel_0053bed4:
        FADD dword ptr [esp + 0x28]
    minimapCheckpointsKernel_0053bed8:
        FADDP st(2), st(0)
    minimapCheckpointsKernel_0053beda:
        FXCH st(4)
    minimapCheckpointsKernel_0053bedc:
        FADD st(0), st(6)
    minimapCheckpointsKernel_0053bede:
        FXCH st(3)
    minimapCheckpointsKernel_0053bee0:
        FMUL st(4), st(0)
    minimapCheckpointsKernel_0053bee2:
        FXCH st(4)
    minimapCheckpointsKernel_0053bee4:
        FADDP st(3), st(0)
    minimapCheckpointsKernel_0053bee6:
        FSTP dword ptr [esp + 0xc4]
    minimapCheckpointsKernel_0053beed:
        MOV edx, dword ptr [esp + 0xc4]
    minimapCheckpointsKernel_0053bef4:
        FXCH st(1)
    minimapCheckpointsKernel_0053bef6:
        FSTP dword ptr [esp + 0xc8]
    minimapCheckpointsKernel_0053befd:
        MOV dword ptr [esp + 0x40], edx
    minimapCheckpointsKernel_0053bf01:
        MOV edx, dword ptr [esp + 0xc8]
    minimapCheckpointsKernel_0053bf08:
        MOV dword ptr [esp + 0x44], edx
    minimapCheckpointsKernel_0053bf0c:
        FLD dword ptr [esp + 0x18]
    minimapCheckpointsKernel_0053bf10:
        FMUL st(0), st(1)
    minimapCheckpointsKernel_0053bf12:
        FLD st(0)
    minimapCheckpointsKernel_0053bf14:
        FXCH st(1)
    minimapCheckpointsKernel_0053bf16:
        FST dword ptr [esp + 0x48]
    minimapCheckpointsKernel_0053bf1a:
        FXCH st(1)
    minimapCheckpointsKernel_0053bf1c:
        FMUL st(0), st(3)
    minimapCheckpointsKernel_0053bf1e:
        FXCH st(1)
    minimapCheckpointsKernel_0053bf20:
        FCHS
    minimapCheckpointsKernel_0053bf22:
        FLD dword ptr [esp + 8]
    minimapCheckpointsKernel_0053bf26:
        FMUL st(0), st(3)
    minimapCheckpointsKernel_0053bf28:
        FLD st(0)
    minimapCheckpointsKernel_0053bf2a:
        FXCH st(1)
    minimapCheckpointsKernel_0053bf2c:
        FST dword ptr [esp + 0x4c]
    minimapCheckpointsKernel_0053bf30:
        FXCH st(1)
    minimapCheckpointsKernel_0053bf32:
        FMUL st(0), st(6)
    minimapCheckpointsKernel_0053bf34:
        FXCH st(2)
    minimapCheckpointsKernel_0053bf36:
        FMUL st(0), st(6)
    minimapCheckpointsKernel_0053bf38:
        FXCH st(3)
    minimapCheckpointsKernel_0053bf3a:
        FADD dword ptr [esp + 0x28]
    minimapCheckpointsKernel_0053bf3e:
        FADDP st(2), st(0)
    minimapCheckpointsKernel_0053bf40:
        FXCH st(2)
    minimapCheckpointsKernel_0053bf42:
        FADD st(0), st(6)
    minimapCheckpointsKernel_0053bf44:
        FXCH st(2)
    minimapCheckpointsKernel_0053bf46:
        FMUL st(0), st(4)
    minimapCheckpointsKernel_0053bf48:
        FADDP st(2), st(0)
    minimapCheckpointsKernel_0053bf4a:
        FSTP dword ptr [esp + 0xc4]
    minimapCheckpointsKernel_0053bf51:
        MOV edx, dword ptr [esp + 0xc4]
    minimapCheckpointsKernel_0053bf58:
        FSTP dword ptr [esp + 0xc8]
    minimapCheckpointsKernel_0053bf5f:
        MOV dword ptr [esp + 0x48], edx
    minimapCheckpointsKernel_0053bf63:
        MOV edx, dword ptr [esp + 0xc8]
    minimapCheckpointsKernel_0053bf6a:
        MOV dword ptr [esp + 0x4c], edx
    minimapCheckpointsKernel_0053bf6e:
        FLD dword ptr [esp + 0x18]
    minimapCheckpointsKernel_0053bf72:
        FMUL st(0), st(1)
    minimapCheckpointsKernel_0053bf74:
        FST dword ptr [esp + 0x50]
    minimapCheckpointsKernel_0053bf78:
        FLD dword ptr [esp + 0x2c]
    minimapCheckpointsKernel_0053bf7c:
        FMULP st(2), st(0)
    minimapCheckpointsKernel_0053bf7e:
        FLD st(0)
    minimapCheckpointsKernel_0053bf80:
        FMUL st(0), st(3)
    minimapCheckpointsKernel_0053bf82:
        FXCH st(2)
    minimapCheckpointsKernel_0053bf84:
        FST dword ptr [esp + 0x54]
    minimapCheckpointsKernel_0053bf88:
        FXCH st(1)
    minimapCheckpointsKernel_0053bf8a:
        FCHS
    minimapCheckpointsKernel_0053bf8c:
        FMUL st(0), st(4)
    minimapCheckpointsKernel_0053bf8e:
        FLD dword ptr [esp + 0x28]
    minimapCheckpointsKernel_0053bf92:
        FADDP st(3), st(0)
    minimapCheckpointsKernel_0053bf94:
        FLD st(1)
    minimapCheckpointsKernel_0053bf96:
        FMULP st(5), st(0)
    minimapCheckpointsKernel_0053bf98:
        FXCH st(4)
    minimapCheckpointsKernel_0053bf9a:
        FADDP st(2), st(0)
    minimapCheckpointsKernel_0053bf9c:
        FXCH st(3)
    minimapCheckpointsKernel_0053bf9e:
        FADDP st(4), st(0)
    minimapCheckpointsKernel_0053bfa0:
        FXCH st(1)
    minimapCheckpointsKernel_0053bfa2:
        FMULP st(2), st(0)
    minimapCheckpointsKernel_0053bfa4:
        FXCH st(1)
    minimapCheckpointsKernel_0053bfa6:
        FADDP st(2), st(0)
    minimapCheckpointsKernel_0053bfa8:
        FSTP dword ptr [esp + 0xc4]
    minimapCheckpointsKernel_0053bfaf:
        MOV edx, dword ptr [esp + 0xc4]
    minimapCheckpointsKernel_0053bfb6:
        FSTP dword ptr [esp + 0xc8]
    minimapCheckpointsKernel_0053bfbd:
        MOV dword ptr [esp + 0x50], edx
    minimapCheckpointsKernel_0053bfc1:
        MOV edx, dword ptr [esp + 0xc8]
    minimapCheckpointsKernel_0053bfc8:
        MOV dword ptr [esp + 0x54], edx
    minimapCheckpointsKernel_0053bfcc:
        LEA edx, [eax + 0x1f4]
    minimapCheckpointsKernel_0053bfd2:
        LEA eax, [eax + 0x204]
    minimapCheckpointsKernel_0053bfd8:
        PUSH eax
    minimapCheckpointsKernel_0053bfd9:
        PUSH esi
    minimapCheckpointsKernel_0053bfda:
        PUSH edx
    minimapCheckpointsKernel_0053bfdb:
        PUSH ecx
    minimapCheckpointsKernel_0053bfdc:
        LEA edx, [esp + 0x60]
    minimapCheckpointsKernel_0053bfe0:
        PUSH edx
    minimapCheckpointsKernel_0053bfe1:
        LEA edx, [esp + 0x5c]
    minimapCheckpointsKernel_0053bfe5:
        PUSH edx
    minimapCheckpointsKernel_0053bfe6:
        LEA ecx, [esp + 0x50]
    minimapCheckpointsKernel_0053bfea:
        LEA edx, [esp + 0x58]
    minimapCheckpointsKernel_0053bfee:
        MOV esi, dword ptr [esp + 0x3c]
    minimapCheckpointsKernel_0053bff2:
        CALL DrawGameGuiQuad
    minimapCheckpointsKernel_0053bff7:
        DEC esi
    minimapCheckpointsKernel_0053bff8:
        TEST esi, esi
    minimapCheckpointsKernel_0053bffa:
        JGE minimapCheckpointsKernel_0053b989
    minimapCheckpointsKernel_0053c000:
        JMP minimapCheckpointsKernel_0053c287
    minimapCheckpointsKernel_0053c005:
        MOV edi, dword ptr [eax + 0x14]
    minimapCheckpointsKernel_0053c008:
        DEC edi
    minimapCheckpointsKernel_0053c009:
        TEST edi, edi
    minimapCheckpointsKernel_0053c00b:
        JL minimapCheckpointsKernel_0053c287
    minimapCheckpointsKernel_0053c011:
        LEA ecx, [ebx + 0x1b0]
    minimapCheckpointsKernel_0053c017:
        LEA edx, [ebx + 0x1b8]
    minimapCheckpointsKernel_0053c01d:
        LEA esi, [ebx + 0x1c8]
    minimapCheckpointsKernel_0053c023:
        MOV dword ptr [esp + 0x1c], edx
    minimapCheckpointsKernel_0053c027:
        LEA edx, [ebx + 0x1c0]
    minimapCheckpointsKernel_0053c02d:
        MOV dword ptr [esp + 0x20], esi
    minimapCheckpointsKernel_0053c031:
        LEA esi, [ebx + 0x1d0]
    minimapCheckpointsKernel_0053c037:
        MOV dword ptr [esp + 0x24], esi
    minimapCheckpointsKernel_0053c03b:
        LEA esi, [edi + edi*4]
    minimapCheckpointsKernel_0053c03e:
        ADD esi, esi
    minimapCheckpointsKernel_0053c040:
        ADD esi, esi
    minimapCheckpointsKernel_0053c042:
        SUB esi, edi
    minimapCheckpointsKernel_0053c044:
        ADD esi, esi
    minimapCheckpointsKernel_0053c046:
        ADD esi, esi
    minimapCheckpointsKernel_0053c048:
        ADD esi, esi
    minimapCheckpointsKernel_0053c04a:
        MOV dword ptr [esp + 0x14], edx
    minimapCheckpointsKernel_0053c04e:
        MOV dword ptr [esp + 4], ecx
    minimapCheckpointsKernel_0053c052:
        MOV dword ptr [esp + 0x10], eax
    minimapCheckpointsKernel_0053c056:
        MOV eax, dword ptr [esp + 0x10]
    minimapCheckpointsKernel_0053c05a:
        MOV edx, dword ptr [eax + 0x18]
    minimapCheckpointsKernel_0053c05d:
        FLD dword ptr [esi + edx + 0x24]
    minimapCheckpointsKernel_0053c061:
        FADD dword ptr [esi + edx + 0x30]
    minimapCheckpointsKernel_0053c065:
        FLD dword ptr [esi + edx + 0x2c]
    minimapCheckpointsKernel_0053c069:
        FADD dword ptr [esi + edx + 0x38]
    minimapCheckpointsKernel_0053c06d:
        FLD dword ptr [minimapLiteral_008fc704]
    minimapCheckpointsKernel_0053c073:
        FMUL st(2), st(0)
    minimapCheckpointsKernel_0053c075:
        FMULP st(1), st(0)
    minimapCheckpointsKernel_0053c077:
        FXCH st(1)
    minimapCheckpointsKernel_0053c079:
        FST dword ptr [esp]
    minimapCheckpointsKernel_0053c07c:
        FXCH st(1)
    minimapCheckpointsKernel_0053c07e:
        FST dword ptr [esp + 8]
    minimapCheckpointsKernel_0053c082:
        FXCH st(1)
    minimapCheckpointsKernel_0053c084:
        FPATAN
    minimapCheckpointsKernel_0053c086:
        MOV ecx, dword ptr [esp + 4]
    minimapCheckpointsKernel_0053c08a:
        FADD dword ptr [ebx + 0x230]
    minimapCheckpointsKernel_0053c090:
        FLD dword ptr [esp]
    minimapCheckpointsKernel_0053c093:
        FXCH st(1)
    minimapCheckpointsKernel_0053c095:
        FSINCOS
    minimapCheckpointsKernel_0053c097:
        FXCH st(2)
    minimapCheckpointsKernel_0053c099:
        FMUL st(0), st(0)
    minimapCheckpointsKernel_0053c09b:
        FLD dword ptr [esp + 8]
    minimapCheckpointsKernel_0053c09f:
        FMUL st(0), st(0)
    minimapCheckpointsKernel_0053c0a1:
        FADDP st(1), st(0)
    minimapCheckpointsKernel_0053c0a3:
        FSQRT
    minimapCheckpointsKernel_0053c0a5:
        FMUL st(2), st(0)
    minimapCheckpointsKernel_0053c0a7:
        FMULP st(1), st(0)
    minimapCheckpointsKernel_0053c0a9:
        FXCH st(1)
    minimapCheckpointsKernel_0053c0ab:
        FMUL dword ptr [ebx + 0x220]
    minimapCheckpointsKernel_0053c0b1:
        FXCH st(1)
    minimapCheckpointsKernel_0053c0b3:
        FMUL dword ptr [ebx + 0x224]
    minimapCheckpointsKernel_0053c0b9:
        FXCH st(1)
    minimapCheckpointsKernel_0053c0bb:
        FADD dword ptr [ebx + 0x228]
    minimapCheckpointsKernel_0053c0c1:
        FSTP dword ptr [esp + 8]
    minimapCheckpointsKernel_0053c0c5:
        FADD dword ptr [ebx + 0x22c]
    minimapCheckpointsKernel_0053c0cb:
        FSTP dword ptr [esp + 0x18]
    minimapCheckpointsKernel_0053c0cf:
        CALL minimapPictureSizeKernel
    minimapCheckpointsKernel_0053c0d4:
        FLD dword ptr [eax]
    minimapCheckpointsKernel_0053c0d6:
        FDIV dword ptr [minimapLiteral_008fc708]
    minimapCheckpointsKernel_0053c0dc:
        FLD dword ptr [eax + 4]
    minimapCheckpointsKernel_0053c0df:
        FLD st(1)
    minimapCheckpointsKernel_0053c0e1:
        FCHS
    minimapCheckpointsKernel_0053c0e3:
        FXCH st(1)
    minimapCheckpointsKernel_0053c0e5:
        FDIV dword ptr [minimapLiteral_008fc708]
    minimapCheckpointsKernel_0053c0eb:
        FLD st(0)
    minimapCheckpointsKernel_0053c0ed:
        FCHS
    minimapCheckpointsKernel_0053c0ef:
        FXCH st(2)
    minimapCheckpointsKernel_0053c0f1:
        FST dword ptr [esp + 0xec]
    minimapCheckpointsKernel_0053c0f8:
        MOV eax, dword ptr [esp + 0xec]
    minimapCheckpointsKernel_0053c0ff:
        FXCH st(2)
    minimapCheckpointsKernel_0053c101:
        FST dword ptr [esp + 0xf0]
    minimapCheckpointsKernel_0053c108:
        MOV edx, dword ptr [esp + 0xf0]
    minimapCheckpointsKernel_0053c10f:
        MOV dword ptr [esp + 0xa4], eax
    minimapCheckpointsKernel_0053c116:
        MOV dword ptr [esp + 0xa8], edx
    minimapCheckpointsKernel_0053c11d:
        FXCH st(2)
    minimapCheckpointsKernel_0053c11f:
        FST dword ptr [esp + 0xe4]
    minimapCheckpointsKernel_0053c126:
        MOV eax, dword ptr [esp + 0xe4]
    minimapCheckpointsKernel_0053c12d:
        FXCH st(1)
    minimapCheckpointsKernel_0053c12f:
        FST dword ptr [esp + 0xe8]
    minimapCheckpointsKernel_0053c136:
        MOV dword ptr [esp + 0xac], eax
    minimapCheckpointsKernel_0053c13d:
        MOV eax, dword ptr [esp + 0xe8]
    minimapCheckpointsKernel_0053c144:
        MOV dword ptr [esp + 0xb0], eax
    minimapCheckpointsKernel_0053c14b:
        FXCH st(3)
    minimapCheckpointsKernel_0053c14d:
        FST dword ptr [esp + 0xdc]
    minimapCheckpointsKernel_0053c154:
        MOV eax, dword ptr [esp + 0xdc]
    minimapCheckpointsKernel_0053c15b:
        FXCH st(3)
    minimapCheckpointsKernel_0053c15d:
        FST dword ptr [esp + 0xe0]
    minimapCheckpointsKernel_0053c164:
        MOV dword ptr [esp + 0xb4], eax
    minimapCheckpointsKernel_0053c16b:
        MOV eax, dword ptr [esp + 0xe0]
    minimapCheckpointsKernel_0053c172:
        MOV dword ptr [esp + 0xb8], eax
    minimapCheckpointsKernel_0053c179:
        FXCH st(3)
    minimapCheckpointsKernel_0053c17b:
        FST dword ptr [esp + 0xd4]
    minimapCheckpointsKernel_0053c182:
        MOV eax, dword ptr [esp + 0xd4]
    minimapCheckpointsKernel_0053c189:
        FXCH st(2)
    minimapCheckpointsKernel_0053c18b:
        FST dword ptr [esp + 0xd8]
    minimapCheckpointsKernel_0053c192:
        MOV dword ptr [esp + 0xbc], eax
    minimapCheckpointsKernel_0053c199:
        MOV eax, dword ptr [esp + 0xd8]
    minimapCheckpointsKernel_0053c1a0:
        MOV dword ptr [esp + 0xc0], eax
    minimapCheckpointsKernel_0053c1a7:
        FLD dword ptr [esp + 8]
    minimapCheckpointsKernel_0053c1ab:
        FLD st(0)
    minimapCheckpointsKernel_0053c1ad:
        FADD st(0), st(3)
    minimapCheckpointsKernel_0053c1af:
        FSTP dword ptr [esp + 0xa4]
    minimapCheckpointsKernel_0053c1b6:
        FADD st(2), st(0)
    minimapCheckpointsKernel_0053c1b8:
        FLD dword ptr [esp + 0x18]
    minimapCheckpointsKernel_0053c1bc:
        FLD st(0)
    minimapCheckpointsKernel_0053c1be:
        FADD st(0), st(3)
    minimapCheckpointsKernel_0053c1c0:
        FSTP dword ptr [esp + 0xa8]
    minimapCheckpointsKernel_0053c1c7:
        FLD st(0)
    minimapCheckpointsKernel_0053c1c9:
        FADD st(0), st(6)
    minimapCheckpointsKernel_0053c1cb:
        FXCH st(4)
    minimapCheckpointsKernel_0053c1cd:
        FSTP dword ptr [esp + 0xac]
    minimapCheckpointsKernel_0053c1d4:
        FADD st(5), st(0)
    minimapCheckpointsKernel_0053c1d6:
        FADDP st(2), st(0)
    minimapCheckpointsKernel_0053c1d8:
        FXCH st(2)
    minimapCheckpointsKernel_0053c1da:
        FSTP dword ptr [esp + 0xb0]
    minimapCheckpointsKernel_0053c1e1:
        FLD st(1)
    minimapCheckpointsKernel_0053c1e3:
        FADD st(0), st(3)
    minimapCheckpointsKernel_0053c1e5:
        FSTP dword ptr [esp + 0xb4]
    minimapCheckpointsKernel_0053c1ec:
        FXCH st(2)
    minimapCheckpointsKernel_0053c1ee:
        FADDP st(1), st(0)
    minimapCheckpointsKernel_0053c1f0:
        FXCH st(2)
    minimapCheckpointsKernel_0053c1f2:
        FSTP dword ptr [esp + 0xb8]
    minimapCheckpointsKernel_0053c1f9:
        FXCH st(1)
    minimapCheckpointsKernel_0053c1fb:
        FSTP dword ptr [esp + 0xbc]
    minimapCheckpointsKernel_0053c202:
        FSTP dword ptr [esp + 0xc0]
    minimapCheckpointsKernel_0053c209:
        MOV ecx, dword ptr [ebx + 0x1b4]
    minimapCheckpointsKernel_0053c20f:
        CALL minimapSelectTexture
    minimapCheckpointsKernel_0053c214:
        MOV eax, 0xff
    minimapCheckpointsKernel_0053c219:
        LEA ecx, [esp + 0xfc]
    minimapCheckpointsKernel_0053c220:
        MOV byte ptr [esp + 0xfc], al
    minimapCheckpointsKernel_0053c227:
        MOV byte ptr [esp + 0xfd], al
    minimapCheckpointsKernel_0053c22e:
        MOV byte ptr [esp + 0xfe], al
    minimapCheckpointsKernel_0053c235:
        MOV byte ptr [esp + 0xff], al
    minimapCheckpointsKernel_0053c23c:
        CALL minimapSetColor
    minimapCheckpointsKernel_0053c241:
        MOV eax, dword ptr [esp + 0x24]
    minimapCheckpointsKernel_0053c245:
        PUSH eax
    minimapCheckpointsKernel_0053c246:
        MOV eax, dword ptr [esp + 0x24]
    minimapCheckpointsKernel_0053c24a:
        PUSH eax
    minimapCheckpointsKernel_0053c24b:
        MOV eax, dword ptr [esp + 0x1c]
    minimapCheckpointsKernel_0053c24f:
        PUSH eax
    minimapCheckpointsKernel_0053c250:
        MOV eax, dword ptr [esp + 0x28]
    minimapCheckpointsKernel_0053c254:
        PUSH eax
    minimapCheckpointsKernel_0053c255:
        LEA eax, [esp + 0xcc]
    minimapCheckpointsKernel_0053c25c:
        PUSH eax
    minimapCheckpointsKernel_0053c25d:
        LEA eax, [esp + 0xc8]
    minimapCheckpointsKernel_0053c264:
        PUSH eax
    minimapCheckpointsKernel_0053c265:
        LEA ecx, [esp + 0xbc]
    minimapCheckpointsKernel_0053c26c:
        LEA edx, [esp + 0xc4]
    minimapCheckpointsKernel_0053c273:
        CALL DrawGameGuiQuad
    minimapCheckpointsKernel_0053c278:
        ADD esi, 0xffffff68
    minimapCheckpointsKernel_0053c27e:
        DEC edi
    minimapCheckpointsKernel_0053c27f:
        TEST edi, edi
    minimapCheckpointsKernel_0053c281:
        JGE minimapCheckpointsKernel_0053c056
    minimapCheckpointsKernel_0053c287:
        ADD esp, 0x104
    minimapCheckpointsKernel_0053c28d:
        POP ebx
    minimapCheckpointsKernel_0053c28e:
        POP esi
    minimapCheckpointsKernel_0053c28f:
        POP edi
    minimapCheckpointsKernel_0053c290:
        MOV esp, ebp
    minimapCheckpointsKernel_0053c292:
        POP ebp
    minimapCheckpointsKernel_0053c293:
        RET 4
    minimapCheckpointsKernel_0053c296:
        FLD dword ptr [minimapLiteral_008fc710]
    minimapCheckpointsKernel_0053c29c:
        FLD dword ptr [minimapLiteral_008fc710]
    minimapCheckpointsKernel_0053c2a2:
        FLD dword ptr [minimapLiteral_008fc710]
    minimapCheckpointsKernel_0053c2a8:
        JMP minimapCheckpointsKernel_0053bcf8
    minimapCheckpointsKernel_0053c2ad:
        FSTP st(3)
    minimapCheckpointsKernel_0053c2af:
        FSTP st(0)
    minimapCheckpointsKernel_0053c2b1:
        FSTP st(0)
    minimapCheckpointsKernel_0053c2b3:
        FLD dword ptr [minimapLiteral_008fc710]
    minimapCheckpointsKernel_0053c2b9:
        JMP minimapCheckpointsKernel_0053bdcb
    minimapCheckpointsKernel_0053c2be:
        FSTP st(1)
    minimapCheckpointsKernel_0053c2c0:
        FSTP st(0)
    minimapCheckpointsKernel_0053c2c2:
        JMP minimapCheckpointsKernel_0053bd6c
    }
}
__declspec(naked) void __fastcall minimapPlayersKernel(NativeMinimapRecord*,MinimapFrameLifetime*,NativeMinimapMetrics*) { //0053c2c8
    __asm {
    minimapPlayersKernel_0053c2c8:
        PUSH ebp
    minimapPlayersKernel_0053c2c9:
        MOV ebp, esp
    minimapPlayersKernel_0053c2cb:
        PUSH -1
    minimapPlayersKernel_0053c2cd:
        PUSH 0
    minimapPlayersKernel_0053c2d2:
        MOV eax, 0
    minimapPlayersKernel_0053c2d8:
        PUSH eax
    minimapPlayersKernel_0053c2d9:
    minimapPlayersKernel_0053c2e0:
        SUB esp, 0x150
        MOV dword ptr [ebp - 0x140], edx
    minimapPlayersKernel_0053c2e6:
        MOV dword ptr [ebp - 0x10], esp
    minimapPlayersKernel_0053c2e9:
        MOV dword ptr [ebp - 0x30], edi
    minimapPlayersKernel_0053c2ec:
        MOV dword ptr [ebp - 0x2c], esi
    minimapPlayersKernel_0053c2ef:
        MOV dword ptr [ebp - 0x28], ebx
    minimapPlayersKernel_0053c2f2:
        MOV dword ptr [ebp - 0x1c], ecx
    minimapPlayersKernel_0053c2f5:
        PUSHFD
        PUSHAD
        MOV edi, dword ptr [ebp - 0x140]
        MOV byte ptr [edi + 0x138], 1
        LEA esi, [ebp - 0x138]
        MOV ecx, 0x4e
        CLD
        REP MOVSD
        POPAD
        POPFD
        CALL SelectedGameHudVehicle
    minimapPlayersKernel_0053c2fa:
        MOV dword ptr [ebp - 0x24], eax
    minimapPlayersKernel_0053c2fd:
        MOV eax, dword ptr [ebp - 0x1c]
    minimapPlayersKernel_0053c300:
        MOV edx, dword ptr [eax + 0x180]
    minimapPlayersKernel_0053c306:
        CMP edx, -1
    minimapPlayersKernel_0053c309:
        JE minimapPlayersKernel_0053c626
    minimapPlayersKernel_0053c30f:
        XOR esi, esi
    minimapPlayersKernel_0053c311:
        PUSHFD
        PUSHAD
        MOV edi, dword ptr [ebp - 0x140]
        MOV byte ptr [edi + 0x138], 1
        LEA esi, [ebp - 0x138]
        MOV ecx, 0x4e
        CLD
        REP MOVSD
        POPAD
        POPFD
        CALL minimapActiveCount
    minimapPlayersKernel_0053c316:
        TEST eax, eax
    minimapPlayersKernel_0053c318:
        JLE minimapPlayersKernel_0053c626
    minimapPlayersKernel_0053c31e:
        MOV ecx, esi
    minimapPlayersKernel_0053c320:
        PUSHFD
        PUSHAD
        MOV edi, dword ptr [ebp - 0x140]
        MOV byte ptr [edi + 0x138], 1
        LEA esi, [ebp - 0x138]
        MOV ecx, 0x4e
        CLD
        REP MOVSD
        POPAD
        POPFD
        CALL minimapActivePlayer
    minimapPlayersKernel_0053c325:
        MOV ecx, eax
    minimapPlayersKernel_0053c327:
        PUSHFD
        PUSHAD
        MOV edi, dword ptr [ebp - 0x140]
        MOV byte ptr [edi + 0x138], 1
        LEA esi, [ebp - 0x138]
        MOV ecx, 0x4e
        CLD
        REP MOVSD
        POPAD
        POPFD
        CALL minimapPlayerVehicle
    minimapPlayersKernel_0053c32c:
        MOV edx, dword ptr [ebp - 0x24]
    minimapPlayersKernel_0053c32f:
        CMP edx, eax
    minimapPlayersKernel_0053c331:
        JE minimapPlayersKernel_0053c618
    minimapPlayersKernel_0053c337:
        MOV ecx, esi
    minimapPlayersKernel_0053c339:
        PUSHFD
        PUSHAD
        MOV edi, dword ptr [ebp - 0x140]
        MOV byte ptr [edi + 0x138], 1
        LEA esi, [ebp - 0x138]
        MOV ecx, 0x4e
        CLD
        REP MOVSD
        POPAD
        POPFD
        CALL minimapActivePlayer
    minimapPlayersKernel_0053c33e:
        MOV ecx, eax
    minimapPlayersKernel_0053c340:
        PUSHFD
        PUSHAD
        MOV edi, dword ptr [ebp - 0x140]
        MOV byte ptr [edi + 0x138], 1
        LEA esi, [ebp - 0x138]
        MOV ecx, 0x4e
        CLD
        REP MOVSD
        POPAD
        POPFD
        CALL minimapPlayerVehicle
    minimapPlayersKernel_0053c345:
        MOV ebx, dword ptr [eax]
    minimapPlayersKernel_0053c347:
        LEA edx, [ebp - 0x134]
    minimapPlayersKernel_0053c34d:
        MOV ecx, eax
    minimapPlayersKernel_0053c34f:
        PUSH edx
    minimapPlayersKernel_0053c350:
        PUSHFD
        PUSHAD
        MOV edi, dword ptr [ebp - 0x140]
        MOV byte ptr [edi + 0x138], 1
        LEA esi, [ebp - 0x138]
        MOV ecx, 0x4e
        CLD
        REP MOVSD
        POPAD
        POPFD
        CALL dword ptr [ebx]
    minimapPlayersKernel_0053c352:
        MOV eax, dword ptr [ebp - 0x110]
    minimapPlayersKernel_0053c358:
        MOV edx, dword ptr [ebp - 0x10c]
    minimapPlayersKernel_0053c35e:
        MOV ebx, dword ptr [ebp - 0x108]
    minimapPlayersKernel_0053c364:
        MOV dword ptr [ebp - 0x68], eax
    minimapPlayersKernel_0053c367:
        LEA edi, [ebp - 0x68]
    minimapPlayersKernel_0053c36a:
        MOV eax, dword ptr [ebp + 8]
    minimapPlayersKernel_0053c36d:
        MOV dword ptr [ebp - 0x64], edx
    minimapPlayersKernel_0053c370:
        LEA edx, [ebp - 0x40]
    minimapPlayersKernel_0053c373:
        MOV ecx, dword ptr [ebp - 0x1c]
    minimapPlayersKernel_0053c376:
        MOV dword ptr [ebp - 0x60], ebx
    minimapPlayersKernel_0053c379:
        PUSH edi
    minimapPlayersKernel_0053c37a:
        PUSH eax
    minimapPlayersKernel_0053c37b:
        PUSH edx
    minimapPlayersKernel_0053c37c:
        PUSHFD
        PUSHAD
        MOV edi, dword ptr [ebp - 0x140]
        MOV byte ptr [edi + 0x138], 1
        LEA esi, [ebp - 0x138]
        MOV ecx, 0x4e
        CLD
        REP MOVSD
        POPAD
        POPFD
        CALL minimapProjectKernel
    minimapPlayersKernel_0053c381:
        FLD dword ptr [ebp - 0x40]
    minimapPlayersKernel_0053c384:
        FST dword ptr [ebp - 0x18]
    minimapPlayersKernel_0053c387:
        FLD dword ptr [ebp - 0x3c]
    minimapPlayersKernel_0053c38a:
        FXCH st(1)
    minimapPlayersKernel_0053c38c:
        FMUL st(0), st(0)
    minimapPlayersKernel_0053c38e:
        FXCH st(1)
    minimapPlayersKernel_0053c390:
        FST dword ptr [ebp - 0x14]
    minimapPlayersKernel_0053c393:
        FMUL st(0), st(0)
    minimapPlayersKernel_0053c395:
        FADDP st(1), st(0)
    minimapPlayersKernel_0053c397:
        FSQRT
    minimapPlayersKernel_0053c399:
        FCOMP dword ptr [minimapLiteral_008fc720]
    minimapPlayersKernel_0053c39f:
        FNSTSW ax
    minimapPlayersKernel_0053c3a1:
        SAHF
    minimapPlayersKernel_0053c3a2:
        JA minimapPlayersKernel_0053c618
    minimapPlayersKernel_0053c3a8:
        FLD dword ptr [ebp - 0x18]
    minimapPlayersKernel_0053c3ab:
        MOV edx, dword ptr [ebp + 8]
    minimapPlayersKernel_0053c3ae:
        FMUL dword ptr [edx + 0x24]
    minimapPlayersKernel_0053c3b1:
        FST dword ptr [ebp - 0x18]
    minimapPlayersKernel_0053c3b4:
        FSTP dword ptr [ebp - 0x40]
    minimapPlayersKernel_0053c3b7:
        FLD dword ptr [ebp - 0x14]
    minimapPlayersKernel_0053c3ba:
        FMUL dword ptr [edx + 0x28]
    minimapPlayersKernel_0053c3bd:
        FST dword ptr [ebp - 0x14]
    minimapPlayersKernel_0053c3c0:
        FSTP dword ptr [ebp - 0x3c]
    minimapPlayersKernel_0053c3c3:
        FLD dword ptr [ebp - 0x11c]
    minimapPlayersKernel_0053c3c9:
        FLD dword ptr [ebp - 0x114]
    minimapPlayersKernel_0053c3cf:
        FCHS
    minimapPlayersKernel_0053c3d1:
        FLD st(1)
    minimapPlayersKernel_0053c3d3:
        FMUL st(0), st(0)
    minimapPlayersKernel_0053c3d5:
        FLD st(1)
    minimapPlayersKernel_0053c3d7:
        FMUL st(0), st(0)
    minimapPlayersKernel_0053c3d9:
        FADDP st(1), st(0)
    minimapPlayersKernel_0053c3db:
        FSQRT
    minimapPlayersKernel_0053c3dd:
        FLD dword ptr [minimapLiteral_008fc724]
    minimapPlayersKernel_0053c3e3:
        FCOM st(1)
    minimapPlayersKernel_0053c3e5:
        FNSTSW ax
    minimapPlayersKernel_0053c3e7:
        SAHF
    minimapPlayersKernel_0053c3e8:
        JE minimapPlayersKernel_0053c9e6
    minimapPlayersKernel_0053c3ee:
        FSTP st(0)
    minimapPlayersKernel_0053c3f0:
        FDIV st(2), st(0)
    minimapPlayersKernel_0053c3f2:
        FDIVP st(1), st(0)
    minimapPlayersKernel_0053c3f4:
        FPATAN
    minimapPlayersKernel_0053c3f6:
        MOV eax, dword ptr [ebp + 8]
    minimapPlayersKernel_0053c3f9:
        MOV edx, dword ptr [ebp - 0x1c]
    minimapPlayersKernel_0053c3fc:
        FADD dword ptr [eax + 0x10]
    minimapPlayersKernel_0053c3ff:
        LEA ebx, [edx + 0x17c]
    minimapPlayersKernel_0053c405:
        MOV ecx, ebx
    minimapPlayersKernel_0053c407:
        FSTP dword ptr [ebp - 0x20]
    minimapPlayersKernel_0053c40a:
        FLD dword ptr [ebp - 0x18]
    minimapPlayersKernel_0053c40d:
        FADD dword ptr [eax + 0x1c]
    minimapPlayersKernel_0053c410:
        FLD dword ptr [ebp - 0x14]
    minimapPlayersKernel_0053c413:
        FADD dword ptr [eax + 0x20]
    minimapPlayersKernel_0053c416:
        FXCH st(1)
    minimapPlayersKernel_0053c418:
        FSTP dword ptr [ebp - 0x104]
    minimapPlayersKernel_0053c41e:
        FSTP dword ptr [ebp - 0x100]
    minimapPlayersKernel_0053c424:
        PUSHFD
        PUSHAD
        MOV edi, dword ptr [ebp - 0x140]
        MOV byte ptr [edi + 0x138], 1
        LEA esi, [ebp - 0x138]
        MOV ecx, 0x4e
        CLD
        REP MOVSD
        POPAD
        POPFD
        CALL minimapPictureSizeKernel
    minimapPlayersKernel_0053c429:
        MOV edi, dword ptr [ebp - 0x1c]
    minimapPlayersKernel_0053c42c:
        MOV edx, dword ptr [ebp + 8]
    minimapPlayersKernel_0053c42f:
        MOV dword ptr [ebp - 0xfc], edi
    minimapPlayersKernel_0053c435:
        MOV dword ptr [ebp - 0xf8], edx
    minimapPlayersKernel_0053c43b:
        MOV dword ptr [ebp - 0xf4], ebx
    minimapPlayersKernel_0053c441:
        LEA ebx, [ebp - 0x104]
    minimapPlayersKernel_0053c447:
        MOV edx, dword ptr [edi + 0x1a4]
    minimapPlayersKernel_0053c44d:
        MOV dword ptr [ebp - 0xf0], ebx
    minimapPlayersKernel_0053c453:
        MOV dword ptr [ebp - 0xec], eax
    minimapPlayersKernel_0053c459:
        FLD dword ptr [ebp - 0x20]
    minimapPlayersKernel_0053c45c:
        FST dword ptr [ebp - 0xe8]
    minimapPlayersKernel_0053c462:
        FSINCOS
    minimapPlayersKernel_0053c464:
        MOV dword ptr [ebp - 0xe4], edx
    minimapPlayersKernel_0053c46a:
        FLD dword ptr [eax]
    minimapPlayersKernel_0053c46c:
        FDIV dword ptr [minimapLiteral_008fc728]
    minimapPlayersKernel_0053c472:
        FLD dword ptr [eax + 4]
    minimapPlayersKernel_0053c475:
        FLD st(1)
    minimapPlayersKernel_0053c477:
        FCHS
    minimapPlayersKernel_0053c479:
        FXCH st(1)
    minimapPlayersKernel_0053c47b:
        FDIV dword ptr [minimapLiteral_008fc728]
    minimapPlayersKernel_0053c481:
        FLD st(0)
    minimapPlayersKernel_0053c483:
        FCHS
    minimapPlayersKernel_0053c485:
        FXCH st(2)
    minimapPlayersKernel_0053c487:
        FST dword ptr [ebp - 0xd8]
    minimapPlayersKernel_0053c48d:
        FLD st(0)
    minimapPlayersKernel_0053c48f:
        FMUL st(0), st(5)
    minimapPlayersKernel_0053c491:
        FXCH st(3)
    minimapPlayersKernel_0053c493:
        FST dword ptr [ebp - 0x14]
    minimapPlayersKernel_0053c496:
        FLD st(0)
    minimapPlayersKernel_0053c498:
        FMUL st(0), st(7)
    minimapPlayersKernel_0053c49a:
        FXCH st(1)
    minimapPlayersKernel_0053c49c:
        FST dword ptr [ebp - 0xd4]
    minimapPlayersKernel_0053c4a2:
        FXCH st(2)
    minimapPlayersKernel_0053c4a4:
        FST dword ptr [ebp - 0xd0]
    minimapPlayersKernel_0053c4aa:
        FXCH st(3)
    minimapPlayersKernel_0053c4ac:
        FST dword ptr [ebp - 0xcc]
    minimapPlayersKernel_0053c4b2:
        FXCH st(5)
    minimapPlayersKernel_0053c4b4:
        FST dword ptr [ebp - 0xc8]
    minimapPlayersKernel_0053c4ba:
        FXCH st(5)
    minimapPlayersKernel_0053c4bc:
        FST dword ptr [ebp - 0xc4]
    minimapPlayersKernel_0053c4c2:
        FXCH st(5)
    minimapPlayersKernel_0053c4c4:
        FST dword ptr [ebp - 0xc0]
    minimapPlayersKernel_0053c4ca:
        FXCH st(2)
    minimapPlayersKernel_0053c4cc:
        FST dword ptr [ebp - 0xbc]
    minimapPlayersKernel_0053c4d2:
        FMUL st(0), st(6)
    minimapPlayersKernel_0053c4d4:
        FXCH st(4)
    minimapPlayersKernel_0053c4d6:
        FADD dword ptr [ebp - 0x104]
    minimapPlayersKernel_0053c4dc:
        FADDP st(1), st(0)
    minimapPlayersKernel_0053c4de:
        FLD st(2)
    minimapPlayersKernel_0053c4e0:
        FCHS
    minimapPlayersKernel_0053c4e2:
        FMUL st(0), st(7)
    minimapPlayersKernel_0053c4e4:
        FADD dword ptr [ebp - 0x100]
    minimapPlayersKernel_0053c4ea:
        FADDP st(4), st(0)
    minimapPlayersKernel_0053c4ec:
        FSTP dword ptr [ebp - 0x5c]
    minimapPlayersKernel_0053c4ef:
        MOV eax, dword ptr [ebp - 0x5c]
    minimapPlayersKernel_0053c4f2:
        FLD st(1)
    minimapPlayersKernel_0053c4f4:
        FXCH st(3)
    minimapPlayersKernel_0053c4f6:
        FSTP dword ptr [ebp - 0x58]
    minimapPlayersKernel_0053c4f9:
        FXCH st(2)
    minimapPlayersKernel_0053c4fb:
        FMUL st(0), st(4)
    minimapPlayersKernel_0053c4fd:
        FLD st(3)
    minimapPlayersKernel_0053c4ff:
        MOV dword ptr [ebp - 0xd8], eax
    minimapPlayersKernel_0053c505:
        MOV eax, dword ptr [ebp - 0x58]
    minimapPlayersKernel_0053c508:
        FMUL st(0), st(6)
    minimapPlayersKernel_0053c50a:
        MOV dword ptr [ebp - 0xd4], eax
    minimapPlayersKernel_0053c510:
        MOV eax, dword ptr [ebp - 0xf0]
    minimapPlayersKernel_0053c516:
        FXCH st(2)
    minimapPlayersKernel_0053c518:
        FCHS
    minimapPlayersKernel_0053c51a:
        FXCH st(1)
    minimapPlayersKernel_0053c51c:
        FADD dword ptr [eax]
    minimapPlayersKernel_0053c51e:
        FADDP st(2), st(0)
    minimapPlayersKernel_0053c520:
        FMUL st(0), st(5)
    minimapPlayersKernel_0053c522:
        FADD dword ptr [eax + 4]
    minimapPlayersKernel_0053c525:
        FLD st(3)
    minimapPlayersKernel_0053c527:
        FMUL st(0), st(5)
    minimapPlayersKernel_0053c529:
        FADDP st(1), st(0)
    minimapPlayersKernel_0053c52b:
        FLD st(3)
    minimapPlayersKernel_0053c52d:
        FMUL st(0), st(6)
    minimapPlayersKernel_0053c52f:
        FXCH st(2)
    minimapPlayersKernel_0053c531:
        FSTP dword ptr [ebp - 0x5c]
    minimapPlayersKernel_0053c534:
        MOV eax, dword ptr [ebp - 0x5c]
    minimapPlayersKernel_0053c537:
        FLD st(2)
    minimapPlayersKernel_0053c539:
        FXCH st(1)
    minimapPlayersKernel_0053c53b:
        FSTP dword ptr [ebp - 0x58]
    minimapPlayersKernel_0053c53e:
        FMUL st(0), st(4)
    minimapPlayersKernel_0053c540:
        FXCH st(3)
    minimapPlayersKernel_0053c542:
        FMUL st(0), st(4)
    minimapPlayersKernel_0053c544:
        MOV dword ptr [ebp - 0xd0], eax
    minimapPlayersKernel_0053c54a:
        MOV eax, dword ptr [ebp - 0x58]
    minimapPlayersKernel_0053c54d:
        FLD st(2)
    minimapPlayersKernel_0053c54f:
        MOV dword ptr [ebp - 0xcc], eax
    minimapPlayersKernel_0053c555:
        MOV eax, dword ptr [ebp - 0xf0]
    minimapPlayersKernel_0053c55b:
        FMUL st(0), st(5)
    minimapPlayersKernel_0053c55d:
        FXCH st(4)
    minimapPlayersKernel_0053c55f:
        FADD dword ptr [eax]
    minimapPlayersKernel_0053c561:
        FADDP st(2), st(0)
    minimapPlayersKernel_0053c563:
        FLD st(2)
    minimapPlayersKernel_0053c565:
        FCHS
    minimapPlayersKernel_0053c567:
        FMUL st(0), st(6)
    minimapPlayersKernel_0053c569:
        FXCH st(3)
    minimapPlayersKernel_0053c56b:
        FCHS
    minimapPlayersKernel_0053c56d:
        FXCH st(3)
    minimapPlayersKernel_0053c56f:
        FADD dword ptr [eax + 4]
    minimapPlayersKernel_0053c572:
        FADDP st(1), st(0)
    minimapPlayersKernel_0053c574:
        FXCH st(2)
    minimapPlayersKernel_0053c576:
        FMUL st(0), st(5)
    minimapPlayersKernel_0053c578:
        FXCH st(1)
    minimapPlayersKernel_0053c57a:
        FSTP dword ptr [ebp - 0x5c]
    minimapPlayersKernel_0053c57d:
        MOV eax, dword ptr [ebp - 0x5c]
    minimapPlayersKernel_0053c580:
        FXCH st(1)
    minimapPlayersKernel_0053c582:
        FSTP dword ptr [ebp - 0x58]
    minimapPlayersKernel_0053c585:
        MOV dword ptr [ebp - 0xc8], eax
    minimapPlayersKernel_0053c58b:
        MOV eax, dword ptr [ebp - 0x58]
    minimapPlayersKernel_0053c58e:
        MOV dword ptr [ebp - 0xc4], eax
    minimapPlayersKernel_0053c594:
        MOV eax, dword ptr [ebp - 0xf0]
    minimapPlayersKernel_0053c59a:
        FXCH st(1)
    minimapPlayersKernel_0053c59c:
        FADD dword ptr [eax]
    minimapPlayersKernel_0053c59e:
        FLD dword ptr [ebp - 0x14]
    minimapPlayersKernel_0053c5a1:
        FLD st(0)
    minimapPlayersKernel_0053c5a3:
        FMULP st(5), st(0)
    minimapPlayersKernel_0053c5a5:
        FXCH st(4)
    minimapPlayersKernel_0053c5a7:
        FADDP st(1), st(0)
    minimapPlayersKernel_0053c5a9:
        FXCH st(2)
    minimapPlayersKernel_0053c5ab:
        FMULP st(3), st(0)
    minimapPlayersKernel_0053c5ad:
        FADD dword ptr [eax + 4]
    minimapPlayersKernel_0053c5b0:
        FADDP st(2), st(0)
    minimapPlayersKernel_0053c5b2:
        FSTP dword ptr [ebp - 0x5c]
    minimapPlayersKernel_0053c5b5:
        MOV eax, dword ptr [ebp - 0x5c]
    minimapPlayersKernel_0053c5b8:
        FSTP dword ptr [ebp - 0x58]
    minimapPlayersKernel_0053c5bb:
        MOV dword ptr [ebp - 0xc0], eax
    minimapPlayersKernel_0053c5c1:
        MOV eax, dword ptr [ebp - 0x58]
    minimapPlayersKernel_0053c5c4:
        MOV dword ptr [ebp - 0xbc], eax
    minimapPlayersKernel_0053c5ca:
        MOV eax, dword ptr [ebp - 0xf4]
    minimapPlayersKernel_0053c5d0:
        MOV ecx, dword ptr [eax + 4]
    minimapPlayersKernel_0053c5d3:
        PUSHFD
        PUSHAD
        MOV edi, dword ptr [ebp - 0x140]
        MOV byte ptr [edi + 0x138], 1
        LEA esi, [ebp - 0x138]
        MOV ecx, 0x4e
        CLD
        REP MOVSD
        POPAD
        POPFD
        CALL minimapSelectTexture
    minimapPlayersKernel_0053c5d8:
        LEA ecx, [ebp - 0xe4]
    minimapPlayersKernel_0053c5de:
        PUSHFD
        PUSHAD
        MOV edi, dword ptr [ebp - 0x140]
        MOV byte ptr [edi + 0x138], 1
        LEA esi, [ebp - 0x138]
        MOV ecx, 0x4e
        CLD
        REP MOVSD
        POPAD
        POPFD
        CALL minimapSetColor
    minimapPlayersKernel_0053c5e3:
        MOV eax, dword ptr [ebp - 0xf4]
    minimapPlayersKernel_0053c5e9:
        LEA edx, [eax + 8]
    minimapPlayersKernel_0053c5ec:
        LEA edi, [eax + 0x10]
    minimapPlayersKernel_0053c5ef:
        LEA ebx, [eax + 0x18]
    minimapPlayersKernel_0053c5f2:
        ADD eax, 0x20
    minimapPlayersKernel_0053c5f5:
        LEA ecx, [ebp - 0xd8]
    minimapPlayersKernel_0053c5fb:
        PUSH eax
    minimapPlayersKernel_0053c5fc:
        LEA eax, [ebp - 0xc0]
    minimapPlayersKernel_0053c602:
        PUSH ebx
    minimapPlayersKernel_0053c603:
        PUSH edi
    minimapPlayersKernel_0053c604:
        PUSH edx
    minimapPlayersKernel_0053c605:
        LEA edx, [ebp - 0xd0]
    minimapPlayersKernel_0053c60b:
        PUSH eax
    minimapPlayersKernel_0053c60c:
        LEA eax, [ebp - 0xc8]
    minimapPlayersKernel_0053c612:
        PUSH eax
    minimapPlayersKernel_0053c613:
        PUSHFD
        PUSHAD
        MOV edi, dword ptr [ebp - 0x140]
        MOV byte ptr [edi + 0x138], 1
        LEA esi, [ebp - 0x138]
        MOV ecx, 0x4e
        CLD
        REP MOVSD
        POPAD
        POPFD
        CALL DrawGameGuiQuad
    minimapPlayersKernel_0053c618:
        INC esi
    minimapPlayersKernel_0053c619:
        PUSHFD
        PUSHAD
        MOV edi, dword ptr [ebp - 0x140]
        MOV byte ptr [edi + 0x138], 1
        LEA esi, [ebp - 0x138]
        MOV ecx, 0x4e
        CLD
        REP MOVSD
        POPAD
        POPFD
        CALL minimapActiveCount
    minimapPlayersKernel_0053c61e:
        CMP esi, eax
    minimapPlayersKernel_0053c620:
        JL minimapPlayersKernel_0053c31e
    minimapPlayersKernel_0053c626:
        PUSH eax
        MOV eax, dword ptr [minimapDefaultAllocator]
        MOV edx, dword ptr [eax]
        POP eax
    minimapPlayersKernel_0053c62c:
        MOV eax, 0
    minimapPlayersKernel_0053c631:
        MOV dword ptr [ebp - 0xb0], eax
    minimapPlayersKernel_0053c637:
        MOV dword ptr [ebp - 0xb4], eax
    minimapPlayersKernel_0053c63d:
        MOV dword ptr [ebp - 0xb8], eax
    minimapPlayersKernel_0053c643:
        MOV dword ptr [ebp - 0xac], edx
    minimapPlayersKernel_0053c649:
        MOV dword ptr [ebp - 4], 0
    minimapPlayersKernel_0053c650:
        LEA ecx, [ebp - 0xb8]
    minimapPlayersKernel_0053c656:
        PUSHFD
        PUSHAD
        MOV edi, dword ptr [ebp - 0x140]
        MOV byte ptr [edi + 0x138], 1
        LEA esi, [ebp - 0x138]
        MOV ecx, 0x4e
        CLD
        REP MOVSD
        POPAD
        POPFD
        CALL minimapTrafficTransforms
    minimapPlayersKernel_0053c65b:
        XOR edi, edi
    minimapPlayersKernel_0053c65d:
        CMP dword ptr [ebp - 0xb4], 0
    minimapPlayersKernel_0053c664:
        JLE minimapPlayersKernel_0053c91e
    minimapPlayersKernel_0053c66a:
        LEA ebx, [edi + edi]
    minimapPlayersKernel_0053c66d:
        ADD ebx, ebx
    minimapPlayersKernel_0053c66f:
        SUB ebx, edi
    minimapPlayersKernel_0053c671:
        LEA esi, [edi + ebx*4]
    minimapPlayersKernel_0053c674:
        MOV ebx, dword ptr [ebp - 0xb0]
    minimapPlayersKernel_0053c67a:
        MOV eax, dword ptr [ebx + esi*4 + 0x24]
    minimapPlayersKernel_0053c67e:
        MOV dword ptr [ebp - 0x54], eax
    minimapPlayersKernel_0053c681:
        MOV edx, dword ptr [ebx + esi*4 + 0x28]
    minimapPlayersKernel_0053c685:
        MOV ecx, dword ptr [ebp - 0x1c]
    minimapPlayersKernel_0053c688:
        MOV dword ptr [ebp - 0x50], edx
    minimapPlayersKernel_0053c68b:
        MOV eax, dword ptr [ebx + esi*4 + 0x2c]
    minimapPlayersKernel_0053c68f:
        LEA edx, [ebp - 0x38]
    minimapPlayersKernel_0053c692:
        MOV dword ptr [ebp - 0x4c], eax
    minimapPlayersKernel_0053c695:
        LEA eax, [ebp - 0x54]
    minimapPlayersKernel_0053c698:
        PUSH eax
    minimapPlayersKernel_0053c699:
        MOV eax, dword ptr [ebp + 8]
    minimapPlayersKernel_0053c69c:
        PUSH eax
    minimapPlayersKernel_0053c69d:
        PUSH edx
    minimapPlayersKernel_0053c69e:
        PUSHFD
        PUSHAD
        MOV edi, dword ptr [ebp - 0x140]
        MOV byte ptr [edi + 0x138], 1
        LEA esi, [ebp - 0x138]
        MOV ecx, 0x4e
        CLD
        REP MOVSD
        POPAD
        POPFD
        CALL minimapProjectKernel
    minimapPlayersKernel_0053c6a3:
        FLD dword ptr [ebp - 0x38]
    minimapPlayersKernel_0053c6a6:
        FST dword ptr [ebp - 0x14]
    minimapPlayersKernel_0053c6a9:
        FLD dword ptr [ebp - 0x34]
    minimapPlayersKernel_0053c6ac:
        FXCH st(1)
    minimapPlayersKernel_0053c6ae:
        FMUL st(0), st(0)
    minimapPlayersKernel_0053c6b0:
        FXCH st(1)
    minimapPlayersKernel_0053c6b2:
        FST dword ptr [ebp - 0x18]
    minimapPlayersKernel_0053c6b5:
        FMUL st(0), st(0)
    minimapPlayersKernel_0053c6b7:
        FADDP st(1), st(0)
    minimapPlayersKernel_0053c6b9:
        FSQRT
    minimapPlayersKernel_0053c6bb:
        FCOMP dword ptr [minimapLiteral_008fc720]
    minimapPlayersKernel_0053c6c1:
        FNSTSW ax
    minimapPlayersKernel_0053c6c3:
        SAHF
    minimapPlayersKernel_0053c6c4:
        JA minimapPlayersKernel_0053c911
    minimapPlayersKernel_0053c6ca:
        MOV edx, dword ptr [ebp + 8]
    minimapPlayersKernel_0053c6cd:
        FLD dword ptr [ebp - 0x14]
    minimapPlayersKernel_0053c6d0:
        FMUL dword ptr [edx + 0x24]
    minimapPlayersKernel_0053c6d3:
        FST dword ptr [ebp - 0x14]
    minimapPlayersKernel_0053c6d6:
        FSTP dword ptr [ebp - 0x38]
    minimapPlayersKernel_0053c6d9:
        FLD dword ptr [ebp - 0x18]
    minimapPlayersKernel_0053c6dc:
        FMUL dword ptr [edx + 0x28]
    minimapPlayersKernel_0053c6df:
        FST dword ptr [ebp - 0x18]
    minimapPlayersKernel_0053c6e2:
        FSTP dword ptr [ebp - 0x34]
    minimapPlayersKernel_0053c6e5:
        FLD dword ptr [ebx + esi*4 + 0x18]
    minimapPlayersKernel_0053c6e9:
        FLD dword ptr [ebx + esi*4 + 0x20]
    minimapPlayersKernel_0053c6ed:
        FCHS
    minimapPlayersKernel_0053c6ef:
        FLD st(1)
    minimapPlayersKernel_0053c6f1:
        FMUL st(0), st(0)
    minimapPlayersKernel_0053c6f3:
        FLD st(1)
    minimapPlayersKernel_0053c6f5:
        FMUL st(0), st(0)
    minimapPlayersKernel_0053c6f7:
        FADDP st(1), st(0)
    minimapPlayersKernel_0053c6f9:
        FSQRT
    minimapPlayersKernel_0053c6fb:
        FLD dword ptr [minimapLiteral_008fc724]
    minimapPlayersKernel_0053c701:
        FCOM st(1)
    minimapPlayersKernel_0053c703:
        FNSTSW ax
    minimapPlayersKernel_0053c705:
        SAHF
    minimapPlayersKernel_0053c706:
        JE minimapPlayersKernel_0053c9d5
    minimapPlayersKernel_0053c70c:
        FSTP st(0)
    minimapPlayersKernel_0053c70e:
        FDIV st(2), st(0)
    minimapPlayersKernel_0053c710:
        FDIVP st(1), st(0)
    minimapPlayersKernel_0053c712:
        FPATAN
    minimapPlayersKernel_0053c714:
        MOV eax, dword ptr [ebp + 8]
    minimapPlayersKernel_0053c717:
        MOV edx, dword ptr [ebp - 0x1c]
    minimapPlayersKernel_0053c71a:
        FADD dword ptr [eax + 0x10]
    minimapPlayersKernel_0053c71d:
        LEA ecx, [edx + 0x17c]
    minimapPlayersKernel_0053c723:
        FSTP dword ptr [ebp - 0x20]
    minimapPlayersKernel_0053c726:
        FLD dword ptr [ebp - 0x14]
    minimapPlayersKernel_0053c729:
        FADD dword ptr [eax + 0x1c]
    minimapPlayersKernel_0053c72c:
        FLD dword ptr [ebp - 0x18]
    minimapPlayersKernel_0053c72f:
        FADD dword ptr [eax + 0x20]
    minimapPlayersKernel_0053c732:
        FXCH st(1)
    minimapPlayersKernel_0053c734:
        FSTP dword ptr [ebp - 0xe0]
    minimapPlayersKernel_0053c73a:
        FSTP dword ptr [ebp - 0xdc]
    minimapPlayersKernel_0053c740:
        MOV dword ptr [ebp - 0x24], ecx
    minimapPlayersKernel_0053c743:
        PUSHFD
        PUSHAD
        MOV edi, dword ptr [ebp - 0x140]
        MOV byte ptr [edi + 0x138], 1
        LEA esi, [ebp - 0x138]
        MOV ecx, 0x4e
        CLD
        REP MOVSD
        POPAD
        POPFD
        CALL minimapPictureSizeKernel
    minimapPlayersKernel_0053c748:
        MOV edx, dword ptr [ebp - 0x1c]
    minimapPlayersKernel_0053c74b:
        MOV dword ptr [ebp - 0xa4], edx
    minimapPlayersKernel_0053c751:
        MOV edx, dword ptr [ebp + 8]
    minimapPlayersKernel_0053c754:
        MOV dword ptr [ebp - 0xa0], edx
    minimapPlayersKernel_0053c75a:
        MOV edx, dword ptr [ebp - 0x24]
    minimapPlayersKernel_0053c75d:
        MOV dword ptr [ebp - 0x9c], edx
    minimapPlayersKernel_0053c763:
        LEA edx, [ebp - 0xe0]
    minimapPlayersKernel_0053c769:
        MOV dword ptr [ebp - 0x98], edx
    minimapPlayersKernel_0053c76f:
        MOV dword ptr [ebp - 0x94], eax
    minimapPlayersKernel_0053c775:
        FLD dword ptr [ebp - 0x20]
    minimapPlayersKernel_0053c778:
        FST dword ptr [ebp - 0x90]
    minimapPlayersKernel_0053c77e:
        MOV ebx, dword ptr [ebx + esi*4 + 0x30]
    minimapPlayersKernel_0053c782:
        MOV dword ptr [ebp - 0x8c], ebx
    minimapPlayersKernel_0053c788:
        FLD dword ptr [eax]
    minimapPlayersKernel_0053c78a:
        FXCH st(1)
    minimapPlayersKernel_0053c78c:
        FSINCOS
    minimapPlayersKernel_0053c78e:
        FXCH st(2)
    minimapPlayersKernel_0053c790:
        FDIV dword ptr [minimapLiteral_008fc728]
    minimapPlayersKernel_0053c796:
        FLD dword ptr [eax + 4]
    minimapPlayersKernel_0053c799:
        FLD st(1)
    minimapPlayersKernel_0053c79b:
        FCHS
    minimapPlayersKernel_0053c79d:
        FXCH st(1)
    minimapPlayersKernel_0053c79f:
        FDIV dword ptr [minimapLiteral_008fc728]
    minimapPlayersKernel_0053c7a5:
        FLD st(0)
    minimapPlayersKernel_0053c7a7:
        FCHS
    minimapPlayersKernel_0053c7a9:
        FXCH st(2)
    minimapPlayersKernel_0053c7ab:
        FST dword ptr [ebp - 0x88]
    minimapPlayersKernel_0053c7b1:
        FLD st(0)
    minimapPlayersKernel_0053c7b3:
        FMUL st(0), st(6)
    minimapPlayersKernel_0053c7b5:
        FXCH st(3)
    minimapPlayersKernel_0053c7b7:
        FST dword ptr [ebp - 0x14]
    minimapPlayersKernel_0053c7ba:
        FLD st(0)
    minimapPlayersKernel_0053c7bc:
        FMUL st(0), st(6)
    minimapPlayersKernel_0053c7be:
        FXCH st(1)
    minimapPlayersKernel_0053c7c0:
        FST dword ptr [ebp - 0x84]
    minimapPlayersKernel_0053c7c6:
        FXCH st(2)
    minimapPlayersKernel_0053c7c8:
        FST dword ptr [ebp - 0x80]
    minimapPlayersKernel_0053c7cb:
        FXCH st(3)
    minimapPlayersKernel_0053c7cd:
        FST dword ptr [ebp - 0x7c]
    minimapPlayersKernel_0053c7d0:
        FXCH st(5)
    minimapPlayersKernel_0053c7d2:
        FST dword ptr [ebp - 0x78]
    minimapPlayersKernel_0053c7d5:
        FXCH st(5)
    minimapPlayersKernel_0053c7d7:
        FST dword ptr [ebp - 0x74]
    minimapPlayersKernel_0053c7da:
        FXCH st(5)
    minimapPlayersKernel_0053c7dc:
        FST dword ptr [ebp - 0x70]
    minimapPlayersKernel_0053c7df:
        FXCH st(2)
    minimapPlayersKernel_0053c7e1:
        FST dword ptr [ebp - 0x6c]
    minimapPlayersKernel_0053c7e4:
        FMUL st(0), st(7)
    minimapPlayersKernel_0053c7e6:
        FXCH st(4)
    minimapPlayersKernel_0053c7e8:
        FADD dword ptr [ebp - 0xe0]
    minimapPlayersKernel_0053c7ee:
        FADDP st(1), st(0)
    minimapPlayersKernel_0053c7f0:
        FLD st(2)
    minimapPlayersKernel_0053c7f2:
        FCHS
    minimapPlayersKernel_0053c7f4:
        FMUL st(0), st(6)
    minimapPlayersKernel_0053c7f6:
        FADD dword ptr [ebp - 0xdc]
    minimapPlayersKernel_0053c7fc:
        FADDP st(4), st(0)
    minimapPlayersKernel_0053c7fe:
        FSTP dword ptr [ebp - 0x48]
    minimapPlayersKernel_0053c801:
        MOV eax, dword ptr [ebp - 0x48]
    minimapPlayersKernel_0053c804:
        FLD st(1)
    minimapPlayersKernel_0053c806:
        FXCH st(3)
    minimapPlayersKernel_0053c808:
        FSTP dword ptr [ebp - 0x44]
    minimapPlayersKernel_0053c80b:
        MOV esi, dword ptr [ebp - 0x44]
    minimapPlayersKernel_0053c80e:
        FXCH st(2)
    minimapPlayersKernel_0053c810:
        FMUL st(0), st(5)
    minimapPlayersKernel_0053c812:
        MOV dword ptr [ebp - 0x88], eax
    minimapPlayersKernel_0053c818:
        FLD st(3)
    minimapPlayersKernel_0053c81a:
        FMUL st(0), st(5)
    minimapPlayersKernel_0053c81c:
        MOV dword ptr [ebp - 0x84], esi
    minimapPlayersKernel_0053c822:
        MOV eax, dword ptr [ebp - 0x98]
    minimapPlayersKernel_0053c828:
        FXCH st(2)
    minimapPlayersKernel_0053c82a:
        FCHS
    minimapPlayersKernel_0053c82c:
        FXCH st(1)
    minimapPlayersKernel_0053c82e:
        FADD dword ptr [eax]
    minimapPlayersKernel_0053c830:
        FADDP st(2), st(0)
    minimapPlayersKernel_0053c832:
        FMUL st(0), st(4)
    minimapPlayersKernel_0053c834:
        FADD dword ptr [eax + 4]
    minimapPlayersKernel_0053c837:
        FLD st(3)
    minimapPlayersKernel_0053c839:
        FMUL st(0), st(6)
    minimapPlayersKernel_0053c83b:
        FADDP st(1), st(0)
    minimapPlayersKernel_0053c83d:
        FLD st(3)
    minimapPlayersKernel_0053c83f:
        FMUL st(0), st(5)
    minimapPlayersKernel_0053c841:
        FXCH st(2)
    minimapPlayersKernel_0053c843:
        FSTP dword ptr [ebp - 0x48]
    minimapPlayersKernel_0053c846:
        MOV eax, dword ptr [ebp - 0x48]
    minimapPlayersKernel_0053c849:
        FLD st(2)
    minimapPlayersKernel_0053c84b:
        FXCH st(1)
    minimapPlayersKernel_0053c84d:
        FSTP dword ptr [ebp - 0x44]
    minimapPlayersKernel_0053c850:
        FMUL st(0), st(5)
    minimapPlayersKernel_0053c852:
        FXCH st(3)
    minimapPlayersKernel_0053c854:
        FMUL st(0), st(5)
    minimapPlayersKernel_0053c856:
        MOV dword ptr [ebp - 0x80], eax
    minimapPlayersKernel_0053c859:
        MOV eax, dword ptr [ebp - 0x44]
    minimapPlayersKernel_0053c85c:
        FLD st(2)
    minimapPlayersKernel_0053c85e:
        MOV dword ptr [ebp - 0x7c], eax
    minimapPlayersKernel_0053c861:
        MOV eax, dword ptr [ebp - 0x98]
    minimapPlayersKernel_0053c867:
        FMUL st(0), st(6)
    minimapPlayersKernel_0053c869:
        FXCH st(4)
    minimapPlayersKernel_0053c86b:
        FADD dword ptr [eax]
    minimapPlayersKernel_0053c86d:
        FADDP st(2), st(0)
    minimapPlayersKernel_0053c86f:
        FLD st(2)
    minimapPlayersKernel_0053c871:
        FCHS
    minimapPlayersKernel_0053c873:
        FMUL st(0), st(5)
    minimapPlayersKernel_0053c875:
        FXCH st(3)
    minimapPlayersKernel_0053c877:
        FCHS
    minimapPlayersKernel_0053c879:
        FXCH st(3)
    minimapPlayersKernel_0053c87b:
        FADD dword ptr [eax + 4]
    minimapPlayersKernel_0053c87e:
        FADDP st(1), st(0)
    minimapPlayersKernel_0053c880:
        FXCH st(2)
    minimapPlayersKernel_0053c882:
        FMUL st(0), st(4)
    minimapPlayersKernel_0053c884:
        FXCH st(1)
    minimapPlayersKernel_0053c886:
        FSTP dword ptr [ebp - 0x48]
    minimapPlayersKernel_0053c889:
        MOV eax, dword ptr [ebp - 0x48]
    minimapPlayersKernel_0053c88c:
        FXCH st(1)
    minimapPlayersKernel_0053c88e:
        FSTP dword ptr [ebp - 0x44]
    minimapPlayersKernel_0053c891:
        MOV dword ptr [ebp - 0x78], eax
    minimapPlayersKernel_0053c894:
        MOV eax, dword ptr [ebp - 0x44]
    minimapPlayersKernel_0053c897:
        MOV dword ptr [ebp - 0x74], eax
    minimapPlayersKernel_0053c89a:
        MOV eax, dword ptr [ebp - 0x98]
    minimapPlayersKernel_0053c8a0:
        FXCH st(1)
    minimapPlayersKernel_0053c8a2:
        FADD dword ptr [eax]
    minimapPlayersKernel_0053c8a4:
        FLD dword ptr [ebp - 0x14]
    minimapPlayersKernel_0053c8a7:
        FLD st(0)
    minimapPlayersKernel_0053c8a9:
        FMULP st(4), st(0)
    minimapPlayersKernel_0053c8ab:
        FXCH st(3)
    minimapPlayersKernel_0053c8ad:
        FADDP st(1), st(0)
    minimapPlayersKernel_0053c8af:
        FXCH st(3)
    minimapPlayersKernel_0053c8b1:
        FMULP st(2), st(0)
    minimapPlayersKernel_0053c8b3:
        FADD dword ptr [eax + 4]
    minimapPlayersKernel_0053c8b6:
        FADDP st(1), st(0)
    minimapPlayersKernel_0053c8b8:
        FXCH st(1)
    minimapPlayersKernel_0053c8ba:
        FSTP dword ptr [ebp - 0x48]
    minimapPlayersKernel_0053c8bd:
        MOV eax, dword ptr [ebp - 0x48]
    minimapPlayersKernel_0053c8c0:
        FSTP dword ptr [ebp - 0x44]
    minimapPlayersKernel_0053c8c3:
        MOV dword ptr [ebp - 0x70], eax
    minimapPlayersKernel_0053c8c6:
        MOV eax, dword ptr [ebp - 0x44]
    minimapPlayersKernel_0053c8c9:
        MOV dword ptr [ebp - 0x6c], eax
    minimapPlayersKernel_0053c8cc:
        MOV eax, dword ptr [ebp - 0x9c]
    minimapPlayersKernel_0053c8d2:
        MOV ecx, dword ptr [eax + 4]
    minimapPlayersKernel_0053c8d5:
        PUSHFD
        PUSHAD
        MOV edi, dword ptr [ebp - 0x140]
        MOV byte ptr [edi + 0x138], 1
        LEA esi, [ebp - 0x138]
        MOV ecx, 0x4e
        CLD
        REP MOVSD
        POPAD
        POPFD
        CALL minimapSelectTexture
    minimapPlayersKernel_0053c8da:
        LEA ecx, [ebp - 0x8c]
    minimapPlayersKernel_0053c8e0:
        PUSHFD
        PUSHAD
        MOV edi, dword ptr [ebp - 0x140]
        MOV byte ptr [edi + 0x138], 1
        LEA esi, [ebp - 0x138]
        MOV ecx, 0x4e
        CLD
        REP MOVSD
        POPAD
        POPFD
        CALL minimapSetColor
    minimapPlayersKernel_0053c8e5:
        MOV eax, dword ptr [ebp - 0x9c]
    minimapPlayersKernel_0053c8eb:
        LEA edx, [eax + 8]
    minimapPlayersKernel_0053c8ee:
        LEA esi, [eax + 0x10]
    minimapPlayersKernel_0053c8f1:
        LEA ebx, [eax + 0x18]
    minimapPlayersKernel_0053c8f4:
        ADD eax, 0x20
    minimapPlayersKernel_0053c8f7:
        LEA ecx, [ebp - 0x88]
    minimapPlayersKernel_0053c8fd:
        PUSH eax
    minimapPlayersKernel_0053c8fe:
        LEA eax, [ebp - 0x70]
    minimapPlayersKernel_0053c901:
        PUSH ebx
    minimapPlayersKernel_0053c902:
        PUSH esi
    minimapPlayersKernel_0053c903:
        PUSH edx
    minimapPlayersKernel_0053c904:
        LEA edx, [ebp - 0x80]
    minimapPlayersKernel_0053c907:
        PUSH eax
    minimapPlayersKernel_0053c908:
        LEA eax, [ebp - 0x78]
    minimapPlayersKernel_0053c90b:
        PUSH eax
    minimapPlayersKernel_0053c90c:
        PUSHFD
        PUSHAD
        MOV edi, dword ptr [ebp - 0x140]
        MOV byte ptr [edi + 0x138], 1
        LEA esi, [ebp - 0x138]
        MOV ecx, 0x4e
        CLD
        REP MOVSD
        POPAD
        POPFD
        CALL DrawGameGuiQuad
    minimapPlayersKernel_0053c911:
        INC edi
    minimapPlayersKernel_0053c912:
        CMP edi, dword ptr [ebp - 0xb4]
    minimapPlayersKernel_0053c918:
        JL minimapPlayersKernel_0053c66a
    minimapPlayersKernel_0053c91e:
        MOV eax, dword ptr [ebp - 0x1c]
    minimapPlayersKernel_0053c921:
        MOV ecx, dword ptr [eax + 0x14c]
    minimapPlayersKernel_0053c927:
        CMP ecx, -1
    minimapPlayersKernel_0053c92a:
        JE minimapPlayersKernel_0053c99f
    minimapPlayersKernel_0053c92c:
        PUSHFD
        PUSHAD
        MOV edi, dword ptr [ebp - 0x140]
        MOV byte ptr [edi + 0x138], 1
        LEA esi, [ebp - 0x138]
        MOV ecx, 0x4e
        CLD
        REP MOVSD
        POPAD
        POPFD
        CALL minimapSelectTexture
    minimapPlayersKernel_0053c931:
        MOV eax, dword ptr [ebp - 0x1c]
    minimapPlayersKernel_0053c934:
        LEA ecx, [eax + 0x170]
    minimapPlayersKernel_0053c93a:
        PUSHFD
        PUSHAD
        MOV edi, dword ptr [ebp - 0x140]
        MOV byte ptr [edi + 0x138], 1
        LEA esi, [ebp - 0x138]
        MOV ecx, 0x4e
        CLD
        REP MOVSD
        POPAD
        POPFD
        CALL minimapSetColor
    minimapPlayersKernel_0053c93f:
        MOV eax, dword ptr [ebp - 0x1c]
    minimapPlayersKernel_0053c942:
        LEA ecx, [eax + 0x148]
    minimapPlayersKernel_0053c948:
        PUSHFD
        PUSHAD
        MOV edi, dword ptr [ebp - 0x140]
        MOV byte ptr [edi + 0x138], 1
        LEA esi, [ebp - 0x138]
        MOV ecx, 0x4e
        CLD
        REP MOVSD
        POPAD
        POPFD
        CALL minimapPictureSizeKernel
    minimapPlayersKernel_0053c94d:
        FLD dword ptr [eax]
    minimapPlayersKernel_0053c94f:
        ADD esp, -0x10
    minimapPlayersKernel_0053c952:
        MOV edx, dword ptr [ebp - 0x1c]
    minimapPlayersKernel_0053c955:
        FLD dword ptr [eax + 4]
    minimapPlayersKernel_0053c958:
        MOV eax, dword ptr [ebp + 8]
    minimapPlayersKernel_0053c95b:
        LEA ecx, [edx + 0x150]
    minimapPlayersKernel_0053c961:
        FLD dword ptr [minimapLiteral_008fc72c]
    minimapPlayersKernel_0053c967:
        FMUL st(2), st(0)
    minimapPlayersKernel_0053c969:
        FMULP st(1), st(0)
    minimapPlayersKernel_0053c96b:
        FLD dword ptr [eax + 0x1c]
    minimapPlayersKernel_0053c96e:
        FLD st(0)
    minimapPlayersKernel_0053c970:
        FSUB st(0), st(3)
    minimapPlayersKernel_0053c972:
        FLD dword ptr [eax + 0x20]
    minimapPlayersKernel_0053c975:
        FLD st(0)
    minimapPlayersKernel_0053c977:
        FSUB st(0), st(4)
    minimapPlayersKernel_0053c979:
        FXCH st(2)
    minimapPlayersKernel_0053c97b:
        FSTP dword ptr [esp]
    minimapPlayersKernel_0053c97e:
        FXCH st(4)
    minimapPlayersKernel_0053c980:
        FADDP st(2), st(0)
    minimapPlayersKernel_0053c982:
        FXCH st(2)
    minimapPlayersKernel_0053c984:
        FADDP st(3), st(0)
    minimapPlayersKernel_0053c986:
        FXCH st(1)
    minimapPlayersKernel_0053c988:
        FSTP dword ptr [esp + 4]
    minimapPlayersKernel_0053c98c:
        ADD edx, 0x160
    minimapPlayersKernel_0053c992:
        FSTP dword ptr [esp + 8]
    minimapPlayersKernel_0053c996:
        FSTP dword ptr [esp + 0xc]
    minimapPlayersKernel_0053c99a:
        PUSHFD
        PUSHAD
        MOV edi, dword ptr [ebp - 0x140]
        MOV byte ptr [edi + 0x138], 1
        LEA esi, [ebp - 0x138]
        MOV ecx, 0x4e
        CLD
        REP MOVSD
        POPAD
        POPFD
        CALL DrawGameGuiTexturedRectangle
    minimapPlayersKernel_0053c99f:
        MOV dword ptr [ebp - 4], 0xffffffff
    minimapPlayersKernel_0053c9a6:
        MOV eax, dword ptr [ebp - 0xb0]
    minimapPlayersKernel_0053c9ac:
        TEST eax, eax
    minimapPlayersKernel_0053c9ae:
        JE minimapPlayersKernel_0053c9bc
    minimapPlayersKernel_0053c9b0:
        MOV ecx, dword ptr [ebp - 0xac]
    minimapPlayersKernel_0053c9b6:
        MOV edx, dword ptr [ecx]
    minimapPlayersKernel_0053c9b8:
        PUSH eax
    minimapPlayersKernel_0053c9b9:
        PUSHFD
        PUSHAD
        MOV edi, dword ptr [ebp - 0x140]
        MOV byte ptr [edi + 0x138], 1
        LEA esi, [ebp - 0x138]
        MOV ecx, 0x4e
        CLD
        REP MOVSD
        POPAD
        POPFD
        CALL dword ptr [edx + 0x24]
    minimapPlayersKernel_0053c9bc:
        MOV edi, dword ptr [ebp - 0x30]
    minimapPlayersKernel_0053c9bf:
        MOV esi, dword ptr [ebp - 0x2c]
    minimapPlayersKernel_0053c9c2:
        MOV ebx, dword ptr [ebp - 0x28]
    minimapPlayersKernel_0053c9c5:
        MOV ecx, dword ptr [ebp - 0xc]
    minimapPlayersKernel_0053c9c8:
    minimapPlayersKernel_0053c9cf:
        MOV esp, ebp
    minimapPlayersKernel_0053c9d1:
        POP ebp
    minimapPlayersKernel_0053c9d2:
        RET 4
    minimapPlayersKernel_0053c9d5:
        FSTP st(3)
    minimapPlayersKernel_0053c9d7:
        FSTP st(0)
    minimapPlayersKernel_0053c9d9:
        FSTP st(0)
    minimapPlayersKernel_0053c9db:
        FLD dword ptr [minimapLiteral_008fc724]
    minimapPlayersKernel_0053c9e1:
        JMP minimapPlayersKernel_0053c712
    minimapPlayersKernel_0053c9e6:
        FSTP st(3)
    minimapPlayersKernel_0053c9e8:
        FSTP st(0)
    minimapPlayersKernel_0053c9ea:
        FSTP st(0)
    minimapPlayersKernel_0053c9ec:
        FLD dword ptr [minimapLiteral_008fc724]
    minimapPlayersKernel_0053c9f2:
        JMP minimapPlayersKernel_0053c3f4
    }
}
__declspec(naked) void __fastcall minimapProjectKernel(NativeMinimapRecord*,void*,gui::GuiTextPoint*,NativeMinimapMetrics*,const NativeScoreVector*) { //0053c9f8
    __asm {
    minimapProjectKernel_0053c9f8:
        SUB esp, 0x3c
    minimapProjectKernel_0053c9fb:
        CALL SelectedGameHudVehicle
    minimapProjectKernel_0053ca00:
        MOV ecx, eax
    minimapProjectKernel_0053ca02:
        TEST ecx, ecx
    minimapProjectKernel_0053ca04:
        JE minimapProjectKernel_0053cb6c
    minimapProjectKernel_0053ca0a:
        MOV eax, dword ptr [ecx]
    minimapProjectKernel_0053ca0c:
        LEA edx, [esp + 8]
    minimapProjectKernel_0053ca10:
        PUSH edx
    minimapProjectKernel_0053ca11:
        CALL dword ptr [eax]
    minimapProjectKernel_0053ca13:
        FLD dword ptr [esp + 0x2c]
    minimapProjectKernel_0053ca17:
        MOV eax, dword ptr [esp + 0x48]
    minimapProjectKernel_0053ca1b:
        MOV edx, dword ptr [esp + 0x44]
    minimapProjectKernel_0053ca1f:
        FLD dword ptr [esp + 0x34]
    minimapProjectKernel_0053ca23:
        FXCH st(1)
    minimapProjectKernel_0053ca25:
        FSUB dword ptr [eax]
    minimapProjectKernel_0053ca27:
        FXCH st(1)
    minimapProjectKernel_0053ca29:
        FSUB dword ptr [eax + 8]
    minimapProjectKernel_0053ca2c:
        FCHS
    minimapProjectKernel_0053ca2e:
        FLD dword ptr [edx + 0x14]
    minimapProjectKernel_0053ca31:
        FLD st(0)
    minimapProjectKernel_0053ca33:
        FMUL st(0), st(3)
    minimapProjectKernel_0053ca35:
        FLD dword ptr [edx + 0x18]
    minimapProjectKernel_0053ca38:
        FLD st(0)
    minimapProjectKernel_0053ca3a:
        FMUL st(0), st(4)
    minimapProjectKernel_0053ca3c:
        FADDP st(2), st(0)
    minimapProjectKernel_0053ca3e:
        FCHS
    minimapProjectKernel_0053ca40:
        FMULP st(4), st(0)
    minimapProjectKernel_0053ca42:
        FSTP dword ptr [esp]
    minimapProjectKernel_0053ca45:
        FMULP st(1), st(0)
    minimapProjectKernel_0053ca47:
        FADDP st(1), st(0)
    minimapProjectKernel_0053ca49:
        FSTP dword ptr [esp + 4]
    minimapProjectKernel_0053ca4d:
        CALL SelectedGameHudVehicle
    minimapProjectKernel_0053ca52:
        MOV edx, eax
    minimapProjectKernel_0053ca54:
        TEST edx, edx
    minimapProjectKernel_0053ca56:
        JE minimapProjectKernel_0053cb5e
    minimapProjectKernel_0053ca5c:
        PUSH eax
        MOV eax, dword ptr [minimapCurrent]
        CMP dword ptr [eax], 0
        POP eax
    minimapProjectKernel_0053ca63:
        JE minimapProjectKernel_0053cb5e
    minimapProjectKernel_0053ca69:
        FLD dword ptr [minimapLiteral_008fc730]
    minimapProjectKernel_0053ca6f:
        PUSH eax
        MOV eax, dword ptr [minimapWidth]
        FCOM dword ptr [eax]
        POP eax
    minimapProjectKernel_0053ca75:
        FNSTSW ax
    minimapProjectKernel_0053ca77:
        SAHF
    minimapProjectKernel_0053ca78:
        JE minimapProjectKernel_0053cb45
    minimapProjectKernel_0053ca7e:
        XOR eax, eax
    minimapProjectKernel_0053ca80:
        TEST eax, eax
    minimapProjectKernel_0053ca82:
        JE minimapProjectKernel_0053ca8f
    minimapProjectKernel_0053ca84:
        FLD dword ptr [minimapLiteral_008fc730]
    minimapProjectKernel_0053ca8a:
        JMP minimapProjectKernel_0053cb10
    minimapProjectKernel_0053ca8f:
        FSTP st(0)
    minimapProjectKernel_0053ca91:
        MOV eax, dword ptr [edx]
    minimapProjectKernel_0053ca93:
        MOV ecx, edx
    minimapProjectKernel_0053ca95:
        CALL dword ptr [eax + 0x88]
    minimapProjectKernel_0053ca9b:
        PUSH ecx
        MOV ecx, dword ptr [minimapCurrent]
        MOV eax, dword ptr [ecx]
        POP ecx
    minimapProjectKernel_0053caa0:
        FLD dword ptr [eax + 0x10c]
    minimapProjectKernel_0053caa6:
        FSUB st(1), st(0)
    minimapProjectKernel_0053caa8:
        FLD dword ptr [eax + 0x110]
    minimapProjectKernel_0053caae:
        FSUBRP st(1), st(0)
    minimapProjectKernel_0053cab0:
        FDIVP st(1), st(0)
    minimapProjectKernel_0053cab2:
        FLD dword ptr [minimapLiteral_008fc730]
    minimapProjectKernel_0053cab8:
        FADD st(1), st(0)
    minimapProjectKernel_0053caba:
        FXCH st(1)
    minimapProjectKernel_0053cabc:
        FSTP dword ptr [esp + 0x38]
    minimapProjectKernel_0053cac0:
        MOV ecx, dword ptr [esp + 0x38]
    minimapProjectKernel_0053cac4:
        MOV edx, ecx
    minimapProjectKernel_0053cac6:
        NOT edx
    minimapProjectKernel_0053cac8:
        SAR edx, 0x1f
    minimapProjectKernel_0053cacb:
        AND ecx, edx
    minimapProjectKernel_0053cacd:
        MOV dword ptr [esp + 0x38], ecx
    minimapProjectKernel_0053cad1:
        FLD dword ptr [minimapLiteral_008fc734]
    minimapProjectKernel_0053cad7:
        FADD dword ptr [esp + 0x38]
    minimapProjectKernel_0053cadb:
        FSTP dword ptr [esp + 0x38]
    minimapProjectKernel_0053cadf:
        MOV ecx, dword ptr [esp + 0x38]
    minimapProjectKernel_0053cae3:
        MOV edx, ecx
    minimapProjectKernel_0053cae5:
        SAR edx, 0x1f
    minimapProjectKernel_0053cae8:
        AND ecx, edx
    minimapProjectKernel_0053caea:
        MOV dword ptr [esp + 0x38], ecx
    minimapProjectKernel_0053caee:
        FLD dword ptr [minimapLiteral_008fc738]
    minimapProjectKernel_0053caf4:
        FADD dword ptr [esp + 0x38]
    minimapProjectKernel_0053caf8:
        FLD dword ptr [eax + 0x104]
    minimapProjectKernel_0053cafe:
        FLD dword ptr [eax + 0x108]
    minimapProjectKernel_0053cb04:
        FSUB st(0), st(1)
    minimapProjectKernel_0053cb06:
        FMULP st(2), st(0)
    minimapProjectKernel_0053cb08:
        FADDP st(1), st(0)
    minimapProjectKernel_0053cb0a:
        FMUL dword ptr [minimapLiteral_008fc73c]
    minimapProjectKernel_0053cb10:
        FCOM st(1)
    minimapProjectKernel_0053cb12:
        FNSTSW ax
    minimapProjectKernel_0053cb14:
        SAHF
    minimapProjectKernel_0053cb15:
        JE minimapProjectKernel_0053cb3d
    minimapProjectKernel_0053cb17:
        FSTP st(1)
    minimapProjectKernel_0053cb19:
        FLD dword ptr [esp]
    minimapProjectKernel_0053cb1c:
        FDIV st(0), st(1)
    minimapProjectKernel_0053cb1e:
        FLD dword ptr [esp + 4]
    minimapProjectKernel_0053cb22:
        FDIVRP st(2), st(0)
    minimapProjectKernel_0053cb24:
        FXCH st(1)
    minimapProjectKernel_0053cb26:
        FSTP dword ptr [esp + 4]
    minimapProjectKernel_0053cb2a:
        MOV eax, dword ptr [esp + 0x40]
    minimapProjectKernel_0053cb2e:
        FSTP dword ptr [eax]
    minimapProjectKernel_0053cb30:
        FLD dword ptr [esp + 4]
    minimapProjectKernel_0053cb34:
        FSTP dword ptr [eax + 4]
    minimapProjectKernel_0053cb37:
        ADD esp, 0x3c
    minimapProjectKernel_0053cb3a:
        RET 0xc
    minimapProjectKernel_0053cb3d:
        FSTP st(0)
    minimapProjectKernel_0053cb3f:
        FST dword ptr [esp + 4]
    minimapProjectKernel_0053cb43:
        JMP minimapProjectKernel_0053cb2a
    minimapProjectKernel_0053cb45:
        PUSH eax
        MOV eax, dword ptr [minimapHeight]
        FCOM dword ptr [eax]
        POP eax
    minimapProjectKernel_0053cb4b:
        FNSTSW ax
    minimapProjectKernel_0053cb4d:
        SAHF
    minimapProjectKernel_0053cb4e:
        JNE minimapProjectKernel_0053ca7e
    minimapProjectKernel_0053cb54:
        MOV eax, 1
    minimapProjectKernel_0053cb59:
        JMP minimapProjectKernel_0053ca80
    minimapProjectKernel_0053cb5e:
        FLD dword ptr [minimapLiteral_008fc730]
    minimapProjectKernel_0053cb64:
        FLD dword ptr [minimapLiteral_008fc730]
    minimapProjectKernel_0053cb6a:
        JMP minimapProjectKernel_0053cb10
    minimapProjectKernel_0053cb6c:
        XOR edx, edx
    minimapProjectKernel_0053cb6e:
        MOV eax, dword ptr [esp + 0x40]
    minimapProjectKernel_0053cb72:
        MOV dword ptr [eax], edx
    minimapProjectKernel_0053cb74:
        MOV dword ptr [eax + 4], edx
    minimapProjectKernel_0053cb77:
        ADD esp, 0x3c
    minimapProjectKernel_0053cb7a:
        RET 0xc
    }
}
__declspec(naked) float __fastcall minimapPositionScaleKernel(NativeScoreVector*) { //0053cb90
    __asm {
    minimapPositionScaleKernel_0053cb90:
        PUSH edi
    minimapPositionScaleKernel_0053cb91:
        PUSH esi
    minimapPositionScaleKernel_0053cb92:
        MOV edi, ecx
    minimapPositionScaleKernel_0053cb94:
        CALL SelectedGameHudVehicle
    minimapPositionScaleKernel_0053cb99:
        MOV ecx, eax
    minimapPositionScaleKernel_0053cb9b:
        TEST ecx, ecx
    minimapPositionScaleKernel_0053cb9d:
        JE minimapPositionScaleKernel_0053cc7b
    minimapPositionScaleKernel_0053cba3:
        PUSH eax
        MOV eax, dword ptr [minimapCurrent]
        CMP dword ptr [eax], 0
        POP eax
    minimapPositionScaleKernel_0053cbaa:
        JE minimapPositionScaleKernel_0053cc7b
    minimapPositionScaleKernel_0053cbb0:
        TEST edi, edi
    minimapPositionScaleKernel_0053cbb2:
        JE minimapPositionScaleKernel_0053cbce
    minimapPositionScaleKernel_0053cbb4:
        MOV edx, dword ptr [ecx + 0x180]
    minimapPositionScaleKernel_0053cbba:
        MOV dword ptr [edi], edx
    minimapPositionScaleKernel_0053cbbc:
        MOV edx, dword ptr [ecx + 0x184]
    minimapPositionScaleKernel_0053cbc2:
        MOV dword ptr [edi + 4], edx
    minimapPositionScaleKernel_0053cbc5:
        MOV edx, dword ptr [ecx + 0x188]
    minimapPositionScaleKernel_0053cbcb:
        MOV dword ptr [edi + 8], edx
    minimapPositionScaleKernel_0053cbce:
        FLD dword ptr [minimapLiteral_008fc740]
    minimapPositionScaleKernel_0053cbd4:
        PUSH eax
        MOV eax, dword ptr [minimapWidth]
        FCOM dword ptr [eax]
        POP eax
    minimapPositionScaleKernel_0053cbda:
        FNSTSW ax
    minimapPositionScaleKernel_0053cbdc:
        SAHF
    minimapPositionScaleKernel_0053cbdd:
        JE minimapPositionScaleKernel_0053cc62
    minimapPositionScaleKernel_0053cbe3:
        XOR edx, edx
    minimapPositionScaleKernel_0053cbe5:
        TEST edx, edx
    minimapPositionScaleKernel_0053cbe7:
        JE minimapPositionScaleKernel_0053cbec
    minimapPositionScaleKernel_0053cbe9:
        POP ecx
    minimapPositionScaleKernel_0053cbea:
        POP edi
    minimapPositionScaleKernel_0053cbeb:
        RET
    minimapPositionScaleKernel_0053cbec:
        FSTP st(0)
    minimapPositionScaleKernel_0053cbee:
        MOV edx, dword ptr [ecx]
    minimapPositionScaleKernel_0053cbf0:
        CALL dword ptr [edx + 0x88]
    minimapPositionScaleKernel_0053cbf6:
        PUSH ecx
        MOV ecx, dword ptr [minimapCurrent]
        MOV eax, dword ptr [ecx]
        POP ecx
    minimapPositionScaleKernel_0053cbfb:
        FLD dword ptr [eax + 0x10c]
    minimapPositionScaleKernel_0053cc01:
        FSUB st(1), st(0)
    minimapPositionScaleKernel_0053cc03:
        FLD dword ptr [eax + 0x110]
    minimapPositionScaleKernel_0053cc09:
        FSUBRP st(1), st(0)
    minimapPositionScaleKernel_0053cc0b:
        FDIVP st(1), st(0)
    minimapPositionScaleKernel_0053cc0d:
        FADD dword ptr [minimapLiteral_008fc740]
    minimapPositionScaleKernel_0053cc13:
        FSTP dword ptr [esp]
    minimapPositionScaleKernel_0053cc16:
        MOV ecx, dword ptr [esp]
    minimapPositionScaleKernel_0053cc19:
        MOV edx, ecx
    minimapPositionScaleKernel_0053cc1b:
        NOT edx
    minimapPositionScaleKernel_0053cc1d:
        SAR edx, 0x1f
    minimapPositionScaleKernel_0053cc20:
        AND ecx, edx
    minimapPositionScaleKernel_0053cc22:
        MOV dword ptr [esp], ecx
    minimapPositionScaleKernel_0053cc25:
        FLD dword ptr [minimapLiteral_008fc744]
    minimapPositionScaleKernel_0053cc2b:
        FADD dword ptr [esp]
    minimapPositionScaleKernel_0053cc2e:
        FSTP dword ptr [esp]
    minimapPositionScaleKernel_0053cc31:
        MOV edx, dword ptr [esp]
    minimapPositionScaleKernel_0053cc34:
        MOV edi, edx
    minimapPositionScaleKernel_0053cc36:
        SAR edi, 0x1f
    minimapPositionScaleKernel_0053cc39:
        AND edx, edi
    minimapPositionScaleKernel_0053cc3b:
        MOV dword ptr [esp], edx
    minimapPositionScaleKernel_0053cc3e:
        FLD dword ptr [minimapLiteral_008fc748]
    minimapPositionScaleKernel_0053cc44:
        FADD dword ptr [esp]
    minimapPositionScaleKernel_0053cc47:
        FLD dword ptr [eax + 0x104]
    minimapPositionScaleKernel_0053cc4d:
        FLD dword ptr [eax + 0x108]
    minimapPositionScaleKernel_0053cc53:
        FSUB st(0), st(1)
    minimapPositionScaleKernel_0053cc55:
        FMULP st(2), st(0)
    minimapPositionScaleKernel_0053cc57:
        FADDP st(1), st(0)
    minimapPositionScaleKernel_0053cc59:
        FMUL dword ptr [minimapLiteral_008fc74c]
    minimapPositionScaleKernel_0053cc5f:
        POP ecx
    minimapPositionScaleKernel_0053cc60:
        POP edi
    minimapPositionScaleKernel_0053cc61:
        RET
    minimapPositionScaleKernel_0053cc62:
        PUSH eax
        MOV eax, dword ptr [minimapHeight]
        FCOM dword ptr [eax]
        POP eax
    minimapPositionScaleKernel_0053cc68:
        FNSTSW ax
    minimapPositionScaleKernel_0053cc6a:
        SAHF
    minimapPositionScaleKernel_0053cc6b:
        JNE minimapPositionScaleKernel_0053cbe3
    minimapPositionScaleKernel_0053cc71:
        MOV edx, 1
    minimapPositionScaleKernel_0053cc76:
        JMP minimapPositionScaleKernel_0053cbe5
    minimapPositionScaleKernel_0053cc7b:
        XOR eax, eax
    minimapPositionScaleKernel_0053cc7d:
        TEST edi, edi
    minimapPositionScaleKernel_0053cc7f:
        JE minimapPositionScaleKernel_0053cc89
    minimapPositionScaleKernel_0053cc81:
        MOV dword ptr [edi], eax
    minimapPositionScaleKernel_0053cc83:
        MOV dword ptr [edi + 4], eax
    minimapPositionScaleKernel_0053cc86:
        MOV dword ptr [edi + 8], eax
    minimapPositionScaleKernel_0053cc89:
        FLD dword ptr [minimapLiteral_008fc740]
    minimapPositionScaleKernel_0053cc8f:
        POP ecx
    minimapPositionScaleKernel_0053cc90:
        POP edi
    minimapPositionScaleKernel_0053cc91:
        RET
    }
}
__declspec(naked) void __fastcall minimapConfigureKernel(NativeMinimapRecord*) { //0053d1b0
    __asm {
    minimapConfigureKernel_0053d1b0:
        PUSH esi
    minimapConfigureKernel_0053d1b1:
        PUSH ebp
    minimapConfigureKernel_0053d1b2:
        PUSH ebx
    minimapConfigureKernel_0053d1b3:
        MOV ebp, ecx
    minimapConfigureKernel_0053d1b5:
        PUSH ecx
        MOV ecx, dword ptr [minimapMinimumScale]
        MOV eax, dword ptr [ecx]
        POP ecx
    minimapConfigureKernel_0053d1ba:
        MOV dword ptr [ebp + 0x104], eax
    minimapConfigureKernel_0053d1c0:
        PUSH eax
        MOV eax, dword ptr [minimapMaximumScale]
        MOV edx, dword ptr [eax]
        POP eax
    minimapConfigureKernel_0053d1c6:
        MOV eax, dword ptr [ebp + 0xf4]
    minimapConfigureKernel_0053d1cc:
        MOV dword ptr [ebp + 0x108], edx
    minimapConfigureKernel_0053d1d2:
        CMP eax, 0x5d
    minimapConfigureKernel_0053d1d5:
        MOV dword ptr [ebp + 0x10c], 0x41f00000
    minimapConfigureKernel_0053d1df:
        MOV dword ptr [ebp + 0x110], 0x43020000
    minimapConfigureKernel_0053d1e9:
        JL minimapConfigureKernel_0053d1fd
    minimapConfigureKernel_0053d1eb:
        MOV dword ptr [ebp + 0xf8], 0x5d
    minimapConfigureKernel_0053d1f5:
        MOV ebx, dword ptr [ebp + 0xfc]
    minimapConfigureKernel_0053d1fb:
        JMP minimapConfigureKernel_0053d240
    minimapConfigureKernel_0053d1fd:
        MOV esi, dword ptr [ebp + 0x100]
    minimapConfigureKernel_0053d203:
        MOV eax, dword ptr [esi]
    minimapConfigureKernel_0053d205:
        MOV ecx, esi
    minimapConfigureKernel_0053d207:
        PUSH 0x174
    minimapConfigureKernel_0053d20c:
        PUSH dword ptr [ebp + 0xfc]
    minimapConfigureKernel_0053d212:
        CALL dword ptr [eax + 0x20]
    minimapConfigureKernel_0053d215:
        MOV ebx, eax
    minimapConfigureKernel_0053d217:
        MOV edx, dword ptr [esi]
    minimapConfigureKernel_0053d219:
        MOV ecx, esi
    minimapConfigureKernel_0053d21b:
        PUSH ebx
    minimapConfigureKernel_0053d21c:
        CALL dword ptr [edx + 8]
    minimapConfigureKernel_0053d21f:
        TEST ebx, ebx
    minimapConfigureKernel_0053d221:
        JE minimapConfigureKernel_0053d33e
    minimapConfigureKernel_0053d227:
        MOV dword ptr [ebp + 0xf8], 0x5d
    minimapConfigureKernel_0053d231:
        SHR eax, 2
    minimapConfigureKernel_0053d234:
        MOV dword ptr [ebp + 0xf4], eax
    minimapConfigureKernel_0053d23a:
        MOV dword ptr [ebp + 0xfc], ebx
    minimapConfigureKernel_0053d240:
        XOR edx, edx
    minimapConfigureKernel_0053d242:
        JMP minimapConfigureKernel_0053d24a
    minimapConfigureKernel_0053d244:
        MOV ebx, dword ptr [ebp + 0xfc]
    minimapConfigureKernel_0053d24a:
        LEA ecx, [edx + edx]
    minimapConfigureKernel_0053d24d:
        ADD ecx, edx
    minimapConfigureKernel_0053d24f:
        LEA eax, [edx + 1]
    minimapConfigureKernel_0053d252:
        MOV dword ptr [ebx + ecx*4], 0
    minimapConfigureKernel_0053d259:
        MOV ebx, dword ptr [ebp + 0xfc]
    minimapConfigureKernel_0053d25f:
        ADD edx, 2
    minimapConfigureKernel_0053d262:
        MOV dword ptr [ebx + ecx*4 + 4], eax
    minimapConfigureKernel_0053d266:
        MOV esi, dword ptr [ebp + 0xfc]
    minimapConfigureKernel_0053d26c:
        CMP eax, 0x1e
    minimapConfigureKernel_0053d26f:
        MOV dword ptr [esi + ecx*4 + 8], edx
    minimapConfigureKernel_0053d273:
        MOV edx, eax
    minimapConfigureKernel_0053d275:
        JL minimapConfigureKernel_0053d244
    minimapConfigureKernel_0053d277:
        LEA esi, [eax + eax]
    minimapConfigureKernel_0053d27a:
        ADD esi, eax
    minimapConfigureKernel_0053d27c:
        MOV edx, dword ptr [ebp + 0xfc]
    minimapConfigureKernel_0053d282:
        MOV dword ptr [edx + esi*4], 0
    minimapConfigureKernel_0053d289:
        INC eax
    minimapConfigureKernel_0053d28a:
        MOV ebx, dword ptr [ebp + 0xfc]
    minimapConfigureKernel_0053d290:
        MOV dword ptr [ebx + esi*4 + 4], eax
    minimapConfigureKernel_0053d294:
        MOV eax, dword ptr [ebp + 0xfc]
    minimapConfigureKernel_0053d29a:
        MOV dword ptr [eax + esi*4 + 8], 1
    minimapConfigureKernel_0053d2a2:
        PUSH eax
        MOV eax, dword ptr [minimapName]
        MOV ecx, dword ptr [eax + 0x8]
        POP eax
    minimapConfigureKernel_0053d2a8:
        TEST ecx, ecx
    minimapConfigureKernel_0053d2aa:
        JE minimapConfigureKernel_0053d334
    minimapConfigureKernel_0053d2b0:
        PUSH eax
        MOV eax, dword ptr [minimapName]
        CMP dword ptr [eax + 0x4], 0
        POP eax
    minimapConfigureKernel_0053d2b7:
        JLE minimapConfigureKernel_0053d334
    minimapConfigureKernel_0053d2b9:
        LEA edx, [ebp + 0x114]
    minimapConfigureKernel_0053d2bf:
        CALL minimapResolvePicture
    minimapConfigureKernel_0053d2c4:
        MOV eax, dword ptr [ebp + 0x118]
    minimapConfigureKernel_0053d2ca:
        CMP eax, -1
    minimapConfigureKernel_0053d2cd:
        JE minimapConfigureKernel_0053d305
    minimapConfigureKernel_0053d2cf:
        PUSH 0
    minimapConfigureKernel_0053d2d1:
        MOV ecx, offset minimapText_009d7bbc
    minimapConfigureKernel_0053d2d6:
        MOV edx, 0x57
    minimapConfigureKernel_0053d2db:
        PUSH eax
    minimapConfigureKernel_0053d2dc:
        CALL minimapAcquireTexture
    minimapConfigureKernel_0053d2e1:
        TEST eax, eax
    minimapConfigureKernel_0053d2e3:
        JE minimapConfigureKernel_0053d305
    minimapConfigureKernel_0053d2e5:
        MOV edx, dword ptr [eax]
    minimapConfigureKernel_0053d2e7:
        MOV ecx, eax
    minimapConfigureKernel_0053d2e9:
        PUSH 3
    minimapConfigureKernel_0053d2eb:
        CALL minimapSetTextureAddress
    minimapConfigureKernel_0053d2ee:
        PUSH 0
    minimapConfigureKernel_0053d2f0:
        MOV ecx, offset minimapText_009d7bbc
    minimapConfigureKernel_0053d2f5:
        MOV edx, 0x5b
    minimapConfigureKernel_0053d2fa:
        PUSH dword ptr [ebp + 0x118]
    minimapConfigureKernel_0053d300:
        CALL minimapReleaseTexture
    minimapConfigureKernel_0053d305:
        XOR edx, edx
    minimapConfigureKernel_0053d307:
        MOV eax, 0x3f800000
    minimapConfigureKernel_0053d30c:
        MOV byte ptr [ebp + 0x21d], dl
    minimapConfigureKernel_0053d312:
        MOV dword ptr [ebp + 0x220], eax
    minimapConfigureKernel_0053d318:
        MOV dword ptr [ebp + 0x224], eax
    minimapConfigureKernel_0053d31e:
        MOV dword ptr [ebp + 0x228], edx
    minimapConfigureKernel_0053d324:
        MOV dword ptr [ebp + 0x22c], edx
    minimapConfigureKernel_0053d32a:
        MOV dword ptr [ebp + 0x230], edx
    minimapConfigureKernel_0053d330:
        POP ebx
    minimapConfigureKernel_0053d331:
        POP ebp
    minimapConfigureKernel_0053d332:
        POP esi
    minimapConfigureKernel_0053d333:
        RET
    minimapConfigureKernel_0053d334:
        MOV ecx, offset minimapText_009bc520
    minimapConfigureKernel_0053d339:
        JMP minimapConfigureKernel_0053d2b9
    minimapConfigureKernel_0053d33e:
        MOV ebx, dword ptr [ebp + 0xfc]
    minimapConfigureKernel_0053d344:
        JMP minimapConfigureKernel_0053d240
    }
}
__declspec(naked) gui::GuiPicturePoint* __fastcall minimapPictureSizeKernel(NativeMinimapPicture*) { //006fa8fc
    __asm {
    minimapPictureSizeKernel_006fa8fc:
        PUSH edi
    minimapPictureSizeKernel_006fa8fd:
        PUSH ebp
    minimapPictureSizeKernel_006fa8fe:
        SUB esp, 8
    minimapPictureSizeKernel_006fa901:
        MOV edi, ecx
    minimapPictureSizeKernel_006fa903:
        LEA ebp, [edi + 0x2c]
    minimapPictureSizeKernel_006fa906:
        FLD dword ptr [minimapLiteral_00904d70]
    minimapPictureSizeKernel_006fa90c:
        FCOM dword ptr [edi + 0x2c]
    minimapPictureSizeKernel_006fa90f:
        FNSTSW ax
    minimapPictureSizeKernel_006fa911:
        SAHF
    minimapPictureSizeKernel_006fa912:
        JE minimapPictureSizeKernel_006fa943
    minimapPictureSizeKernel_006fa914:
        FSTP st(0)
    minimapPictureSizeKernel_006fa916:
        XOR edx, edx
    minimapPictureSizeKernel_006fa918:
        TEST edx, edx
    minimapPictureSizeKernel_006fa91a:
        JE minimapPictureSizeKernel_006fa93b
    minimapPictureSizeKernel_006fa91c:
        PUSH ebp
    minimapPictureSizeKernel_006fa91d:
        MOV ecx, dword ptr [edi]
    minimapPictureSizeKernel_006fa91f:
        LEA edx, [esp + 4]
    minimapPictureSizeKernel_006fa923:
        CALL minimapPictureDimensions
    minimapPictureSizeKernel_006fa928:
        FLD dword ptr [edi + 0x2c]
    minimapPictureSizeKernel_006fa92b:
        FMUL dword ptr [esp]
    minimapPictureSizeKernel_006fa92e:
        FSTP dword ptr [edi + 0x2c]
    minimapPictureSizeKernel_006fa931:
        FLD dword ptr [edi + 0x30]
    minimapPictureSizeKernel_006fa934:
        FMUL dword ptr [esp + 4]
    minimapPictureSizeKernel_006fa938:
        FSTP dword ptr [edi + 0x30]
    minimapPictureSizeKernel_006fa93b:
        MOV eax, ebp
    minimapPictureSizeKernel_006fa93d:
        ADD esp, 8
    minimapPictureSizeKernel_006fa940:
        POP ebp
    minimapPictureSizeKernel_006fa941:
        POP edi
    minimapPictureSizeKernel_006fa942:
        RET
    minimapPictureSizeKernel_006fa943:
        FCOM dword ptr [edi + 0x30]
    minimapPictureSizeKernel_006fa946:
        FNSTSW ax
    minimapPictureSizeKernel_006fa948:
        SAHF
    minimapPictureSizeKernel_006fa949:
        JNE minimapPictureSizeKernel_006fa914
    minimapPictureSizeKernel_006fa94b:
        FSTP st(0)
    minimapPictureSizeKernel_006fa94d:
        MOV edx, 1
    minimapPictureSizeKernel_006fa952:
        JMP minimapPictureSizeKernel_006fa918
    }
}
__declspec(naked) std::int32_t __fastcall minimapScaleKernel(NativeMinimapRecord*,void*,lua_State*) { //0053cc94
    __asm {
    minimapScaleKernel_0053cc94:
        PUSH ebp
    minimapScaleKernel_0053cc95:
        PUSH ebx
    minimapScaleKernel_0053cc96:
        MOV ebp, ecx
    minimapScaleKernel_0053cc98:
        MOV ebx, dword ptr [esp + 0xc]
    minimapScaleKernel_0053cc9c:
        MOV ecx, ebx
    minimapScaleKernel_0053cc9e:
        MOV edx, 0xfffffffc
    minimapScaleKernel_0053cca3:
        CALL minimapLuaNumber
    minimapScaleKernel_0053cca8:
        FCOM dword ptr [minimapLiteral_008fc760]
    minimapScaleKernel_0053ccae:
        FNSTSW ax
    minimapScaleKernel_0053ccb0:
        SAHF
    minimapScaleKernel_0053ccb1:
        JBE minimapScaleKernel_0053ccb9
    minimapScaleKernel_0053ccb3:
        FST dword ptr [ebp + 0x104]
    minimapScaleKernel_0053ccb9:
        FSTP st(0)
    minimapScaleKernel_0053ccbb:
        MOV ecx, ebx
    minimapScaleKernel_0053ccbd:
        MOV edx, 0xfffffffd
    minimapScaleKernel_0053ccc2:
        CALL minimapLuaNumber
    minimapScaleKernel_0053ccc7:
        FCOM dword ptr [minimapLiteral_008fc760]
    minimapScaleKernel_0053cccd:
        FNSTSW ax
    minimapScaleKernel_0053cccf:
        SAHF
    minimapScaleKernel_0053ccd0:
        JBE minimapScaleKernel_0053ccd8
    minimapScaleKernel_0053ccd2:
        FST dword ptr [ebp + 0x108]
    minimapScaleKernel_0053ccd8:
        FSTP st(0)
    minimapScaleKernel_0053ccda:
        MOV ecx, ebx
    minimapScaleKernel_0053ccdc:
        MOV edx, 0xfffffffe
    minimapScaleKernel_0053cce1:
        CALL minimapLuaNumber
    minimapScaleKernel_0053cce6:
        FSTP dword ptr [ebp + 0x10c]
    minimapScaleKernel_0053ccec:
        MOV ecx, ebx
    minimapScaleKernel_0053ccee:
        MOV edx, 0xffffffff
    minimapScaleKernel_0053ccf3:
        CALL minimapLuaNumber
    minimapScaleKernel_0053ccf8:
        FSTP dword ptr [ebp + 0x110]
    minimapScaleKernel_0053ccfe:
        XOR eax, eax
    minimapScaleKernel_0053cd00:
        POP ebx
    minimapScaleKernel_0053cd01:
        POP ebp
    minimapScaleKernel_0053cd02:
        RET 4
    }
}
__declspec(naked) std::int32_t __fastcall minimapTexturesKernel(NativeMinimapRecord*,void*,lua_State*) { //0053cd08
    __asm {
    minimapTexturesKernel_0053cd08:
        PUSH edi
    minimapTexturesKernel_0053cd09:
        PUSH esi
    minimapTexturesKernel_0053cd0a:
        PUSH ebp
    minimapTexturesKernel_0053cd0b:
        PUSH ebx
    minimapTexturesKernel_0053cd0c:
        PUSH esi
    minimapTexturesKernel_0053cd0d:
        MOV edi, ecx
    minimapTexturesKernel_0053cd0f:
        MOV ecx, dword ptr [esp + 0x18]
    minimapTexturesKernel_0053cd13:
        CALL minimapLuaTop
    minimapTexturesKernel_0053cd18:
        MOV ecx, dword ptr [esp + 0x18]
    minimapTexturesKernel_0053cd1c:
        MOV edx, 0xfffffffc
    minimapTexturesKernel_0053cd21:
        CALL minimapLuaString
    minimapTexturesKernel_0053cd26:
        MOV esi, eax
    minimapTexturesKernel_0053cd28:
        MOV ecx, dword ptr [esp + 0x18]
    minimapTexturesKernel_0053cd2c:
        MOV edx, 0xfffffffd
    minimapTexturesKernel_0053cd31:
        CALL minimapLuaString
    minimapTexturesKernel_0053cd36:
        MOV ebp, eax
    minimapTexturesKernel_0053cd38:
        MOV ecx, dword ptr [esp + 0x18]
    minimapTexturesKernel_0053cd3c:
        MOV edx, 0xfffffffe
    minimapTexturesKernel_0053cd41:
        CALL minimapLuaString
    minimapTexturesKernel_0053cd46:
        MOV ebx, eax
    minimapTexturesKernel_0053cd48:
        MOV ecx, dword ptr [esp + 0x18]
    minimapTexturesKernel_0053cd4c:
        MOV edx, 0xffffffff
    minimapTexturesKernel_0053cd51:
        CALL minimapLuaString
    minimapTexturesKernel_0053cd56:
        MOV dword ptr [esp], eax
    minimapTexturesKernel_0053cd59:
        TEST esi, esi
    minimapTexturesKernel_0053cd5b:
        JE minimapTexturesKernel_0053cd6a
    minimapTexturesKernel_0053cd5d:
        LEA edx, [edi + 0x148]
    minimapTexturesKernel_0053cd63:
        MOV ecx, esi
    minimapTexturesKernel_0053cd65:
        CALL minimapResolvePicture
    minimapTexturesKernel_0053cd6a:
        TEST ebp, ebp
    minimapTexturesKernel_0053cd6c:
        JE minimapTexturesKernel_0053cd7b
    minimapTexturesKernel_0053cd6e:
        LEA edx, [edi + 0x17c]
    minimapTexturesKernel_0053cd74:
        MOV ecx, ebp
    minimapTexturesKernel_0053cd76:
        CALL minimapResolvePicture
    minimapTexturesKernel_0053cd7b:
        TEST ebx, ebx
    minimapTexturesKernel_0053cd7d:
        JE minimapTexturesKernel_0053cd8c
    minimapTexturesKernel_0053cd7f:
        LEA edx, [edi + 0x1b0]
    minimapTexturesKernel_0053cd85:
        MOV ecx, ebx
    minimapTexturesKernel_0053cd87:
        CALL minimapResolvePicture
    minimapTexturesKernel_0053cd8c:
        MOV eax, dword ptr [esp]
    minimapTexturesKernel_0053cd8f:
        TEST eax, eax
    minimapTexturesKernel_0053cd91:
        JE minimapTexturesKernel_0053cda2
    minimapTexturesKernel_0053cd93:
        ADD edi, 0x1e4
    minimapTexturesKernel_0053cd99:
        MOV ecx, eax
    minimapTexturesKernel_0053cd9b:
        MOV edx, edi
    minimapTexturesKernel_0053cd9d:
        CALL minimapResolvePicture
    minimapTexturesKernel_0053cda2:
        XOR eax, eax
    minimapTexturesKernel_0053cda4:
        POP ecx
    minimapTexturesKernel_0053cda5:
        POP ebx
    minimapTexturesKernel_0053cda6:
        POP ebp
    minimapTexturesKernel_0053cda7:
        POP esi
    minimapTexturesKernel_0053cda8:
        POP edi
    minimapTexturesKernel_0053cda9:
        RET 4
    }
}
__declspec(naked) std::int32_t __fastcall minimapFactorKernel(NativeMinimapRecord*,void*,lua_State*) { //0053cdac
    __asm {
    minimapFactorKernel_0053cdac:
        PUSH ebx
    minimapFactorKernel_0053cdad:
        MOV ebx, ecx
    minimapFactorKernel_0053cdaf:
        MOV ecx, dword ptr [esp + 8]
    minimapFactorKernel_0053cdb3:
        MOV edx, 0xffffffff
    minimapFactorKernel_0053cdb8:
        CALL minimapLuaNumber
    minimapFactorKernel_0053cdbd:
        FSTP dword ptr [ebx + 0x218]
    minimapFactorKernel_0053cdc3:
        XOR eax, eax
    minimapFactorKernel_0053cdc5:
        POP ebx
    minimapFactorKernel_0053cdc6:
        RET 4
    }
}
__declspec(naked) std::int32_t __fastcall minimapPreviewKernel(NativeMinimapRecord*,void*,lua_State*) { //0053cdcc
    __asm {
    minimapPreviewKernel_0053cdcc:
        PUSH edi
    minimapPreviewKernel_0053cdcd:
        PUSH ebx
    minimapPreviewKernel_0053cdce:
        MOV edi, ecx
    minimapPreviewKernel_0053cdd0:
        MOV ebx, dword ptr [esp + 0xc]
    minimapPreviewKernel_0053cdd4:
        MOV ecx, ebx
    minimapPreviewKernel_0053cdd6:
        MOV edx, 1
    minimapPreviewKernel_0053cddb:
        MOV byte ptr [edi + 0x21d], 1
    minimapPreviewKernel_0053cde2:
        CALL minimapLuaNumber
    minimapPreviewKernel_0053cde7:
        FSTP dword ptr [edi + 0x220]
    minimapPreviewKernel_0053cded:
        MOV ecx, ebx
    minimapPreviewKernel_0053cdef:
        MOV edx, 2
    minimapPreviewKernel_0053cdf4:
        CALL minimapLuaNumber
    minimapPreviewKernel_0053cdf9:
        FSTP dword ptr [edi + 0x224]
    minimapPreviewKernel_0053cdff:
        MOV ecx, ebx
    minimapPreviewKernel_0053ce01:
        MOV edx, 3
    minimapPreviewKernel_0053ce06:
        CALL minimapLuaNumber
    minimapPreviewKernel_0053ce0b:
        FSTP dword ptr [edi + 0x228]
    minimapPreviewKernel_0053ce11:
        MOV ecx, ebx
    minimapPreviewKernel_0053ce13:
        MOV edx, 4
    minimapPreviewKernel_0053ce18:
        CALL minimapLuaNumber
    minimapPreviewKernel_0053ce1d:
        FSTP dword ptr [edi + 0x22c]
    minimapPreviewKernel_0053ce23:
        MOV ecx, ebx
    minimapPreviewKernel_0053ce25:
        MOV edx, 5
    minimapPreviewKernel_0053ce2a:
        CALL minimapLuaNumber
    minimapPreviewKernel_0053ce2f:
        FSTP dword ptr [edi + 0x230]
    minimapPreviewKernel_0053ce35:
        XOR eax, eax
    minimapPreviewKernel_0053ce37:
        POP ebx
    minimapPreviewKernel_0053ce38:
        POP edi
    minimapPreviewKernel_0053ce39:
        RET 4
    }
}
// END GAME MINIMAP SOURCE KERNELS
void __fastcall minimapPlayers(NativeMinimapRecord* record, void*, NativeMinimapMetrics* metrics) {
    MinimapFrameLifetime lifetime;
    minimapPlayersKernel(record, &lifetime, metrics);
}
struct MinimapTableCleanup {
    void* storage;
    NativeScoreAllocator* allocator;
    bool active = true;
    ~MinimapTableCleanup() noexcept(false) { if (active) Release(); }
    void Release() { active = false; if (storage) allocator->methods->release(allocator, storage); }
};
void releaseMinimapContents(NativeMinimapRecord& record, gui::GuiPictureResources& pictures) {
    MinimapTableCleanup vertices{record.vertices.entries, record.vertices.allocator};
    MinimapTableCleanup indices{record.indices.entries, record.indices.allocator};
    for (std::int32_t index = 4; index >= 0; --index) pictures.release(record.pictures[index].pictureId);
    indices.Release();
    vertices.Release();
}
GameMinimapVisual* self(lua_State* state) {
    auto* value = dynamic_cast<GameMinimapVisual*>(gui::readGuiVisualLua(state, 1));
    if (!value) { luaL_typerror(state, 1, "MinimapVisual"); throw std::logic_error("Lua type error returned"); }
    lua_remove(state, 1);
    return value;
}
int setScale(lua_State* state) { return self(state)->SetScaleParameters(state); }
int setTextures(lua_State* state) { return self(state)->SetTextureParameters(state); }
int setFactor(lua_State* state) { return self(state)->SetFactorRadius(state); }
int setPreview(lua_State* state) { return self(state)->SetPreviewModeParameters(state); }
int construct(lua_State* state) { //0051a1b8
    lua_remove(state, 1);
    auto& services = GameMinimapServices::Required();
    auto* allocator = services.foundation.DefaultAllocator();
    void* reservation = allocator->methods->allocate(allocator, 0x234);
    if (!reservation) { lua_pushnil(state); return 1; }
    GameMinimapVisual* visual;
    try { visual = new(reservation) GameMinimapVisual(services); }
    catch (...) { services.foundation.ReleaseAnyMemory(reservation); throw; }
    visual->NativeView().luaOwned = 1;
    gui::pushOwnedGuiVisualLua(state, visual);
    return 1;
}
}
void __fastcall LoadGameMinimapSettings(foundation::IniReader& ini) { //0053ce3c
    auto& state=GameMinimapServices::Required().state;
    ini.SelectSection("minimap");
    const auto* filename=ini.GetString("filename",track_storage::Text(state.mapName));
    lrc_score_host::assignString(&state.mapName,filename);
    const auto minimum=ini.GetPoint2("min",{state.mapOriginX,state.mapOriginZ});
    std::memcpy(&state.mapOriginX,&minimum.x,4);std::memcpy(&state.mapOriginZ,&minimum.y,4);
    //Native default for max is the current WIDTH/HEIGHT cells themselves.
    //The minimum is then subtracted even when that key was missing on reload.
    const auto maximum=ini.GetPoint2("max",{state.mapWidth,state.mapHeight});
    state.mapWidth=maximum.x-state.mapOriginX;state.mapHeight=maximum.y-state.mapOriginZ;
    state.defaultMinimumScale=ini.GetReal("minScale",250.0f);
    state.defaultMaximumScale=ini.GetReal("maxScale",400.0f);
}
GameGuiDrawPrimitivesServices& GameMinimapServices::Primitives() const {
    //Resolved at draw time: the GUI primitives owner is the sole renderer-bound service and
    //throws "GUI primitives are not composed" when it is absent.
    return GameGuiDrawPrimitivesServices::Required();
}
GameMinimapServices::GameMinimapServices(NativeMinimapState state, GameFoundationBridge& foundation,
    gui::GuiVisualLuaContext& visuals, gui::GuiPictureResources& pictures,
    const gui::GuiTextureSelectionBindings& textures,
    GameMinimapTraffic& traffic, std::uint32_t& mathCpu)
    : state(state), foundation(foundation), visuals(visuals), pictures(pictures),
      textures(textures), traffic(traffic), mathCpu(mathCpu) {
    if (!textures.acquire || !textures.release) throw std::invalid_argument("Minimap requires real texture bindings");
}
GameMinimapServices::~GameMinimapServices() { Deactivate(); }
void GameMinimapServices::Activate() {
    if (activeMinimap && activeMinimap != this) throw std::logic_error("Minimap already composed");
    activeMinimap = this;
    prepareMinimap();
}
void GameMinimapServices::Deactivate() noexcept { if (activeMinimap == this) activeMinimap = nullptr; }
GameMinimapServices& GameMinimapServices::Required() {
    if (!activeMinimap) throw std::logic_error("Minimap services are not composed");
    return *activeMinimap;
}
void* GameMinimapVisual::operator new(std::size_t size, void* reservation) {
    auto* owner = static_cast<HostMinimapOwner*>(::operator new(sizeof(HostMinimapOwner) + size));
    owner->reservation = reservation;
    return owner + 1;
}
void GameMinimapVisual::operator delete(void* value) {
    auto* owner = static_cast<HostMinimapOwner*>(value) - 1;
    auto* reservation = owner->reservation;
    ::operator delete(owner);
    GameMinimapServices::Required().foundation.ReleaseAnyMemory(reservation);
}
void GameMinimapVisual::operator delete(void* value, void*) {
    ::operator delete(static_cast<HostMinimapOwner*>(value) - 1);
}
GameMinimapVisual::GameMinimapVisual(GameMinimapServices& services)
    : GuiVisual(services.visuals), services_(services) { //0053a594
    layout_.properties.virtualTable = 0x9d7b38;
    native_.layout = layout_;
    native_.vertices.initialize(services.foundation.ScoreAllocator());
    native_.indices.initialize(services.foundation.ScoreAllocator());
    for (auto& picture : native_.pictures) {
        picture.pictureId = picture.textureId = -1;
        for (auto& point : picture.uv) point = {0.0f, 0.0f};
        picture.color = 0xffffffff;
        picture.size = {0.0f, 0.0f};
    }
    native_.factorRadius = 1.0f;
    services.state.current = &native_;
    try { Configure(); }
    catch (...) {
        //Native constructor unwind destroys the component slots, but does
        //not call the complete derived destructor or clear009327c8.
        releaseMinimapContents(native_, services.pictures);
        throw;
    }
}
GameMinimapVisual::~GameMinimapVisual() noexcept(false) {
    layout_.properties.virtualTable = 0x9d7b38;
    services_.state.current = nullptr; //0053a364 unconditional, even if another instance was published
    releaseMinimapContents(native_, services_.pictures);
}
const char* GameMinimapVisual::ClassName() const { return "MinimapVisual"; }
void GameMinimapVisual::draw(void* context) {
    prepareMinimap();
    MinimapDrawFrame frame(*this);
    minimapDrawKernel(&native_, nullptr, context);
}
void GameMinimapVisual::Configure() { prepareMinimap(); minimapConfigureKernel(&native_); }
std::int32_t GameMinimapVisual::SetScaleParameters(lua_State* state) { return minimapScaleKernel(&native_, nullptr, state); }
std::int32_t GameMinimapVisual::SetTextureParameters(lua_State* state) { return minimapTexturesKernel(&native_, nullptr, state); }
std::int32_t GameMinimapVisual::SetFactorRadius(lua_State* state) { return minimapFactorKernel(&native_, nullptr, state); }
std::int32_t GameMinimapVisual::SetPreviewModeParameters(lua_State* state) { return minimapPreviewKernel(&native_, nullptr, state); }
__declspec(naked) float __fastcall GameMinimapPositionScale(NativeScoreVector*) {
    __asm { jmp minimapPositionScaleKernel }
}
void RegisterMinimapVisualLua(lua_State* state) { //00520fc4
    RegisterMinimapVisualLua(state, GameMinimapServices::Required().visuals);
}
void RegisterMinimapVisualLua(lua_State* state, gui::GuiVisualLuaContext& visuals) {
    // Registering the actual class needs the GUI context. A city/traffic owner
    // is required by its constructor when a script creates a minimap.
    gui::bindGuiVisualLuaContext(state, visuals);
    gui::registerGuiVisualLuaClass(state, "MinimapVisual", "GuiVisual", &construct);
    lua_getglobal(state, "MinimapVisual");
    lua_pushliteral(state, "setScaleParams"); lua_pushcfunction(state, &setScale); lua_settable(state, -3);
    lua_pushliteral(state, "setTextureParams"); lua_pushcfunction(state, &setTextures); lua_settable(state, -3);
    lua_pushliteral(state, "setFactorRadius"); lua_pushcfunction(state, &setFactor); lua_settable(state, -3);
    lua_pushliteral(state, "setPreviewModeParams"); lua_pushcfunction(state, &setPreview); lua_settable(state, -3);
    lua_pop(state, 1);
}
}
