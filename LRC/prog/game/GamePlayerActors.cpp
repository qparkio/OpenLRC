#include "GamePlayerActors.h"
#include "GameVehicleSceneServices.h"
#include "PlayerTab.h"
#include "car/VehicleDriver.h"
#include "integration/GameFoundationBridge.h"
#include "integration/GameActorEngine.h"
#include "GameActorChoices.h"
#include <cstring>
#include <memory>
#include <stdexcept>

namespace {
using lrc::game::GameFoundationBridge;
lrc::game::GamePlayerActorServices* activeActors = nullptr;

void assignString(NativeScoreString& target, const char* text) {
    // Inline native String assignment. In these bodies a null source differs
    // from a never-assigned local String, and blockSize runs on realloc(NULL).
    std::int32_t needed = 1;
    if (text) needed = static_cast<std::int32_t>(std::strlen(text)) + 1;
    char* destination;
    if (needed <= target.capacity) {
        target.count = needed;
        destination = target.characters;
    } else {
        auto* allocator = target.allocator;
        destination = static_cast<char*>(allocator->methods->reallocate(allocator, target.characters, needed));
        const auto capacity = allocator->methods->blockSize(allocator, destination);
        if (!destination) return;
        target.count = needed;
        target.capacity = static_cast<std::int32_t>(capacity);
        target.characters = destination;
    }
    if (text) std::memcpy(destination, text, needed);
    else *destination = 0;
}
struct ActorResourceName {
    NativeScoreString value{0, 0, nullptr, lrc_score_host::stringAllocator};
    explicit ActorResourceName(const char* text) {
        //004f57cc/59f8 skip assignment entirely for null, leaving count0.
        if (text) assignString(value, text);
    }
    ~ActorResourceName() {
        if (value.characters) value.allocator->methods->release(value.allocator, value.characters);
    }
    const char* text() const noexcept {
        return value.characters && value.count > 0 ? value.characters : "";
    }
};
void initializeEmptyString(NativeScoreString& value) {
    value = {0, 0, nullptr, lrc_score_host::stringAllocator};
    if (!value.allocator) value.allocator = lrc_score_host::requiredStringAllocator();
}

void initializeAnimationSet(NativeActorAnimationSet& value) {
    initializeEmptyString(value.name);
    value.sequence = nullptr;
    value.choices.initialize(GameFoundationBridge::Required().RequiredScoreAllocator()); //007a7e44
    value.current = value.transition = nullptr;
    value.selected = -1;
    value.repeats = 0;
    value.randomize = 1; // remaining3 bytes are not initialized by native ctor
}
void destroyAnimationSet(NativeActorAnimationSet& value) {
    if (value.choices.entries)
        value.choices.allocator->methods->release(value.choices.allocator, value.choices.entries);
    if (value.name.characters)
        value.name.allocator->methods->release(value.name.allocator, value.name.characters);
}
void resizeAnimationSets(NativeGameActorStorage& actor, std::int32_t needed) {
    auto& table = actor.sets;
    if (static_cast<std::uint32_t>(needed) > UINT32_MAX / sizeof(NativeActorAnimationSet))
        throw std::bad_alloc();
    if (table.capacity < needed) {
        auto* allocator = table.allocator;
        auto* replacement = static_cast<NativeActorAnimationSet*>(allocator->methods->reallocate(
            allocator, table.entries, needed * sizeof(NativeActorAnimationSet)));
        if (!replacement) throw std::bad_alloc();
        table.entries = replacement;
        const auto bytes = allocator->methods->blockSize(allocator, replacement);
        table.capacity = static_cast<std::int32_t>(bytes / sizeof(NativeActorAnimationSet));
    }
    const auto oldCount = table.count;
    if (oldCount < needed) {
        for (std::int32_t at = oldCount; at < needed; ++at)
            initializeAnimationSet(table.entries[at]);
    } else {
        for (std::int32_t at = needed; at < table.count; ++at)
            destroyAnimationSet(table.entries[at]);
    }
    table.count = needed;
}
int randomAnimationChoice(const NativeActorAnimationSet& set, std::uint32_t& seed) {
    return lrc::game::ChooseAnimation(set.choices, seed, [&](int index) {
        const auto& choice = set.choices.entries[index];
        return choice.node != set.current || set.repeats < choice.maximumRepeats;
    }, true);
}

void enqueueChoice(NativeActorAnimationSet& set, NativeActorAnimationState& state) {
    using lrc::game::EnqueueActorAnimation;
    const auto count = set.choices.count;
    if (count < 1 || !set.sequence) return;
    auto enqueue = [&](NativeActorAnimationNode* node) {
        if (node) EnqueueActorAnimation(set.sequence, &state, node, .03f, 0.f, 1);
    };
    if (count == 1) {
        enqueue(set.transition);
        enqueue(set.choices.entries[0].node);
    } else if (!set.randomize) {
        set.selected = set.selected >= 0 && set.selected < count - 1 ? set.selected + 1 : 0;
        auto* next = set.choices.entries[set.selected].node;
        enqueue(set.transition);
        enqueue(next);
        set.current = next;
    } else {
        const int index = randomAnimationChoice(set,
            lrc::game::GamePlayerActorServices::Required().animationRandom);
        auto* next = set.choices.entries[index].node;
        set.repeats = next != set.current ? 0 : set.repeats < INT32_MAX ? set.repeats + 1 : INT32_MAX;
        enqueue(next);
        set.current = next;
        set.selected = index;
    }
}

NativeActorAnimationNode* graphAnimationNode(NativeActorAnimationGraph& graph, const char* name) {
    const auto at = lrc::game::FindNativeGameName(graph.animationNames, name);
    return at == -1 ? nullptr : graph.animationNodes.entries[at];
}
const char* graphAnimationName(NativeActorAnimationGraph& graph, std::int32_t at) {
    if (at < 0 || at >= graph.animationNames.count) return nullptr;
    const auto* names = reinterpret_cast<const char* const*>(static_cast<std::uintptr_t>(graph.animationNames.names));
    return names[at];
}
bool showBlock(const lrc::foundation::DataBlock& block) {
    const auto* name = block.BlockName();
    return name && std::strcmp(name, "show") == 0;
}

NativeGameActorStorage* actorStorage(NativeGamePlayerActor* actor) {
    return reinterpret_cast<NativeGameActorStorage*>(actor); // actual derived native prefix
}
using Actor = NativeGamePlayerActor;
using ActorMethods = NativeGamePlayerActorMethods;
Actor* characterOf(Actor* actor) { return &actorStorage(actor)->character->actor; }

// A game character wraps an engine character with the same method table.
// Derive each adapter's argument list from its actual member type.
template<auto Method, class R, class... Args>
R __fastcall forwardCharacter(Actor* actor, void*, Args... args) {
    auto* character = characterOf(actor);
    return (character->methods->*Method)(character, args...);
}
template<auto Method, class R, class... Args>
void bindCharacter(R (__thiscall*& slot)(Actor*, Args...)) {
    using Signature = R (__thiscall*)(Actor*, Args...);
    slot = reinterpret_cast<Signature>(&forwardCharacter<Method, R, Args...>);
}

std::uint32_t __fastcall actorHasReferencesSlot(Actor* actor, void*) {
    return actorStorage(actor)->references != 0;
}
std::int32_t __fastcall actorSetReferencesSlot(Actor* actor, void*, std::int32_t count) {
    return actorStorage(actor)->references = count;
}
void __fastcall actorReleaseSlot(Actor* actor, void*) {
    if (actor) actor->methods->destroy(actor, 1);
}

void __fastcall actorAdvanceSlot(Actor* actor, void*, float dt) {
    auto* character = characterOf(actor);
    character->methods->advance(character, dt);
    auto& storage = *actorStorage(actor);
    auto* set = storage.currentSet;
    auto* state = storage.state;
    if (!storage.sets.count || !set || !set->sequence || !state) return;
    const auto* controller = reinterpret_cast<const NativeActorSequenceController*>(set->sequence);
    const auto* queue = state->methods->sequence(state, controller->sequenceParameter);
    if (queue && queue->items.count < 2) enqueueChoice(*set, *state);
}
void __fastcall actorPrepareSlot(Actor* actor, void*, std::uint32_t pass) {
    auto* character = characterOf(actor);
    character->methods->prepare(character, pass);
    const auto& storage = *actorStorage(actor);
    if (!storage.dynamic) return;

    const float ambient = storage.moving ? 1.f : .55f;
    const float directional = storage.moving ? .5f : .25f;
    const NativeScoreVector lights[9] = {
        {ambient, ambient, ambient}, {directional, directional, directional}
    };
    NativeActorPresentationData presentation;
    static_assert(sizeof(lights) == sizeof(presentation));
    std::memcpy(&presentation, lights, sizeof(lights));
    character = characterOf(actor);
    character->methods->setPresentation(character, &presentation);
}

// Only the underlying engine character supports cloning and resetting a pose.
// The registered game wrapper has a unique registry index and its own queue.
Actor* __fastcall actorCloneSlot(Actor*, void*, std::uint8_t) { return nullptr; }
void __fastcall actorResetAnimationSlot(Actor*, void*) {}

std::uint32_t __fastcall actorAnimationSlot(NativeGamePlayerActor* actor, void*, const char* name) {
    return lrc::game::SelectGameActorAnimation(actorStorage(actor), name);
}
std::uint32_t __fastcall actorLoadSlot(NativeGamePlayerActor* actor, void*, const char* path,
    std::uint32_t extraPath, std::uint8_t createInstance) {
    return lrc::game::LoadGameActor(actorStorage(actor), path, extraPath, createInstance);
}
void __fastcall actorDestroySlot(NativeGamePlayerActor* actor, void*, std::uint32_t flags) {
    lrc::game::DestroyGameActor(actorStorage(actor), flags);
}
}

