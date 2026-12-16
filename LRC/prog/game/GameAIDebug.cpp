#include "GameAIDebug.h"
#include "GameAIPlayer.h"
#include "GameAIStrategy.h"
#include "GameAISourceBindings.h"
#include "GamePlayer.h"
#include "integration/GameFoundationBridge.h"
#include "integration/GameLuaStrings.h"
#include "gui/ScreenLog.h"
#include <cstdarg>
#include <cstring>

namespace lrc::game {
namespace {
// A borrowed observation of scene-stage slot+08. Its returned controller is
// compared with the embedded physical-vehicle controller, not a CarPlayer.
struct DebugSceneStage;
struct DebugSceneStageMethods {
    std::uintptr_t unknown00[2];
    NativeScoreVehicleController* (__thiscall* target)(DebugSceneStage*);
};
struct DebugSceneStage { const DebugSceneStageMethods* methods; };
static_assert(offsetof(DebugSceneStageMethods, target) == 0x08);

// Explicit RawStorage borrowing for00795c9c/00795c78. There is no owning
// StringBuffer cast to the ScreenLogEntry and no second copy of its text.
class AppendEntryOutput {
public:
    explicit AppendEntryOutput(gui::ScreenLogEntry& entry)
        : entry_(entry), start_(entry.text.count > 0 ? entry.text.count - 1 : 0),
          position_(start_) {}
    foundation::FormatSink Sink() noexcept {
        return {this,
            [](void* self, const char* bytes, std::int32_t count) {
                return static_cast<AppendEntryOutput*>(self)->Write(bytes, count);
            },
            [](void* self, unsigned char byte, std::int32_t count) {
                return static_cast<AppendEntryOutput*>(self)->Repeat(byte, count);
            }};
    }
private:
    void RollBack() {
        if (inserted_ == 0) return;
        const auto tail = entry_.text.count - (start_ + inserted_);
        if (tail > 0)
            std::memmove(entry_.text.data + start_,
                entry_.text.data + start_ + inserted_, tail);
        entry_.text.count -= inserted_;
    }
    std::int32_t Write(const char* bytes, std::int32_t count) {
        if (foundation::InsertRecords(entry_.text, *entry_.textAllocator,
                position_, count, 1, bytes, 1024) < 0) {
            RollBack();
            return -1;
        }
        position_ += count;
        inserted_ += count;
        return count;
    }
    std::int32_t Repeat(unsigned char byte, std::int32_t count) {
        if (foundation::InsertRecords(entry_.text, *entry_.textAllocator,
                position_, count, 1, nullptr, 1024) < 0) {
            RollBack();
            return -1;
        }
        if (count > 0) std::memset(entry_.text.data + position_, byte, count);
        position_ += count;
        inserted_ += count;
        return count;
    }
    gui::ScreenLogEntry& entry_;
    std::int32_t start_, position_, inserted_ = 0;
};
void appendDebugEntry(gui::ScreenLogEntry& entry, std::int32_t,
    const char* format, ...) {
    if (entry.text.count == 0)
        foundation::AssignStringStorage(entry.text, *entry.textAllocator, nullptr);
    if (entry.text.count == 0) return;
    AppendEntryOutput output(entry);
    va_list args;
    va_start(args, format);
    foundation::FormatTo(output.Sink(), format,
        {reinterpret_cast<const unsigned char*>(args)},
        GameFoundationBridge::Required().FormatWorkspace());
    va_end(args);
}
}

NativeReplaySceneGate* aiSceneGate() { //0049d194
    return &GameAIPlayerServices::Required().state.sceneGate;
}
NativeReplaySceneStage* __fastcall aiSceneStage(NativeReplaySceneGate*, void*) { //006e0bc4
    return GameAIPlayerServices::Required().CurrentSceneStage();
}
void __cdecl aiFormatDebugEntry(gui::ScreenLogEntry* entry, std::int32_t,
    const char* format, ...) { //00795b3c, native x86 variadic-argument view
    va_list args;
    va_start(args, format);
    GameFoundationBridge::Required().FormatScreenLogText(*entry, format,
        {reinterpret_cast<const unsigned char*>(args)});
    va_end(args);
}

std::uint32_t __fastcall AIBehaviorDebug(std::uint32_t event, gui::ScreenLogEntry* entry) { //00450e60
    auto* owner = reinterpret_cast<NativeAIPlayer*>(entry->argumentWord);
    if (event != 1) return 1;
    auto* stage = reinterpret_cast<DebugSceneStage*>(
        GameAIPlayerServices::Required().CurrentSceneStage());
    auto* expected = owner->specialVehicle ? &owner->specialVehicle->controller : nullptr;
    if (stage && stage->methods->target(stage) && stage->methods->target(stage) == expected)
        entry->color = 0xff00ff00u;
    else entry->color = 0xff787878u;

    GameLuaString path;
    if (!path.value.allocator) {
        if (auto* fallback = GameFoundationBridge::Required().RequiredStringAllocator())
            path.value.allocator = fallback;
    }
    if (!owner->stateStack) path.Assign("(no bhv)"); //009c5b84
    else {
        auto* root = owner->stateStack;
        auto* node = root;
        for (;;) {
            if (node != root) lrc_score_host::appendString(&path.value, " > "); //009c5b90
            lrc_score_host::appendString(&path.value, node->methods->name(node));
            node = node->activeChild;
            if (!node) break;
            root = owner->stateStack; //native reload after each name callback
        }
    }
    const char* name = "unnamed"; //009c5b94
    if (auto* player = owner->base.player)
        name = player->name.characters && player->name.count > 0 ? player->name.characters : "";
    (void)VehicleTransferValue(owner->base.vehicle, nullptr, owner->base.vehicle->transferNode);
    aiFormatDebugEntry(entry, 0x100, "%s : %s", name, path.CStr()); //009c5b9c
    appendDebugEntry(*entry, 0x40, " / allowFullRoadPosRecalc = %d",
        owner->base.recalculateRoadPosition); //009c5ba4
    return 1;
}

// BEGIN AI DEBUG SOURCE KERNELS
const std::uint32_t aidebugLiteral_008fa1dc = 0x40666666u;
const std::uint32_t aidebugLiteral_008fa1d8 = 0x42652ee0u;
const std::uint32_t aidebugLiteral_008fa1d0 = 0x42700000u;
const std::uint32_t aidebugLiteral_008fa1d4 = 0x40c90fdbu;
const char aidebugString_009c5b94[] = "\x75\x6e\x6e\x61\x6d\x65\x64";
const char aidebugString_009c5be0[] = "\x25\x73\x3a\x20\x76\x3d\x25\x2e\x66\x2c\x20\x70\x6f\x73\x20\x3d\x20\x25\x2e\x66\x2c\x20\x25\x2e\x66\x20\x2f\x20\x67\x3d\x25\x2e\x31\x66\x2c\x20\x62\x3d\x25\x2e\x31\x66\x2c\x20\x68\x62\x3d\x25\x64\x2c\x20\x77\x61\x3d\x25\x2e\x66\x20\x2f\x20\x65\x3a\x20\x25\x2e\x66\x20\x7c\x20\x25\x2e\x66";
const char aidebugString_009bc520[] = "";
std::uint32_t __fastcall AIControlDebug(std::uint32_t, gui::ScreenLogEntry*);
__declspec(naked) std::uint32_t __fastcall AIControlDebug(std::uint32_t, gui::ScreenLogEntry*) { //00451168
    __asm {
    AIControlDebug_00451168:
        PUSH ebp
    AIControlDebug_00451169:
        MOV ebp, esp
    AIControlDebug_0045116b:
        AND esp, 0xffffffe0
    AIControlDebug_0045116e:
        PUSH edi
    AIControlDebug_0045116f:
        PUSH esi
    AIControlDebug_00451170:
        PUSH ebx
    AIControlDebug_00451171:
        SUB esp, 0x74
    AIControlDebug_00451174:
        MOV esi, edx
    AIControlDebug_00451176:
        MOV ebx, dword ptr [esi + 0x18]
    AIControlDebug_00451179:
        CMP ecx, 1
    AIControlDebug_0045117c:
        JE AIControlDebug_0045118d
    AIControlDebug_0045117e:
        MOV eax, 1
    AIControlDebug_00451183:
        ADD esp, 0x74
    AIControlDebug_00451186:
        POP ebx
    AIControlDebug_00451187:
        POP esi
    AIControlDebug_00451188:
        POP edi
    AIControlDebug_00451189:
        MOV esp, ebp
    AIControlDebug_0045118b:
        POP ebp
    AIControlDebug_0045118c:
        RET
    AIControlDebug_0045118d:
        CALL aiSceneGate
    AIControlDebug_00451192:
        MOV ecx, eax
    AIControlDebug_00451194:
        CALL aiSceneStage
    AIControlDebug_00451199:
        MOV edi, eax
    AIControlDebug_0045119b:
        TEST edi, edi
    AIControlDebug_0045119d:
        JE AIControlDebug_004511cd
    AIControlDebug_0045119f:
        MOV eax, dword ptr [edi]
    AIControlDebug_004511a1:
        MOV ecx, edi
    AIControlDebug_004511a3:
        CALL dword ptr [eax + 8]
    AIControlDebug_004511a6:
        TEST eax, eax
    AIControlDebug_004511a8:
        JE AIControlDebug_004511cd
    AIControlDebug_004511aa:
        MOV eax, dword ptr [edi]
    AIControlDebug_004511ac:
        MOV ecx, edi
    AIControlDebug_004511ae:
        CALL dword ptr [eax + 8]
    AIControlDebug_004511b1:
        MOV edi, dword ptr [ebx + 0xd0]
    AIControlDebug_004511b7:
        TEST edi, edi
    AIControlDebug_004511b9:
        JE AIControlDebug_00451301
    AIControlDebug_004511bf:
        ADD edi, 0x5b0
    AIControlDebug_004511c5:
        CMP eax, edi
    AIControlDebug_004511c7:
        JE AIControlDebug_004512f5
    AIControlDebug_004511cd:
        MOV dword ptr [esi + 0x10], 0xff787878
    AIControlDebug_004511d4:
        MOV eax, dword ptr [ebx + 0x80]
    AIControlDebug_004511da:
        TEST eax, eax
    AIControlDebug_004511dc:
        JE AIControlDebug_004511f5
    AIControlDebug_004511de:
        MOV edi, dword ptr [eax + 0x6c]
    AIControlDebug_004511e1:
        TEST edi, edi
    AIControlDebug_004511e3:
        JE AIControlDebug_00451308
    AIControlDebug_004511e9:
        CMP dword ptr [eax + 0x68], 0
    AIControlDebug_004511ed:
        JLE AIControlDebug_00451308
    AIControlDebug_004511f3:
        JMP AIControlDebug_004511fa
    AIControlDebug_004511f5:
        MOV edi, OFFSET aidebugString_009c5b94
    AIControlDebug_004511fa:
        MOV ecx, dword ptr [ebx + 8]
    AIControlDebug_004511fd:
        MOV dword ptr [esp + 0x64], ecx
    AIControlDebug_00451201:
        PUSH dword ptr [ecx + 0x4ac]
    AIControlDebug_00451207:
        CALL VehicleTransferValue
    AIControlDebug_0045120c:
        FSTP dword ptr [esp + 0x68]
    AIControlDebug_00451210:
        MOV eax, dword ptr [esp + 0x64]
    AIControlDebug_00451214:
        MOV ecx, ebx
    AIControlDebug_00451216:
        FLD dword ptr [esp + 0x68]
    AIControlDebug_0045121a:
        FMUL dword ptr [eax + 0x528]
    AIControlDebug_00451220:
        FSTP dword ptr [esp + 0x68]
    AIControlDebug_00451224:
        MOV eax, dword ptr [ebx + 8]
    AIControlDebug_00451227:
        FLD dword ptr [eax + 0x170]
    AIControlDebug_0045122d:
        FMUL st(0), st(0)
    AIControlDebug_0045122f:
        FLD dword ptr [eax + 0x16c]
    AIControlDebug_00451235:
        FMUL st(0), st(0)
    AIControlDebug_00451237:
        FLD dword ptr [eax + 0x168]
    AIControlDebug_0045123d:
        FMUL st(0), st(0)
    AIControlDebug_0045123f:
        FADDP st(1), st(0)
    AIControlDebug_00451241:
        FADDP st(1), st(0)
    AIControlDebug_00451243:
        FSQRT
    AIControlDebug_00451245:
        MOV eax, dword ptr [ebx]
    AIControlDebug_00451247:
        FSTP dword ptr [esp + 0x60]
    AIControlDebug_0045124b:
        CALL dword ptr [eax + 0x34]
    AIControlDebug_0045124e:
        FSTP dword ptr [esp + 0x5c]
    AIControlDebug_00451252:
        FLD dword ptr [ebx + 0x90]
    AIControlDebug_00451258:
        MOV ecx, dword ptr [ebx + 8]
    AIControlDebug_0045125b:
        FSTP dword ptr [esp + 0x58]
    AIControlDebug_0045125f:
        PUSH edi
    AIControlDebug_00451260:
        FLD dword ptr [esp + 0x6c]
    AIControlDebug_00451264:
        FSTP dword ptr [esp]
    AIControlDebug_00451267:
        CALL EvaluatePhysicalVehicleTorque
    AIControlDebug_0045126c:
        MOV eax, dword ptr [ebx + 8]
    AIControlDebug_0045126f:
        MOV dword ptr [esp], esi
    AIControlDebug_00451272:
        MOV dword ptr [esp + 4], 0x100
    AIControlDebug_0045127a:
        MOVZX esi, byte ptr [eax + 0x4d8]
    AIControlDebug_00451281:
        MOV dword ptr [esp + 8], OFFSET aidebugString_009c5be0
    AIControlDebug_00451289:
        MOV dword ptr [esp + 0xc], edi
    AIControlDebug_0045128d:
        FLD dword ptr [esp + 0x60]
    AIControlDebug_00451291:
        FMUL dword ptr [aidebugLiteral_008fa1dc]
    AIControlDebug_00451297:
        FSTP qword ptr [esp + 0x10]
    AIControlDebug_0045129b:
        FLD dword ptr [esp + 0x5c]
    AIControlDebug_0045129f:
        FSTP qword ptr [esp + 0x18]
    AIControlDebug_004512a3:
        FLD dword ptr [esp + 0x58]
    AIControlDebug_004512a7:
        FSTP qword ptr [esp + 0x20]
    AIControlDebug_004512ab:
        FLD dword ptr [eax + 0x2bc]
    AIControlDebug_004512b1:
        FSTP qword ptr [esp + 0x28]
    AIControlDebug_004512b5:
        FLD dword ptr [eax + 0x2c0]
    AIControlDebug_004512bb:
        FSTP qword ptr [esp + 0x30]
    AIControlDebug_004512bf:
        MOV dword ptr [esp + 0x38], esi
    AIControlDebug_004512c3:
        FLD dword ptr [eax + 0x2a8]
    AIControlDebug_004512c9:
        FMUL dword ptr [aidebugLiteral_008fa1d8]
    AIControlDebug_004512cf:
        FSTP qword ptr [esp + 0x3c]
    AIControlDebug_004512d3:
        FLD dword ptr [esp + 0x68]
    AIControlDebug_004512d7:
        FMUL dword ptr [aidebugLiteral_008fa1d0]
    AIControlDebug_004512dd:
        FDIV dword ptr [aidebugLiteral_008fa1d4]
    AIControlDebug_004512e3:
        FSTP qword ptr [esp + 0x44]
    AIControlDebug_004512e7:
        FSTP qword ptr [esp + 0x4c]
    AIControlDebug_004512eb:
        CALL aiFormatDebugEntry
    AIControlDebug_004512f0:
        JMP AIControlDebug_0045117e
    AIControlDebug_004512f5:
        MOV dword ptr [esi + 0x10], 0xff00ff00
    AIControlDebug_004512fc:
        JMP AIControlDebug_004511d4
    AIControlDebug_00451301:
        XOR edi, edi
    AIControlDebug_00451303:
        JMP AIControlDebug_004511c5
    AIControlDebug_00451308:
        MOV edi, OFFSET aidebugString_009bc520
    AIControlDebug_0045130d:
        JMP AIControlDebug_004511fa
    }
}
// END AI DEBUG SOURCE KERNELS
}
