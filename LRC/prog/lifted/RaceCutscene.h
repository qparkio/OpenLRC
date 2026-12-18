#pragma once
// Win32 views of cutscene objects. Only the fields used here have a type.
// The second register parameter keeps explicit thiscall arguments on the stack.
#include "CutScenes/RecoveredCutscene.h"
#include "ScriptSys/PropertyAccess.h"
#include "recovery/foundation_datablock.h"
#include "recovery/foundation_global_names.h"
#include "game/NativeNameString.h"
#include "integration/GameState.h"
#include "RaceConstants.h"
#include <cstddef>
#include <cstring>
#include <iterator>
#include <new>

extern "C" int __fastcall lrcGlobalNameAcquire(lrc::foundation::GlobalNameStorage*, void*, const char*);
extern "C" void __fastcall lrcGlobalNameRelease(lrc::foundation::GlobalNameStorage*, void*, int);
extern "C" const char* __fastcall lrcGlobalNameText(lrc::foundation::GlobalNameStorage*, void*, int);

namespace {
namespace film {
using lrc::cutscene::Vec3;
using lrc::cutscene::Quaternion;
using lrc::cutscene::CubicSegment;
using lrc::cutscene::pointEuler;
using lrc::cutscene::pointEulerAngles;
using lrc::foundation::DataBlock;
using dagor::script::PropertyType;
using Flag = std::uint8_t;

struct Actor;
struct Point;
struct Action;
struct PointAccess;
struct PointList;

template<class T> struct Access {
    void** methods;
    std::uint32_t reserved[3];
    T* owner;
};

struct PointAccess {
    Access<Point> base;
    Vec3 incoming, outgoing;
};
struct PointMethods {
    void* destroy;
    void (__thiscall* rename)(Point*, const char*);
    void (__thiscall* move)(Point*, const Vec3*);
    void (__thiscall* orientIn)(Point*, const Quaternion*, Flag);
    void (__thiscall* orientOut)(Point*, const Quaternion*, Flag);
    void (__thiscall* lengthIn)(Point*, float);
    void (__thiscall* lengthOut)(Point*, float);
    void (__thiscall* split)(Point*, Flag);
    void (__thiscall* select)(Point*, Flag);
    const char* (__thiscall* name)(Point*);
    Vec3* (__thiscall* position)(Point*, Vec3*);
    Quaternion* (__thiscall* incoming)(Point*, Quaternion*);
    Quaternion* (__thiscall* outgoing)(Point*, Quaternion*);
    float (__thiscall* inLength)(Point*);
    float (__thiscall* outLength)(Point*);
    Flag (__thiscall* independent)(Point*);
    Flag (__thiscall* selected)(Point*);
    void* classInfo[3];
    PointAccess* (__thiscall* properties)(Point*);
};
struct Point {
    const PointMethods* methods;
    PointAccess* properties;
    std::uint32_t reserved;
    NativeScoreString name;
    Vec3 position;
    Quaternion incoming, outgoing;
    float inLength, outLength;
    Flag independent, selected;
};
struct PointListMethods {
    void* reserved[7];
    int (__thiscall* indexOf)(PointList*, const char*);
    void* unused[3];
    Point* (__thiscall* at)(PointList*, int);
};
struct PointList {
    const PointListMethods* methods;
};
struct NamedSelection {
    void** methods;
    int capacity, count;
    int* names;
    NativeScoreAllocator* allocator;
    int selection;
};
struct Channels {
    int capacity, count;
    Action** entries;
    NativeScoreAllocator* allocator;
};
struct ActorMethods {
    const int* (__thiscall* classId)(Actor*);
    const char* (__thiscall* className)(Actor*);
    void* matches;
    const char* (__thiscall* name)(Actor*);
    int (__thiscall* rename)(Actor*, const char*);
    void* reserved[11];
    Vec3* (__thiscall* position)(Actor*, Vec3*);
    Quaternion* (__thiscall* orientation)(Actor*, Quaternion*);
    float (__thiscall* length)(Actor*);
    void (__thiscall* move)(Actor*, const Vec3*);
    void (__thiscall* rotate)(Actor*, const Quaternion*);
    void (__thiscall* setLength)(Actor*, float);
};
struct Actor {
    const ActorMethods* methods;
    Access<Actor>* properties;
    std::uint32_t reserved;
    Vec3 position;
    Quaternion orientation;
    float length;
    NativeScoreString name;
    CubicSegment segment;
};
struct ActionMethods {
    void* destroy;
    void (__thiscall* setStart)(Action*, float);
    void (__thiscall* setDuration)(Action*, float);
    const int* (__thiscall* classId)(Action*);
    void* unused[5];
    Access<Action>* (__thiscall* properties)(Action*);
    void (__thiscall* save)(Action*, DataBlock*);
};
struct Action {
    const ActionMethods* methods;
    float start, duration;
    Access<Action>* properties;
    std::uint32_t reserved;
    int movingType;
    NativeScoreString targetName;
    Point* target;
};
struct Track;
struct TrackAccess {
    Access<Track> base;
    Access<Channels>* channels;
};
struct Track {
    void** methods;
    Actor* actor;
    Channels actions;
    float duration;
    int startEvent, endEvent;
    Flag looping;
    Flag active;
    std::uint16_t padding;
    std::uint32_t reserved;
    TrackAccess* properties;
};
static_assert(offsetof(PointMethods, properties) == 0x50 && offsetof(PointAccess, incoming) == 0x14);
static_assert(offsetof(Point, position) == 0x1c && offsetof(Point, independent) == 0x50);
static_assert(offsetof(NamedSelection, selection) == 0x14 && offsetof(PointListMethods, at) == 0x2c);
static_assert(offsetof(ActorMethods, position) == 0x40 && offsetof(Actor, segment) == 0x3c);
static_assert(offsetof(Action, movingType) == 0x14 && offsetof(Action, target) == 0x28);
static_assert(offsetof(Track, looping) == 0x24);

const char* text(const NativeScoreString& value) {
    return value.characters && value.count > 0 ? value.characters : raceText_empty;
}
void assign(NativeScoreString& dst, const char* src) {
    lrc::game::AssignNativeName(dst, src);
}
lrc::foundation::GlobalNameStorage* classMap() {
    return raceEditor.get<lrc::foundation::GlobalNameStorage*, 0x6388>();
}
const char* classText(int id) {
    return lrcGlobalNameText(classMap(), nullptr, id);
}
struct TemporaryName {
    explicit TemporaryName(const char* value) : id(lrcGlobalNameAcquire(classMap(), nullptr, value)) {}
    TemporaryName(const TemporaryName&) = delete;
    TemporaryName& operator=(const TemporaryName&) = delete;
    ~TemporaryName() {
        if (id != -1) lrcGlobalNameRelease(classMap(), nullptr, id);
    }
    int id;
};
const char* __fastcall selectionName(const NamedSelection* list, void*, int i) {
    if (i >= 0 && i < list->count) return classText(list->names[i]);
    const TemporaryName fallback(nullptr);
    return classText(fallback.id);
}
int __fastcall containsName(const NamedSelection* list, void*, const char* name) {
    const TemporaryName query(name);
    for (int i = 0; i < list->count; ++i) {
        const char* item = classText(list->names[i]);
        if (item == classText(query.id)) return i < list->count;
    }
    return 0;
}
template<int Offset> int matchesClass(const int* id) {
    const char* name = classText(*id);
    return name == classText(raceEditor.get<int, Offset>());
}
int __fastcall isMovingActor(const void*, void*, const int* id) { return matchesClass<0x6374>(id); }
int __fastcall isMovingAction(const void*, void*, const int* id) { return matchesClass<0x6370>(id); }
int __fastcall isScenePoint(const void*, void*, const int* id) { return matchesClass<0x636c>(id); }

void __fastcall selectPoint(NamedSelection* list, void*, int index, Flag on) {
    list->selection = on ? index : -1;
}
int __fastcall hasSelection(const NamedSelection* list) {
    return list->selection >= 0 && list->selection < list->count;
}
int __fastcall selectedIndex(const NamedSelection* list, void*, int slot) {
    return slot == 0 ? list->selection : -1;
}
Access<Action>* __fastcall channelProperties(const Access<Channels>* access, void*, int i) {
    const auto& channels = *access->owner;
    if (i < 0 || i >= channels.count) return nullptr;
    auto* action = channels.entries[i];
    return action ? action->methods->properties(action) : nullptr;
}

const char* __fastcall pointName(const Point* p) { return text(p->name); }
void __fastcall renamePoint(Point* p, void*, const char* value) { assign(p->name, value); }
Vec3* __fastcall pointPosition(const Point* p, void*, Vec3* out) {
    *out = p->position;
    return out;
}
Quaternion* __fastcall incomingOrientation(const Point* p, void*, Quaternion* out) {
    *out = p->incoming;
    return out;
}
Quaternion* __fastcall outgoingOrientation(const Point* p, void*, Quaternion* out) {
    *out = p->outgoing;
    return out;
}
void __fastcall movePoint(Point* p, void*, const Vec3* value) { p->position = *value; }
void __fastcall refreshPointAngles(Point* p) {
    const auto incoming = pointEulerAngles(p->incoming);
    p->methods->properties(p)->incoming = incoming;
    const auto outgoing = pointEulerAngles(p->outgoing);
    p->methods->properties(p)->outgoing = outgoing;
}
void __fastcall orientIncoming(Point* p, void*, const Quaternion* q, Flag defer) {
    if (!p->independent) p->outgoing = *q;
    p->incoming = *q;
    if (!defer) refreshPointAngles(p);
}
void __fastcall orientOutgoing(Point* p, void*, const Quaternion* q, Flag defer) {
    if (!p->independent) p->incoming = *q;
    p->outgoing = *q;
    if (!defer) refreshPointAngles(p);
}
void __fastcall resizeIncoming(Point* p, void*, float value) {
    lrc::cutscene::setTangentLength(p->inLength, p->outLength, p->independent != 0, value);
}
void __fastcall resizeOutgoing(Point* p, void*, float value) {
    lrc::cutscene::setTangentLength(p->outLength, p->inLength, p->independent != 0, value);
}
void __fastcall splitTangents(Point* p, void*, Flag split) {
    if (p->independent && !split) {
        lrc::cutscene::linkTangentOrientations(p->incoming, p->outgoing);
        refreshPointAngles(p);
    }
    p->independent = split;
}

void __fastcall savePoint(Point* p, void*, DataBlock* block) {
    block->SetStr(raceText_name_2, p->methods->name(p));
    Vec3 position;
    p->methods->position(p, &position);
    block->SetPoint3(raceText_pos, {position.x, position.y, position.z});
    const auto in = pointEulerAngles(p->incoming);
    const auto out = pointEulerAngles(p->outgoing);
    block->SetPoint3(raceText_inOrientInEulerAngles, {in.x, in.y, in.z});
    block->SetPoint3(raceText_outOrientInEulerAngles, {out.x, out.y, out.z});
    block->SetReal(raceText_inTangentLength, p->methods->inLength(p));
    // The original writer spells this key differently from the reader.
    block->SetReal(raceText_outTangentLenth, p->methods->outLength(p));
    block->SetBool(raceText_angleFlag, p->methods->independent(p));
    block->SetBool(raceText_selected, p->methods->selected(p));
}
void __fastcall loadPoint(Point* p, void*, const DataBlock* block) {
    p->methods->select(p, block->GetBool(raceText_selected));
    p->methods->split(p, block->GetBool(raceText_angleFlag));
    p->methods->lengthOut(p, block->GetReal(raceText_outTangentLength));
    p->methods->lengthIn(p, block->GetReal(raceText_inTangentLength));
    const auto vector = [block](const char* key) {
        const auto v = block->GetPoint3(key);
        return Vec3{v.x, v.y, v.z};
    };
    const auto out = pointEuler(vector(raceText_outOrientInEulerAngles));
    p->methods->orientOut(p, &out, 1);
    const auto in = pointEuler(vector(raceText_inOrientInEulerAngles));
    p->methods->orientIn(p, &in, 1);
    const auto pos = vector(raceText_pos);
    p->methods->move(p, &pos);
    p->methods->rename(p, block->GetStr(raceText_name_2, raceText_empty));
    refreshPointAngles(p);
}

struct Field {
    const char* name;
    PropertyType type;
};
const Field pointFields[] = {
    {raceText_name_2, PropertyType::Missing}, // The name has a getter but reports type 0.
    {raceText_inOrientEulerAngles, PropertyType::Vector},
    {raceText_outOrientEulerAngles, PropertyType::Vector},
    {raceText_inTangentLength, PropertyType::Real},
    {raceText_outTangentLength, PropertyType::Real},
    {raceText_angleFlag, PropertyType::Boolean},
    {raceText_pos, PropertyType::Vector},
    {raceText_selected, PropertyType::Boolean}
};
const Field actorFields[] = {
    {raceText_name_2, PropertyType::String}, {raceText_className, PropertyType::String}
};
const Field actionFields[] = {
    {raceText_name_2, PropertyType::String}, {raceText_startTime, PropertyType::Real},
    {raceText_duration, PropertyType::Real}, {raceText_movingType, PropertyType::Integer},
    {raceText_targetPointName, PropertyType::String}
};
const Field trackFields[] = {
    {raceText_duration, PropertyType::Real}, {raceText_looping, PropertyType::Boolean},
    {raceText_actions, PropertyType::Object}
};
template<std::size_t N>
Field field(const Field (&fields)[N], int i) {
    return static_cast<unsigned>(i) < N ? fields[i] : Field{nullptr, PropertyType::Missing};
}
PropertyType __fastcall pointFieldType(const void*, void*, int i) { return field(pointFields, i).type; }
const char* __fastcall pointFieldName(const void*, void*, int i) { return field(pointFields, i).name; }
PropertyType __fastcall actorFieldType(const void*, void*, int i) { return field(actorFields, i).type; }
const char* __fastcall actorFieldName(const void*, void*, int i) { return field(actorFields, i).name; }
PropertyType __fastcall actionFieldType(const void*, void*, int i) { return field(actionFields, i).type; }
const char* __fastcall actionFieldName(const void*, void*, int i) { return field(actionFields, i).name; }
PropertyType __fastcall trackFieldType(const void*, void*, int i) { return field(trackFields, i).type; }
const char* __fastcall trackFieldName(const void*, void*, int i) { return field(trackFields, i).name; }

Vec3* __fastcall pointVector(PointAccess* view, void*, Vec3* out, int i) {
    switch (i) {
    case 1: *out = view->incoming; break;
    case 2: *out = view->outgoing; break;
    case 6: view->base.owner->methods->position(view->base.owner, out); break;
    default: *out = {}; break;
    }
    return out;
}
int __fastcall setPointVector(PointAccess* view, void*, int i, const Vec3* value) {
    auto* p = view->base.owner;
    if (i == 6) {
        p->methods->move(p, value);
        return 1;
    }
    if (i != 1 && i != 2) return 0;
    (i == 1 ? view->incoming : view->outgoing) = *value;
    if (!p->methods->independent(p))
        (i == 1 ? view->outgoing : view->incoming) = *value;
    const auto q = pointEuler(*value);
    if (i == 1) p->methods->orientIn(p, &q, 1);
    else p->methods->orientOut(p, &q, 1);
    return 1;
}
int __fastcall pointFlag(PointAccess* view, void*, int i) {
    auto* p = view->base.owner;
    if (i == 5) return p->methods->independent(p);
    if (i == 7) return p->methods->selected(p);
    return 0;
}
int __fastcall setPointFlag(PointAccess* view, void*, int i, Flag value) {
    auto* p = view->base.owner;
    if (i == 5) p->methods->split(p, value);
    else if (i == 7) p->methods->select(p, value);
    else return 0;
    return 1;
}
float __fastcall pointLength(PointAccess* view, void*, int i) {
    auto* p = view->base.owner;
    if (i == 3) return p->methods->inLength(p);
    if (i == 4) return p->methods->outLength(p);
    return 0;
}
int __fastcall setPointLength(PointAccess* view, void*, int i, float value) {
    auto* p = view->base.owner;
    if (i == 3) p->methods->lengthIn(p, value);
    else if (i == 4) p->methods->lengthOut(p, value);
    else return 0;
    return 1;
}
const char* __fastcall pointString(PointAccess* view, void*, int i) {
    auto* p = view->base.owner;
    return i == 0 ? p->methods->name(p) : nullptr;
}
int __fastcall setPointString(PointAccess* view, void*, int i, const char* value) {
    if (i != 0) return 0;
    auto* p = view->base.owner;
    p->methods->rename(p, value);
    return 1;
}

const char* __fastcall actorName(const Actor* actor) { return text(actor->name); }
int __fastcall renameActor(Actor* actor, void*, const char* value) {
    assign(actor->name, value);
    return 1;
}
const char* __fastcall actorString(Access<Actor>* view, void*, int i) {
    auto* actor = view->owner;
    if (i == 0) return actor->methods->name(actor);
    if (i == 1) return actor->methods->className(actor);
    return nullptr;
}
int __fastcall loadActor(Actor* actor, void*, const DataBlock* block) {
    const auto* name = block->GetStr(raceText_name_2, actor->methods->name(actor));
    return actor->methods->rename(actor, name);
}
int __fastcall saveActor(Actor* actor, void*, DataBlock* block) {
    return block->SetStr(raceText_name_2, actor->methods->name(actor));
}

float __fastcall actionTime(const Access<Action>* view, void*, int i) {
    if (i == 1) return view->owner->start;
    if (i == 2) return view->owner->duration;
    return 0;
}
int __fastcall setActionTime(Access<Action>* view, void*, int i, float value) {
    auto* action = view->owner;
    if (i == 1) action->methods->setStart(action, value);
    else if (i == 2) action->methods->setDuration(action, value);
    else return 0;
    return 1;
}
// The base action acknowledges writes to its class name without changing it.
int __fastcall acceptActionName(const void*, void*, int i, const char*) { return i == 0; }
int __fastcall movingType(const Access<Action>* view, void*, int i) {
    return i == 3 ? view->owner->movingType : 0;
}
int __fastcall setMovingType(Access<Action>* view, void*, int i, int value) {
    if (i != 3) return 0;
    view->owner->movingType = value;
    return 1;
}
PropertyType __fastcall baseActionType(const void*, void*, int i) {
    return i < 3 ? field(actionFields, i).type : PropertyType::Missing;
}
const char* __fastcall baseActionName(const void*, void*, int i) {
    return i < 3 ? field(actionFields, i).name : nullptr;
}
const char* __fastcall baseActionString(Access<Action>* view, void*, int i) {
    auto* action = view->owner;
    return i == 0 ? classText(*action->methods->classId(action)) : nullptr;
}
const char* __fastcall actionString(Access<Action>* view, void*, int i) {
    return i == 4 ? text(view->owner->targetName) : baseActionString(view, nullptr, i);
}
void setTargetName(Action* action, const char* name) {
    assign(action->targetName, name);
    action->target = nullptr;
}
int __fastcall setActionString(Access<Action>* view, void*, int i, const char* value) {
    if (i != 4) return 0;
    setTargetName(view->owner, value);
    return 1;
}
void __fastcall saveTiming(const Action* action, void*, DataBlock* block) {
    block->SetReal(raceText_startTime, action->start);
    block->SetReal(raceText_duration, action->duration);
}
void __fastcall saveAction(const Action* action, void*, DataBlock* block) {
    saveTiming(action, nullptr, block);
    block->SetInt(raceText_movingType, action->movingType);
    block->SetStr(raceText_targetPointName, text(action->targetName));
}
void __fastcall loadTiming(Action* action, void*, const DataBlock* block) {
    action->start = block->GetReal(raceText_startTime, action->start);
    action->duration = block->GetReal(raceText_duration, action->duration);
}
void __fastcall loadAction(Action* action, void*, const DataBlock* block) {
    loadTiming(action, nullptr, block);
    action->movingType = block->GetInt(raceText_movingType, 0);
    setTargetName(action, block->GetStr(raceText_targetPointName, raceText_empty));
}

void __fastcall saveTrack(const Track* track, void*, DataBlock* block) {
    if (auto* actor = track->actor) {
        block->SetStr(raceText_actorClassId, classText(*actor->methods->classId(actor)));
    } else {
        const TemporaryName empty(raceText_empty);
        block->SetStr(raceText_actorClassId, classText(empty.id));
    }
    auto* actor = track->actor;
    block->SetStr(raceText_actorname, actor ? actor->methods->name(actor) : raceText_empty);
    block->SetBool(raceText_looping, track->looping);
    block->SetReal(raceText_duration, track->duration);
    auto& events = raceFrame.get<lrc::foundation::GlobalNameStorage*, 0x14>();
    block->SetStr(raceText_startEventId, lrcGlobalNameText(events, nullptr, track->startEvent));
    block->SetStr(raceText_endEventId, lrcGlobalNameText(events, nullptr, track->endEvent));
    auto& actions = block->AddBlock(raceText_Actions);
    for (int i = 0; i < track->actions.count; ++i) {
        auto& item = actions.AddBlock(raceText_Action);
        auto* action = track->actions.entries[i];
        item.SetStr(raceText_classId, classText(*action->methods->classId(action)));
        action = track->actions.entries[i];
        action->methods->save(action, &item);
    }
}
float __fastcall trackDuration(const Access<Track>* view, void*, int i) {
    return i == 0 ? view->owner->duration : 0;
}
int __fastcall trackLooping(const Access<Track>* view, void*, int i) {
    return i == 1 ? view->owner->looping : 0;
}
int __fastcall setTrackDuration(Access<Track>* view, void*, int i, float value) {
    if (i != 0) return 0;
    view->owner->duration = value;
    return 1;
}
int __fastcall setTrackLooping(Access<Track>* view, void*, int i, Flag value) {
    if (i != 1) return 0;
    view->owner->looping = value;
    return 1;
}

Vec3* __fastcall actorPosition(const Actor* actor, void*, Vec3* out) {
    *out = actor->position;
    return out;
}
Quaternion* __fastcall actorOrientation(const Actor* actor, void*, Quaternion* out) {
    *out = actor->orientation;
    return out;
}
void __fastcall moveActor(Actor* actor, void*, const Vec3* pos) { actor->position = *pos; }
void __fastcall rotateActor(Actor* actor, void*, const Quaternion* q) { actor->orientation = *q; }

Point* findTarget(const Action* action) {
    auto& list = raceEditor.get<PointList*, 0x6378>();
    const auto index = list->methods->indexOf(list, text(action->targetName));
    return list->methods->at(list, index);
}
Point* __fastcall resolveTarget(Action* action) {
    if (!action->target) action->target = findTarget(action);
    return action->target;
}
// Drawing code also asks for these four coefficients as separate outputs.
void __fastcall bezierCoefficients(const Vec3* a, const Vec3* b, const Vec3* c, const Vec3* d,
                                    Vec3* cubic, Vec3* quadratic, Vec3* linear, Vec3* constant) {
    const auto curve = CubicSegment::fromBezier(*a, *b, *c, *d);
    *cubic = curve.cubic;
    *quadratic = curve.quadratic;
    *linear = curve.linear;
    *constant = curve.constant;
}
int __fastcall beginMotion(Actor* actor, void*, Action* action) {
    if (!(action->duration >= 1e-10f)) return 1;
    Vec3 start, end;
    Quaternion from, to;
    actor->methods->position(actor, &start);
    actor->methods->orientation(actor, &from);
    const auto b = offsetAlongLocalZ(start, from, actor->methods->length(actor));
    auto* target = resolveTarget(action);
    if (!target) return 0;
    target->methods->position(target, &end);
    target->methods->incoming(target, &to);
    const bool split = target->methods->independent(target) != 0;
    const auto length = target->methods->inLength(target);
    const auto c = offsetAlongLocalZ(end, to, split ? length : -length);
    actor->segment = CubicSegment::fromBezier(start, b, c, end);
    return 1;
}
int __fastcall updateMotion(Actor* actor, void*, const Action* action, float elapsed, float) {
    const auto position = actor->segment.evaluate(elapsed / action->duration);
    actor->methods->move(actor, &position);
    return 1;
}
int __fastcall finishMotion(Actor* actor, void*, const Action* action) {
    // Finishing resolves by name again, even if beginMotion cached a different point.
    auto* target = findTarget(action);
    if (!target) return 0;
    Vec3 end;
    target->methods->position(target, &end);
    actor->methods->move(actor, &end);
    actor->methods->setLength(actor, target->methods->outLength(target));
    Quaternion orientation;
    target->methods->outgoing(target, &orientation);
    actor->methods->rotate(actor, &orientation);
    return 1;
}
} // namespace film
// Unqualified names are required by the remaining inline assembly callers.
using film::resolveTarget;
using film::bezierCoefficients;
} // namespace
