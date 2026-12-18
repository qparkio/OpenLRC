#pragma once
#include "RaceCutsceneLifetime.h"
#include "CutScenes/CutsceneEditorDrawing.h"
#include "integration/GameLensFlares.h"
#include <memory>

namespace {
namespace film {
static_assert(sizeof(Action) == 0x2c);
static_assert(offsetof(ActorMethods, createAction) == 0x20);
static_assert(offsetof(ActionMethods, load) == 0x2c);

Action* __fastcall createMovingAction(Actor*, void*, const int* classId) {
    if (!matchesClass<0x6370>(classId)) return nullptr;
    auto* strings = raceEditor.get<NativeScoreAllocator*, 0x4434>();
    if (!strings) strings = lrc::game::GameFoundationBridge::Required().RequiredStringAllocator();
    auto* heap = raceEditor.get<NativeScoreAllocator*, 0x4438>();
    void* memory = heap->methods->allocate(heap, sizeof(Action));
    if (!memory) return nullptr;
    auto* action = initializeAction(new(memory) Action{});
    action->methods = reinterpret_cast<const ActionMethods*>(lrcVt_00a13f40);
    action->targetName.allocator = strings;
    setTargetName(action, raceText_empty);
    return action;
}

void replaceEvent(int& slot, const char* name) {
    auto* events = raceFrame.get<lrc::foundation::GlobalNameStorage*, 0x14>();
    const int previous = slot;
    slot = lrcGlobalNameAcquire(events, nullptr, name);
    if (previous != -1) lrcGlobalNameRelease(events, nullptr, previous);
}

struct DeleteAction {
    void operator()(Action* action) const {
        if (action) action->methods->destroy(action, 1);
    }
};

void __fastcall loadTrack(Track* track, void*, const DataBlock* block) {
    const char* name = block->GetStr(raceText_actorname, nullptr);
    track->actor = findSceneActor(name);
    TemporaryName expected(block->GetStr(raceText_actorClassId, nullptr));
    if (auto* actor = track->actor) {
        const auto* actual = classText(*actor->methods->classId(actor));
        const auto* declared = classText(expected.id);
        if (std::strcmp(actual, declared)) {
            auto& diagnostics = lrc::game::GameFoundationBridge::Required().Diagnostics();
            diagnostics.SetContext(raceText_prog_engine_CutScenes_CutScenes_cpp, 0x1fd);
            diagnostics.FatalWithShutdown(raceText_actor_with_name_s_has_CLASSID_s_but_loaded_from_BLK_,
                                          name, actual, declared);
        }
    }
    track->looping = block->GetBool(raceText_looping);
    track->duration = block->GetReal(raceText_duration);
    replaceEvent(track->startEvent, block->GetStr(raceText_startEventId, nullptr));
    replaceEvent(track->endEvent, block->GetStr(raceText_endEventId, nullptr));

    auto& actions = track->actions;
    for (int i = 0; i < actions.count; ++i) DeleteAction{}(actions.entries[i]);
    actions.release();
    const auto* list = block->GetBlockByName(raceText_Actions);
    if (!track->actor || !list) return;
    const auto actionId = list->FindName(raceText_Action);
    for (int i = 0; i < list->BlockCount(); ++i) {
        const auto* child = list->GetBlock(i);
        if (list->FindName(child->BlockName()) != actionId) continue;
        const auto* type = child->GetStr(raceText_classId, nullptr);
        if (!type || !*type) continue;
        TemporaryName id(type);
        auto* actor = track->actor;
        std::unique_ptr<Action, DeleteAction> next(actor->methods->createAction(actor, &id.id));
        if (!next) continue;
        next->methods->load(next.get(), child);
        if (actions.append(next.get()) < 0) throw std::bad_alloc();
        next.release();
    }
}

// Editor queries are virtual. A point may be animated between two submissions.
struct EditorPoint final : lrc::cutscene::EditorPointSource {
    Point* point;
    explicit EditorPoint(Point* p) : point(p) {}
    Vec3 position() override {
        Vec3 value;
        point->methods->position(point, &value);
        return value;
    }
    Quaternion incomingOrientation() override {
        Quaternion value;
        point->methods->incoming(point, &value);
        return value;
    }
    Quaternion outgoingOrientation() override {
        Quaternion value;
        point->methods->outgoing(point, &value);
        return value;
    }
    float incomingLength() override { return point->methods->inLength(point); }
    float outgoingLength() override { return point->methods->outLength(point); }
    bool independentTangents() override { return point->methods->independent(point) != 0; }
};
struct EditorLines final : lrc::cutscene::EditorLineSink {
    void line(Vec3 a, Vec3 b, std::uint32_t color) override {
        lrc::game::flares::drawRaceLine(a.x, a.y, a.z, b.x, b.y, b.z, color);
    }
};

void __fastcall drawTrack(Actor* actor, void*, Track* track, std::uint32_t) {
    auto& flags = raceEditor.get<Flag, 0x6344>();
    auto& cut = raceEditor.get<std::uint32_t, 0x6348>();
    auto& move = raceEditor.get<std::uint32_t, 0x634c>();
    if (!(flags & 1)) cut = 0xffffff00;
    if (!(flags & 2)) move = 0xffff00ff;
    flags |= 3;
    Vec3 origin;
    actor->methods->position(actor, &origin);
    lrc::game::EngineDrawDebugSphere0067eb70(origin.x, origin.y, origin.z, .1f, 0xffffff40);
    auto& actions = track->actions;
    if (!actions.count) return;
    EditorLines lines;
    auto* previous = resolveTarget(actions.entries[0]);
    if (!previous) return;
    DrawPointCross(EditorPoint(previous).position(), 2.f, cut, lines);
    for (int i = 0; i < actions.count; ++i) {
        auto* action = actions.entries[i];
        auto* target = resolveTarget(action);
        if (!target) continue;
        EditorPoint from(previous), to(target);
        auto& color = action->duration == 0 ? cut : move;
        if (!action->duration || action->movingType == 0) {
            const auto start = from.position();
            const auto end = to.position();
            lines.line(start, end, color);
        } else if (action->movingType == 1) {
            DrawPointConnection(from, to, color, lines);
        }
        DrawPointCross(to.position(), 2.f, color, lines);
        previous = target;
    }
}
} // namespace film
} // namespace
