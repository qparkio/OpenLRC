#include "RecoveredTracks.h"
#include "CutsceneObjectLifetime.h"
#include "../recovery/foundation_datablock.h"
#include <stdexcept>

namespace lrc::cutscene {
namespace {
using foundation::DataBlock;
constexpr const char* actorIds[] = {
    "CLSID_CutSceneMovingPointActor", "CLSID_CutSceneCameraActor"
};
constexpr const char* actionIds[] = {
    "CLSID_CutSceneMovingPointAction", "CLSID_CutSceneCameraActionMove",
    "CLSID_CutSceneCameraActionOrientation", "CLSID_CutSceneCameraActionPointing",
    "CLSID_CutSceneCameraActionChangeFov"
};
bool named(const DataBlock& block, const char* name) {
    const char* actual = block.BlockName();
    return actual && std::string(actual) == name;
}
// Native 006856D8 clears content while retaining this block's name/shared pool.
// DataBlock::Reset creates a fresh root and therefore is not interchangeable.
void clearContents(DataBlock& block) {
    while (block.ParamCount()) {
        const char* name = block.ParamName(0);
        const std::string stable = name ? name : "";
        if (!block.RemoveParams(name ? stable.c_str() : nullptr))
            throw std::logic_error("cannot clear unnamed DataBlock parameter");
    }
    while (block.BlockCount()) {
        const char* name = block.GetBlock(0)->BlockName();
        const std::string stable = name ? name : "";
        if (!block.RemoveBlocks(name ? stable.c_str() : nullptr))
            throw std::logic_error("cannot clear unnamed DataBlock child");
    }
}
}

const char* actorClassId(ActorKind kind) noexcept { return actorIds[static_cast<int>(kind)]; }
const char* actionClassId(ActionKind kind) noexcept { return actionIds[static_cast<int>(kind)]; }

SceneAction::SceneAction(ActionKind kind) : kind_(kind) {
    switch (kind) {
    case ActionKind::MovingPoint: moving_ = std::make_unique<MovingPointAction>(); break;
    case ActionKind::CameraMove: camera_ = std::make_unique<CameraMove>(); break;
    case ActionKind::CameraOrientation: camera_ = std::make_unique<CameraOrientation>(); break;
    case ActionKind::CameraPointing: camera_ = std::make_unique<CameraPointing>(); break;
    case ActionKind::CameraFov: camera_ = std::make_unique<CameraChangeFov>(); break;
    }
}
const char* SceneAction::classId() const noexcept { return actionClassId(kind_); }
ActionTiming& SceneAction::timing() noexcept { return camera_ ? static_cast<ActionTiming&>(*camera_) : *moving_; }
const ActionTiming& SceneAction::timing() const noexcept { return camera_ ? static_cast<const ActionTiming&>(*camera_) : *moving_; }
void SceneAction::load(const DataBlock& block) {
    const DataBlockParameters parameters(block);
    if (camera_) camera_->load(parameters);
    else moving_->load(parameters);
}
void SceneAction::save(DataBlock& block) const {
    DataBlockParameters parameters(block);
    if (camera_) camera_->save(parameters);
    else {
        moving_->ActionTiming::save(parameters);
        parameters.setInt("movingType", moving_->movingType);
        parameters.setString("targetPointName", moving_->targetPointName);
    }
}

SceneActor::SceneActor(ActorKind kind) : kind_(kind) {
    if (kind == ActorKind::Camera) camera_ = std::make_unique<CameraActor>();
    else moving_ = std::make_unique<MovingPointActor>();
}
SceneActor::~SceneActor() noexcept(false) {
    properties_.reset(nullptr, nullptr);
}

Track::~Track() noexcept(false) {
    DestroyHostTrack(*this, lifetimeProperties_);
}
const char* SceneActor::classId() const noexcept { return actorClassId(kind_); }
void SceneActor::load(const DataBlock& block) {
    const char* value = block.GetStr("name", name.c_str());
    name = value ? value : "";
}
void SceneActor::save(DataBlock& block) const { block.SetStr("name", name.c_str()); }
std::unique_ptr<SceneAction> SceneActor::createAction(const std::string& id) const {
    const int first = kind_ == ActorKind::MovingPoint ? 0 : 1;
    const int last = kind_ == ActorKind::MovingPoint ? 1 : 5;
    for (int i = first; i < last; ++i)
        if (id == actionIds[i]) return std::make_unique<SceneAction>(static_cast<ActionKind>(i));
    return nullptr;
}
int SceneActor::listedActionCount() const noexcept { return moving_ ? 1 : 3; }
const char* SceneActor::listedAction(int index) const {
    if (index < 0 || index >= listedActionCount()) throw std::out_of_range("cutscene action class index");
    return actionIds[moving_ ? 0 : index + 1];
}
bool SceneActor::begin(SceneAction& action, ActorRegistry& actors, PointResolver& points) {
    if (camera_ && action.camera()) return camera_->begin(*action.camera(), actors);
    if (moving_ && action.movingPoint()) return moving_->begin(*action.movingPoint(), points);
    throw std::invalid_argument("action does not belong to this cutscene actor");
}
bool SceneActor::update(SceneAction& action, float elapsed, float dt) {
    if (camera_ && action.camera()) return camera_->update(*action.camera(), elapsed, dt);
    if (moving_ && action.movingPoint()) return moving_->update(*action.movingPoint(), elapsed, dt);
    throw std::invalid_argument("action does not belong to this cutscene actor");
}
bool SceneActor::finish(SceneAction& action, PointResolver& points) {
    if (camera_ && action.camera()) return camera_->finish(*action.camera());
    if (moving_ && action.movingPoint()) return moving_->finish(*action.movingPoint(), points);
    throw std::invalid_argument("action does not belong to this cutscene actor");
}
std::unique_ptr<SceneActor> BuiltinActorFactory::create(const std::string& id) {
    return id == actorClassId(kind_) ? std::make_unique<SceneActor>(kind_) : nullptr;
}
std::unique_ptr<SceneActor> ActorFactories::create(const std::string& id) const {
    for (auto* factory : factories_) {
        auto actor = factory->create(id);
        if (actor) return actor;
    }
    return nullptr;
}

SceneActor* ActorRegistry::at(int index) const noexcept {
    return index >= 0 && static_cast<std::size_t>(index) < actors_.size() ? actors_[index] : nullptr;
}
SceneActor* ActorRegistry::find(const std::string& name) const noexcept {
    for (auto* actor : actors_) if (actor->name == name) return actor;
    return nullptr;
}
bool ActorRegistry::add(SceneActor* actor) {
    if (!actor || find(actor->name)) return false;
    actors_.push_back(actor);
    return true;
}
MovingPointSource* ActorRegistry::findMovingPoint(const std::string& name) {
    auto* actor = find(name);
    return actor ? actor->movingPoint() : nullptr;
}
SceneActor* ActorLibrary::at(int index) const noexcept {
    return index >= 0 && static_cast<std::size_t>(index) < actors_.size() ? actors_[index].get() : nullptr;
}
void ActorLibrary::load(const DataBlock& root, ActorRegistry& registry, const ActorFactories& factories) {
    const auto* container = root.GetBlockByName("Actors");
    if (!container) return;
    for (int i = 0; i < container->BlockCount(); ++i) {
        const auto& block = *container->GetBlock(i);
        if (!named(block, "Actor")) continue;
        const char* id = block.GetStr("classId");
        if (!id || !*id) continue;
        auto actor = factories.create(id);
        if (!actor) continue;
        actor->load(block);
        if (registry.find(actor->name)) return;
        registry.add(actor.get());
        actors_.push_back(std::move(actor));
    }
}
void ActorLibrary::save(DataBlock& root) const {
    auto& container = root.GetOrAddBlock("Actors");
    container.RemoveBlocks("Actor");
    for (const auto& actor : actors_) {
        auto& block = container.AddBlock("Actor");
        block.SetStr("classId", actor->classId());
        actor->save(block);
    }
}

void Track::start() noexcept { currentTime = 0; active = true; }
void Track::load(const DataBlock& block, ActorRegistry& registry) {
    const char* actorName = block.GetStr("actorname");
    actor = registry.find(actorName ? actorName : "");
    const char* expected = block.GetStr("actorClassId");
    if (actor && std::string(actor->classId()) != (expected ? expected : ""))
        throw std::invalid_argument("cutscene actor name/classId mismatch");
    looping = block.GetBool("looping", 0) != 0;
    duration = block.GetReal("duration", 0);
    const char* start = block.GetStr("startEventId");
    const char* end = block.GetStr("endEventId");
    startEvent = start ? start : "";
    endEvent = end ? end : "";
    const auto* container = block.GetBlockByName("Actions");
    actions.clear();
    if (!container || !actor) return;
    for (int i = 0; i < container->BlockCount(); ++i) {
        const auto& child = *container->GetBlock(i);
        if (!named(child, "Action")) continue;
        const char* id = child.GetStr("classId");
        if (!id || !*id) continue;
        auto action = actor->createAction(id);
        if (!action) continue;
        action->load(child);
        actions.push_back(std::move(action));
    }
}
void Track::save(DataBlock& block) const {
    block.SetStr("actorClassId", actor ? actor->classId() : "");
    block.SetStr("actorname", actor ? actor->name.c_str() : "");
    block.SetBool("looping", looping ? 1 : 0);
    block.SetReal("duration", duration);
    block.SetStr("startEventId", startEvent.c_str());
    block.SetStr("endEventId", endEvent.c_str());
    auto& container = block.AddBlock("Actions");
    for (const auto& action : actions) {
        auto& child = container.AddBlock("Action");
        child.SetStr("classId", action->classId());
        action->save(child);
    }
}
void TrackCollection::load(const DataBlock& root, ActorRegistry& registry) {
    clear();
    const auto* container = root.GetBlockByName("Tracks");
    if (!container) return;
    for (int i = 0; i < container->BlockCount(); ++i) {
        const auto& child = *container->GetBlock(i);
        if (!named(child, "Track")) continue;
        tracks_.push_back(std::make_unique<Track>());
        tracks_.back()->load(child, registry);
    }
}
void TrackCollection::save(DataBlock& root) const {
    auto& container = root.GetOrAddBlock("Tracks");
    clearContents(container);
    container.RemoveBlocks("Track");
    for (const auto& track : tracks_) track->save(container.AddBlock("Track"));
}
void TrackCollection::trigger(const std::string& event) {
    for (auto& track : tracks_) if (track->startEvent == event) track->start();
}
void TrackCollection::clear() noexcept { tracks_.clear(); }
Track* TrackCollection::at(int index) const noexcept {
    return index >= 0 && static_cast<std::size_t>(index) < tracks_.size() ? tracks_[index].get() : nullptr;
}
int TrackCollection::indexOf(const Track* track) const noexcept {
    for (std::size_t i = 0; i < tracks_.size(); ++i) if (tracks_[i].get() == track) return static_cast<int>(i);
    return -1;
}
bool TrackCollection::remove(int index) {
    if (index < 0 || static_cast<std::size_t>(index) >= tracks_.size()) return false;
    tracks_.erase(tracks_.begin() + index);
    return true;
}
} // namespace lrc::cutscene
