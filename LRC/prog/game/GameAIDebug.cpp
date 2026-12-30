#include "GameVehiclePhysicalStorage.h"
#include <cmath>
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

static void setDebugColor(const NativeAIPlayer& owner, gui::ScreenLogEntry& entry) {
    auto* stage = reinterpret_cast<DebugSceneStage*>(
        GameAIPlayerServices::Required().CurrentSceneStage());
    auto* expected = owner.specialVehicle ? &owner.specialVehicle->controller : nullptr;
    if (stage && stage->methods->target(stage) && stage->methods->target(stage) == expected)
        entry.color = 0xff00ff00u;
    else entry.color = 0xff787878u;
}
static const char* debugName(const NativeAIPlayer& owner) {
    const char* name = "unnamed"; //009c5b94
    if (auto* player = owner.base.player)
        name = player->name.characters && player->name.count > 0 ? player->name.characters : "";
    return name;
}

std::uint32_t __fastcall AIBehaviorDebug(std::uint32_t event, gui::ScreenLogEntry* entry) { //00450e60
    auto* owner = reinterpret_cast<NativeAIPlayer*>(entry->argumentWord);
    if (event != 1) return 1;
    setDebugColor(*owner, *entry);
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
    const auto* name = debugName(*owner);
    (void)VehicleTransferValue(owner->base.vehicle, nullptr, owner->base.vehicle->transferNode);
    aiFormatDebugEntry(entry, 0x100, "%s : %s", name, path.CStr()); //009c5b9c
    appendDebugEntry(*entry, 0x40, " / allowFullRoadPosRecalc = %d",
        owner->base.recalculateRoadPosition); //009c5ba4
    return 1;
}

std::uint32_t __fastcall AIControlDebug(std::uint32_t event, gui::ScreenLogEntry* entry) {
    if (event != 1) return 1;
    auto* owner = reinterpret_cast<NativeAIPlayer*>(entry->argumentWord);
    setDebugColor(*owner, *entry);
    auto& base = owner->base;
    auto* vehicle = base.vehicle;
    const float transfer = float(VehicleTransferValue(vehicle, nullptr, vehicle->transferNode));
    const float angularSpeed = transfer * vehicle->replayMultiplier;
    const auto& v = vehicle->velocity;
    const float speed = float(std::sqrt(double(v.z) * v.z + (double(v.y) * v.y + double(v.x) * v.x)));
    const float along = base.methods->roadParameter(reinterpret_cast<NativeScoreModifierOwner*>(&base));
    const auto& body = *reinterpret_cast<const NativePhysicalVehicleStorage*>(base.vehicle);
    const auto torque = EvaluatePhysicalVehicleTorque(base.vehicle, nullptr, angularSpeed);
    aiFormatDebugEntry(entry, 0x100, "%s: v=%.f, pos = %.f, %.f / g=%.1f, b=%.1f, hb=%d, wa=%.f / e: %.f | %.f",
        debugName(*owner), double(speed) * 3.6f, along, base.mainRoadPosition, body.resetValue, body.resetRates[0],
        int(body.field4d8), double(body.turning.steeringAngle) * 57.295776f, double(angularSpeed) * 60 / 6.2831855f, torque);
    return 1;
}
}
