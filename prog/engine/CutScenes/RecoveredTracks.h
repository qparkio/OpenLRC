#pragma once

#include "RecoveredCutscene.h"
#include "../ScriptSys/PropertyAccess.h"
#include <memory>
#include <vector>
namespace lrc::foundation { class DObjectRegistry; }

namespace lrc::cutscene {

enum class ActorKind { MovingPoint, Camera };
enum class ActionKind { MovingPoint, CameraMove, CameraOrientation, CameraPointing, CameraFov };

// These identifiers are serialized strings, not the shorter editor class names.
const char* actorClassId(ActorKind) noexcept;
const char* actionClassId(ActionKind) noexcept;

// A typed owner for one of the five proven native action classes. The underlying
// camera/moving-point objects execute the independently recovered lifecycle.
class SceneAction {
public:
    explicit SceneAction(ActionKind);
    ActionKind kind() const noexcept { return kind_; }
    const char* classId() const noexcept;
    ActionTiming& timing() noexcept;
    const ActionTiming& timing() const noexcept;
    CameraAction* camera() noexcept { return camera_.get(); }
    MovingPointAction* movingPoint() noexcept { return moving_.get(); }
    void load(const foundation::DataBlock&);
    void save(foundation::DataBlock&) const; // moving-point save: 008090BC
    dagor::script::PropertyAccess& properties(foundation::DObjectRegistry&);
private:
    ActionKind kind_;
    dagor::script::PropertyCache properties_;
    std::unique_ptr<CameraAction> camera_;
    std::unique_ptr<MovingPointAction> moving_;
};

class ActorRegistry;
class SceneActor {
public:
    explicit SceneActor(ActorKind); // native factories: 00801738 / 008019A8
    ~SceneActor() noexcept(false); // 00803D14 cache lifetime
    ActorKind kind() const noexcept { return kind_; }
    const char* classId() const noexcept;
    std::string name;
    CameraActor* camera() noexcept { return camera_.get(); }
    MovingPointActor* movingPoint() noexcept { return moving_.get(); }
    void load(const foundation::DataBlock&); // 00806D44: name only
    void save(foundation::DataBlock&) const; // 00806D6C: name only
    std::unique_ptr<SceneAction> createAction(const std::string&) const; // 008086B0 / 0080AB2C
    const char* listedAction(int index) const; // 00808670 / 0080AAEC
    int listedActionCount() const noexcept;
    bool begin(SceneAction&, ActorRegistry&, PointResolver&);
    bool update(SceneAction&, float elapsed, float dt);
    bool finish(SceneAction&, PointResolver&);
    dagor::script::PropertyAccess& properties(foundation::DObjectRegistry&);
private:
    ActorKind kind_;
    // Native actors have no virtual deleting destructor. Portable owner teardown
    // releases this cache; original actor teardown is still a separate gap.
    dagor::script::PropertyCache properties_;
    std::unique_ptr<CameraActor> camera_;
    std::unique_ptr<MovingPointActor> moving_;
};

class ActorFactory {
public:
    virtual ~ActorFactory() = default;
    virtual std::unique_ptr<SceneActor> create(const std::string& classId) = 0;
};
class BuiltinActorFactory final : public ActorFactory {
public:
    explicit BuiltinActorFactory(ActorKind kind) : kind_(kind) {}
    std::unique_ptr<SceneActor> create(const std::string&) override;
private:
    ActorKind kind_;
};
class ActorFactories {
public:
    // Registration/ownership adapter. Factories remain owned by their caller.
    void add(ActorFactory& factory) { factories_.push_back(&factory); }
    std::unique_ptr<SceneActor> create(const std::string&) const; // 00809458
private:
    std::vector<ActorFactory*> factories_;
};

// The native director list is non-owning; loaded actors also occur in a distinct
// global list used for serialization. Do not conflate that list with the registry.
class ActorRegistry final : public ActorResolver {
public:
    bool add(SceneActor*); // 00809B68: ignores null/duplicate names
    SceneActor* at(int) const noexcept; // 00809C88
    SceneActor* find(const std::string&) const noexcept;
    MovingPointSource* findMovingPoint(const std::string&) override;
    std::size_t size() const noexcept { return actors_.size(); }
private:
    std::vector<SceneActor*> actors_;
};

class ActorLibrary {
public:
    // Appends; a duplicate name aborts the remainder of the whole load, while
    // unknown class IDs are skipped. It does not clear the director or library.
    void load(const foundation::DataBlock&, ActorRegistry&, const ActorFactories&); // 00809D38
    void save(foundation::DataBlock&) const; // 00809CAC
    std::size_t size() const noexcept { return actors_.size(); }
    SceneActor* at(int) const noexcept;
private:
    std::vector<std::unique_ptr<SceneActor>> actors_;
};

class Track {
public:
    ~Track() noexcept(false); // 00804354 native ownership order
    SceneActor* actor = nullptr; // borrowed from the director, never deleted here
    std::vector<std::unique_ptr<SceneAction>> actions;
    float duration = 0;
    std::string startEvent, endEvent;
    bool looping = false;
    bool active = false;
    float currentTime = 0;
    void start() noexcept; // 0080447C: only currentTime=0, active=true
    void load(const foundation::DataBlock&, ActorRegistry&); // 008047A8
    void save(foundation::DataBlock&) const; // 008045EC
private:
    dagor::script::PropertyCache lifetimeProperties_;
};

class TrackCollection {
public:
    Track& append(); // 0080C790: constructs and appends an empty track
    void swap(int first, int second) noexcept; // 0080D12C after Lua index conversion
    void load(const foundation::DataBlock&, ActorRegistry&); // 0080C4E8, clears first
    void save(foundation::DataBlock&) const; // 0080C488, clears entire Tracks block
    void trigger(const std::string& event); // 0080C3B0: starts every matching track
    void clear() noexcept; // 0080C424: deletes tracks and their actions
    Track* at(int) const noexcept;
    int indexOf(const Track*) const noexcept; // 0080D038
    bool remove(int); // 0080D0A0
    std::size_t size() const noexcept { return tracks_.size(); }
private:
    std::vector<std::unique_ptr<Track>> tracks_;
};

// A timeline update is deliberately absent: the current native call graph proves
// start/reset and the action dispatchers, but not a track scheduling algorithm.

} // namespace lrc::cutscene