namespace lrc::game {
NativePlayerUserOptions* playerUserOptions = nullptr; // BSS00930244, owner assigns it
NativePlayerUserOptions* NativeUserOptions() noexcept { return playerUserOptions; }
NativePlayerUserOptions* PeekUserOptions() noexcept { return playerUserOptions; }

GamePlayerActorServices::GamePlayerActorServices(ScoreContactServices& state,
    ScoreNativeTable<NativeGamePlayerActor*>& actors,
    std::uint32_t& animationRandom, std::uint32_t& continuousLeafClassId) noexcept
    : state(state), actors(actors), actorMethods{},
      animationRandom(animationRandom), continuousLeafClassId(continuousLeafClassId) {
    BindGameActorMethods(actorMethods);
}
GamePlayerActorServices::~GamePlayerActorServices() { Deactivate(); }
void GamePlayerActorServices::Activate() {
    if (activeActors && activeActors != this)
        throw std::logic_error("Only one LRC actor registry can be active");
    activeActors = this;
}
void GamePlayerActorServices::Deactivate() noexcept {
    if (activeActors == this) activeActors = nullptr;
}
GamePlayerActorServices& GamePlayerActorServices::Required() {
    if (!activeActors) throw std::logic_error("LRC actor services have not been activated");
    return *activeActors;
}
NativeGamePlayerActor* GamePlayerActorServices::Create(const char* resource) {
    auto* allocator = lrc_score_host::scoreAllocator;
    auto* memory = allocator->methods->allocate(allocator, sizeof(NativeGameActorStorage));
    if (!memory) throw std::bad_alloc();
    const auto cleanup = [](NativeGameActorStorage* value) { DestroyGameActor(value, 1); };
    std::unique_ptr<NativeGameActorStorage, decltype(cleanup)> value(
        new(memory) NativeGameActorStorage{}, cleanup);
    value->actor.methods = &actorMethods;
    value->registration = -1;
    initializeEmptyString(value->className);
    initializeEmptyString(value->groupName);
    value->sets.initialize(GameFoundationBridge::Required().RequiredScoreAllocator());
    value->character = CreateGameEngineCharacter();
    if (!value->character) return nullptr;

    auto* actor = &value->actor;
    if (!(actor->methods->load(actor, resource, 0, 1) & 0xffu)) return nullptr;
    int at = 0;
    while (at < actors.count && actors.entries[at]) ++at;
    if (at == actors.count) {
        at = actors.append(actor);
        if (at < 0) throw std::bad_alloc();
    } else actors.entries[at] = actor;
    value->registration = at;
    value.release();
    return actor;
}
void GamePlayerActorServices::Rename(NativeGamePlayerActor* actor, const char* group) {
    if (!actor) return;
    auto count = actors.count;
    for (std::int32_t at = 0; at < count; ++at) {
        auto* current = actors.entries[at];
        if (current != actor) continue;
        auto* storage = reinterpret_cast<NativeGameActorStorage*>(current);
        assignString(storage->groupName, group);
        count = actors.count; // matching paths reload it even on realloc failure
    }
}
void SetSpectatorGroupVisibility(const char* name, std::uint32_t value) { //00426d34
    auto& actors = GamePlayerActorServices::Required().actors;
    auto count = actors.count;
    for (std::int32_t at = 0; at < count; ++at) {
        auto* actor = actors.entries[at];
        if (!actor) continue; //null entries retain the preceding captured count
        const auto equal = _stricmp(ActorStringText(actorStorage(actor)->groupName), name) == 0;
        if (equal) {
            actorStorage(actors.entries[at])->visible = static_cast<std::uint8_t>(value);
            auto* character = &actorStorage(actors.entries[at])->character->actor;
            character->methods->setVisible(character, static_cast<std::uint8_t>(value));
        }
        count = actors.count; //both comparison outcomes reload the live registry count
    }
}
void SetSpectatorMovementFilter(const char* name) { //00426db4
    auto& actors = GamePlayerActorServices::Required().actors;
    auto count = actors.count;
    for (std::int32_t at = 0; at < count; ++at) {
        auto* actor = actors.entries[at];
        if (!actor || !actorStorage(actor)->dynamic) continue;
        if (name) {
            const auto equal = _stricmp(ActorStringText(actorStorage(actor)->className), name) == 0;
            actorStorage(actors.entries[at])->moving = equal ? 1 : 0;
        } else {
            actorStorage(actor)->moving = 0;
            actor = actors.entries[at];
            NativeScoreVector position;
            actor->methods->getPosition(actor, &position);
            NativeVehicleSceneLightOutput lighting;
            QueryVehicleSceneLighting(&position, &lighting); //same real scene lighting owner as vehicles
            NativeActorPresentationData presentation;
            std::memcpy(presentation.words, lighting.values, sizeof(presentation)); //explicit borrowed-layout bridge
            actor = actors.entries[at];
            actor->methods->setPresentation(actor, &presentation);
        }
        count = actors.count;
    }
}
std::int32_t FindActorGraphParameter(NativeActorAnimationGraph* graph, const char* name) {
    return FindNativeGameName(graph->parameters, name);
}
std::int32_t FindNativeGameName(const foundation::NameMap32& map, const char* name) {
    if (!name) return -1;
    const auto count = map.count;
    if (count <= 0) return -1;
    auto** names = reinterpret_cast<const char**>(static_cast<std::uintptr_t>(map.names));
    for (std::int32_t at = 0; at < count; ++at)
        if (std::strcmp(names[at], name) == 0) return at;
    return -1;
}
// Original 00698C88 uses ECX for the NameMap and pops one stack argument.
// The semantic two-argument cdecl lookup cannot be called directly by lifted code.
extern "C" std::int32_t __fastcall lrcHost_00698c88(
    const foundation::NameMap32* map, void*, const char* name) {
    return FindNativeGameName(*map, name);
}
void BindGameActorMethods(NativeGamePlayerActorMethods& methods) {
    bindCharacter<&ActorMethods::bounds>(methods.bounds);
    bindCharacter<&ActorMethods::cullingStatus>(methods.cullingStatus);
    bindCharacter<&ActorMethods::getPresentation>(methods.getPresentation);
    bindCharacter<&ActorMethods::submit>(methods.submit);
    methods.hasReferences = reinterpret_cast<decltype(methods.hasReferences)>(&actorHasReferencesSlot);
    methods.setReferences = reinterpret_cast<decltype(methods.setReferences)>(&actorSetReferencesSlot);
    methods.release = reinterpret_cast<decltype(methods.release)>(&actorReleaseSlot);
    bindCharacter<&ActorMethods::setBasis>(methods.setBasis);
    bindCharacter<&ActorMethods::setTransform>(methods.setTransform);
    bindCharacter<&ActorMethods::setPosition>(methods.setPosition);
    bindCharacter<&ActorMethods::setAngles>(methods.setAngles);
    bindCharacter<&ActorMethods::getTransform>(methods.getTransform);
    bindCharacter<&ActorMethods::evaluatePosition>(methods.evaluatePosition);
    bindCharacter<&ActorMethods::getPosition>(methods.getPosition);
    bindCharacter<&ActorMethods::setVisible>(methods.setVisible);
    bindCharacter<&ActorMethods::setPresentation>(methods.setPresentation);
    bindCharacter<&ActorMethods::findGeometryNode>(methods.findGeometryNode);
    bindCharacter<&ActorMethods::geometryTree>(methods.geometryTree);
    bindCharacter<&ActorMethods::animationGraph>(methods.animationGraph);
    bindCharacter<&ActorMethods::animationState>(methods.animationState);
    bindCharacter<&ActorMethods::animationDirector>(methods.animationDirector);
    methods.advance = reinterpret_cast<decltype(methods.advance)>(&actorAdvanceSlot);
    bindCharacter<&ActorMethods::invalidate>(methods.invalidate);
    bindCharacter<&ActorMethods::synchronize>(methods.synchronize);
    bindCharacter<&ActorMethods::cull>(methods.cull);
    methods.prepare = reinterpret_cast<decltype(methods.prepare)>(&actorPrepareSlot);
    bindCharacter<&ActorMethods::render>(methods.render);
    bindCharacter<&ActorMethods::secondaryRender>(methods.secondaryRender);
    bindCharacter<&ActorMethods::buildCharacter>(methods.buildCharacter);
    bindCharacter<&ActorMethods::loadAnimations>(methods.loadAnimations);
    bindCharacter<&ActorMethods::addEventHandler>(methods.addEventHandler);
    bindCharacter<&ActorMethods::removeEventHandler>(methods.removeEventHandler);
    bindCharacter<&ActorMethods::setBeforeBlend>(methods.setBeforeBlend);
    bindCharacter<&ActorMethods::originTargets>(methods.originTargets);
    methods.clone = reinterpret_cast<decltype(methods.clone)>(&actorCloneSlot);
    methods.resetAnimation = reinterpret_cast<decltype(methods.resetAnimation)>(&actorResetAnimationSlot);
    bindCharacter<&ActorMethods::distances>(methods.distances);
    bindCharacter<&ActorMethods::sceneResource>(methods.sceneResource);
    bindCharacter<&ActorMethods::setSceneResource>(methods.setSceneResource);
    bindCharacter<&ActorMethods::geometryController>(methods.geometryController);
    bindCharacter<&ActorMethods::setGeometryController>(methods.setGeometryController);
    bindCharacter<&ActorMethods::observer>(methods.observer);
    bindCharacter<&ActorMethods::setObserver>(methods.setObserver);
    methods.setAnimation = reinterpret_cast<decltype(methods.setAnimation)>(&actorAnimationSlot);
    methods.load = reinterpret_cast<decltype(methods.load)>(&actorLoadSlot);
    methods.destroy = reinterpret_cast<decltype(methods.destroy)>(&actorDestroySlot);
}
void __fastcall DestroyGameActor(NativeGameActorStorage* value, std::uint32_t flags) {
    //00424acc, including actual registry release and member destruction. Tab
    //and String descriptors retain their words after free, just as the EXE.
    auto& services = GamePlayerActorServices::Required();
    value->actor.methods = &services.actorMethods;
    const auto registered = value->registration;
    if (registered >= 0 && registered < services.actors.count && services.actors.entries[registered] == &value->actor)
        services.actors.entries[registered] = nullptr;
    if (value->character) {
        auto* character = &value->character->actor;
        character->methods->release(character);
        value->character = nullptr;
    }
    value->registration = -1;
    for (std::int32_t at = 0; at < value->sets.count; ++at)
        destroyAnimationSet(value->sets.entries[at]);
    if (value->sets.entries) value->sets.allocator->methods->release(value->sets.allocator, value->sets.entries);
    if (value->groupName.characters)
        value->groupName.allocator->methods->release(value->groupName.allocator, value->groupName.characters);
    if (value->className.characters)
        value->className.allocator->methods->release(value->className.allocator, value->className.characters);
    value->actor.methods = &BaseGameActorMethods();
    if (flags & 1u) lrc_score_host::releaseAnyMemory(value);
}
std::uint32_t __fastcall SelectGameActorAnimation(NativeGameActorStorage* value, const char* name) {
    //004263c4 searches backward. SetAnimation selects a set, without enqueue
    //or replaying its first node immediately; the update owner handles that.
    if (!value->currentSet || !name) return 0;
    for (std::int32_t at = value->sets.count - 1; at >= 0; --at) {
        if (_stricmp(name, ActorStringText(value->sets.entries[at].name)) == 0) {
            value->currentSet = value->sets.entries + at;
            return 1;
        }
    }
    return 0;
}
void LoadGameActorAnimationSet(NativeActorAnimationSet& value, const char* resource,
    NativeActorAnimationGraph& graph, const foundation::DataBlock& block) {
    //00425ed4. The first stack argument is carried by the native caller but
    //not read by this body. In particular, reload APPENDS existing choices.
    (void)resource;
    AssignActorString(value.name, block.GetStr("name", "")); //009bd4a4
    value.sequence = graphAnimationNode(graph, block.GetStr("states", "fifo")); //009bfa84
    value.randomize = block.GetBool("random", 1);
    if (block.GetStr("transition", nullptr)) {
        auto* node = graphAnimationNode(graph, block.GetStr("transition", nullptr));
        auto& diagnostics = GameFoundationBridge::Required().Diagnostics();
        if (!node) {
            diagnostics.SetContext("../..\\LRC/prog\\AnimChar.cpp", 0x10b);
            diagnostics.FatalImmediate("cannot find transition anim <%s>", block.GetStr("transition", nullptr));
        }
        if (!node->methods->reference.isClass(reinterpret_cast<NativeActorReferenceObject*>(node),
                                             GamePlayerActorServices::Required().continuousLeafClassId)) {
            diagnostics.SetContext("../..\\LRC/prog\\AnimChar.cpp", 0x10d);
            diagnostics.FatalImmediate("transition anim is not ContinuousLeaf");
        }
        value.transition = node; // absent transition parameter retains old+28
    }
    const auto* weights = block.FindNextBlock(block.FindName("weight"), -1);
    if (weights) {
        for (std::int32_t at = 0; at < weights->ParamCount(); ++at) {
            if (weights->GetParamType(at) != foundation::ParamType::Real) continue;
            auto* node = graphAnimationNode(graph, weights->ParamName(at));
            if (!node) continue;
            if (value.choices.append({node, weights->GetReal(at), 1}) < 0) throw std::bad_alloc();
        }
        lrc::game::NormalizeAnimationChoices(value.choices);
        value.current = nullptr;
        value.selected = -1;
        value.repeats = 0;
    }
    const auto* maximum = block.FindNextBlock(block.FindName("maxrepeat"), -1);
    if (maximum) {
        for (std::int32_t at = 0; at < value.choices.count; ++at) {
            const auto* key = static_cast<const char*>(nullptr);
            auto* node = value.choices.entries[at].node;
            for (std::int32_t graphAt = graph.animationNodes.count - 1; graphAt >= 0; --graphAt) {
                if (node != graph.animationNodes.entries[graphAt]) continue;
                key = graphAnimationName(graph, graphAt); //00698ac8 on graph+d4
                break;
            }
            const auto limit = maximum->GetInt(key, value.choices.entries[at].maximumRepeats);
            value.choices.entries[at].maximumRepeats = limit;
        }
    }
}
std::uint32_t __fastcall LoadGameActor(NativeGameActorStorage* value, const char* resource,
    std::uint32_t extraPath, std::uint8_t createInstance) {
    auto* character = &value->character->actor;
    if (!(character->methods->load(character, resource, extraPath, createInstance) & 0xffu)) return 0;
    character = &value->character->actor;
    value->state = character->methods->animationState(character);
    foundation::DataBlock document;
    LoadActorDataBlock(document, resource); //00682000, return value ignored
    character = &value->character->actor;
    auto* graph = character->methods->animationGraph(character);
    std::int32_t needed = 0;
    for (std::int32_t at = 0; at < document.BlockCount(); ++at)
        if (showBlock(*document.GetBlock(at))) ++needed;
    if (needed <= 0) {
        value->currentSet = nullptr; // do not clear/free old sets on zero-show reload
    } else {
        if (!graph) return 0;
        value->currentSet = nullptr;
        resizeAnimationSets(*value, needed);
        std::int32_t showAt = 0;
        for (std::int32_t at = 0; at < document.BlockCount(); ++at) {
            const auto* block = document.GetBlock(at);
            if (!showBlock(*block)) continue;
            LoadGameActorAnimationSet(value->sets.entries[showAt++], resource, *graph, *document.GetBlock(at));
        }
        auto* set = value->sets.entries;
        auto* state = value->state;
        value->currentSet = set;
        if (state) enqueueChoice(*set, *state);
    }
    value->visible = 1;
    AssignActorString(value->className, document.GetStr("name", ""));
    AssignActorString(value->groupName, document.GetStr("groupName", ""));
    value->moving = 0;
    return 1;
}
}

void NativeScorePlayer::setActorsVisible(std::uint8_t visible) {
    auto& state = lrc::game::GamePlayerActorServices::Required().state;
    if (state.CurrentState() == 2) return;
    if (state.CurrentState() == 1) {
        auto* actor = actorC0;
        if (!actor && visible && liveCar && liveCar->vehicle) {
            createDriver();
            actor = actorC0;
        }
        if (actor) actor->methods->setVisible(actor, visible);
        return;
    }
    auto* actor = actorBC;
    if (!actor && visible) {
        NativeScoreVector position, angles;
        lrc::game::PlayerPlacement(&position, &angles);
        createShopActor(&position, &angles);
        actor = actorBC;
    }
    if (actor) actor->methods->setVisible(actor, visible);
}
void NativeScorePlayer::createDriver() {
    //004f57cc releases the actor before detaching the physical driver.
    if (actorC0) actorC0->methods->release(actorC0);
    actorC0 = nullptr;
    if (liveCar && liveCar->vehicle) lrc::car::SetVehicleDriver(liveCar->vehicle, nullptr);
    ActorResourceName resource(lrc::game::PilotResourceName(characterIndex, 0));
    if (resource.value.count <= 0 || resource.value.count == 1) return;
    actorC0 = lrc::game::GamePlayerActorServices::Required().Create(resource.text());
    if (!actorC0) return;
    if (liveCar && liveCar->vehicle) lrc::car::SetVehicleDriver(liveCar->vehicle, actorC0);
}
void NativeScorePlayer::createShopActor(const NativeScoreVector* position, const NativeScoreVector* angles) {
    //004f59f8 calls Rename even if Create returns null. Keep its real registry
    //semantics and the subsequent actor test in their native order.
    if (actorBC) actorBC->methods->release(actorBC);
    actorBC = nullptr;
    ActorResourceName resource(lrc::game::PilotResourceName(characterIndex, 1));
    if (resource.value.count <= 0 || resource.value.count == 1) return;
    auto& services = lrc::game::GamePlayerActorServices::Required();
    actorBC = services.Create(resource.text());
    services.Rename(actorBC, "cur_pilot"); //009d0998
    auto* actor = actorBC;
    if (!actor) return;
    actor->methods->setPosition(actor, position);
    actor = actorBC; //004f5b75: callback may change association
    actor->methods->setAngles(actor, angles->x, angles->y, angles->z);
}
std::uint32_t NativeScorePlayer::setActorAnimation(std::int32_t animation) {
    //004f6e64 queries state once. State2 can animate the shop actor; only1
    //bypasses it. Invalid IDs use the real Engine diagnostic owner.
    if (lrc::game::GamePlayerActorServices::Required().state.CurrentState() == 1) return 0;
    auto* actor = actorBC;
    if (!actor) return 0;
    if (animation == 0) return actor->methods->setAnimation(actor, "normal"); //009c3d80
    if (animation == 1) return actor->methods->setAnimation(actor, "posing"); //009d0abc
    auto& diagnostics = lrc::game::GameFoundationBridge::Required().Diagnostics();
    diagnostics.SetContext("../..\\LRC/prog/game\\GamePlayer.cpp", 0x198);
    diagnostics.FatalImmediate("incorrect setid=%d", animation);
    return 0;
}
void NativeScorePlayer::setShopActorPlacement(const NativeScoreVector* position, const NativeScoreVector* angles) {
    //004f6ed4 includes its own expanded lazy-create/visibility branch. Keep
    //all state queries, including possible state changes during callbacks.
    auto& state = lrc::game::GamePlayerActorServices::Required().state;
    if (state.CurrentState() == 2) return;
    if (state.CurrentState() == 1) return;
    auto* actor = actorBC;
    if (!actor) {
        if (state.CurrentState() != 2) {
            if (state.CurrentState() != 1) {
                actor = actorBC;
                if (!actor) {
                    NativeScoreVector defaultPosition, defaultAngles;
                    lrc::game::PlayerPlacement(&defaultPosition, &defaultAngles);
                    createShopActor(&defaultPosition, &defaultAngles);
                    actor = actorBC;
                }
                if (actor) actor->methods->setVisible(actor, 1);
            } else {
                auto* driver = actorC0;
                if (!driver && liveCar && liveCar->vehicle) {
                    createDriver();
                    driver = actorC0;
                }
                if (driver) driver->methods->setVisible(driver, 1);
            }
        }
        actor = actorBC;
    }
    if (!actor) return;
    actor->methods->setPosition(actor, position);
    actor = actorBC;
    actor->methods->setAngles(actor, angles->x, angles->y, angles->z);
}
