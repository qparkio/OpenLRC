#include "GameProcessPhysicalObjects.h"
#include "GameActorEngine.h"
#include "GameFoundationBridge.h"
#include "GameTrackCamera.h"
#include "game/GamePhysicalIniBindings.h"
#include "game/GameVehicleSceneServices.h"
#include <algorithm>
#include <cstring>
#include <new>

namespace lrc::game {
namespace {
struct SpectatorClass : NativePlacementObjectClass {
    NativeScoreString className;
    NativeScoreString resource;
    std::int32_t index;
};
static_assert(sizeof(SpectatorClass) == 0x28);

void __fastcall releaseClass(NativePlacementObjectClass* base, void*) {
    auto* spec = static_cast<SpectatorClass*>(base);
    if (!spec) return;
    for (auto* text : {&spec->resource, &spec->className}) {
        if (text->characters) text->allocator->methods->release(text->allocator, text->characters);
    }
    GameFoundationBridge::Required().ReleaseAnyMemory(spec);
}

const char* __fastcall className(NativePlacementObjectClass* base, void*) {
    return static_cast<SpectatorClass*>(base)->className.characters;
}

NativeGamePlayerActor* placeSpectator(SpectatorClass& spec, NativeScoreTransform transform, bool highlight) {
    auto* actor = GamePlayerActorServices::Required().Create(spec.resource.characters);
    if (!actor) return nullptr;
    // Placement files store forward and up in the opposite order from AnimChar.
    auto& columns = transform.columns;
    std::swap_ranges(columns + 3, columns + 6, columns + 6);
    actor->methods->setTransform(actor, &transform);
    NativeScoreVector position;
    actor->methods->getPosition(actor, &position);
    NativeVehicleSceneLightOutput light{};
    QueryVehicleSceneLighting(&position, &light);
    NativeActorPresentationData presentation;
    static_assert(sizeof(light) == sizeof(presentation));
    std::memcpy(&presentation, &light, sizeof(light));
    actor->methods->setPresentation(actor, &presentation);
    reinterpret_cast<NativeGameActorStorage*>(actor)->dynamic = highlight;
    return actor;
}

void* __fastcall fromConfig(NativePlacementObjectClass* base, void*, const NativeScoreTransform* tm,
    const foundation::IniSection* properties, const char*, std::uint32_t) { // 00426484
    if (!tm) return nullptr;
    const bool highlight = properties && PhysicalIniSectionBool(properties, nullptr, "canHilite", 0);
    return placeSpectator(*static_cast<SpectatorClass*>(base), *tm, highlight);
}

std::uint32_t __fastcall fromStream(NativePlacementObjectClass* base, void*, void*, void* input, void*) {
    auto* stream = static_cast<NativeCameraInput*>(input);
    NativeScoreTransform transform;
    std::uint32_t highlight;
    stream->methods->read(stream, &transform, sizeof(transform));
    stream->methods->read(stream, &highlight, sizeof(highlight));
    auto& spec = *static_cast<SpectatorClass*>(base);
    return reinterpret_cast<std::uint32_t>(placeSpectator(spec, transform, highlight != 0));
}

std::uint32_t __fastcall unsupportedRemoval(NativePlacementObjectClass*, void*, void*, void*, void*) {
    throw std::logic_error("animChar does not accept remove_pid");
}
using ClassMethods = NativePlacementObjectClassMethods;
const ClassMethods spectatorMethods{
    reinterpret_cast<decltype(ClassMethods::destroy)>(&releaseClass),
    reinterpret_cast<decltype(ClassMethods::query04)>(&fromStream),
    reinterpret_cast<decltype(ClassMethods::instantiate)>(&fromConfig),
    reinterpret_cast<decltype(ClassMethods::query0c)>(&unsupportedRemoval),
    reinterpret_cast<decltype(ClassMethods::name)>(&className)
};

NativePlacementObjectClass* __fastcall query(NativePlacementObjectFactory*, void*,
    const char* type, const char* name, const foundation::IniSection* section) { // 004267dc
    if (!type || std::strcmp(type, "animChar") || !section || !name) return nullptr;
    const auto* file = PhysicalIniSectionString(section, nullptr, "blk", nullptr);
    if (!file || !file[0]) return nullptr;
    auto& memory = GameFoundationBridge::Required();
    auto* allocator = memory.ScoreAllocator();
    auto* strings = memory.RequiredStringAllocator();
    void* bytes = allocator->methods->allocate(allocator, sizeof(SpectatorClass));
    if (!bytes) throw std::bad_alloc();
    auto* spec = new (bytes) SpectatorClass{{&spectatorMethods}, {0,0,nullptr,strings},
                                          {0,0,nullptr,strings}, -1};
    try {
        lrc_score_host::assignString(&spec->className, name);
        lrc_score_host::assignString(&spec->resource, file);
        if (!spec->className.characters || !spec->resource.characters) throw std::bad_alloc();
    } catch (...) {
        releaseClass(spec, nullptr);
        throw;
    }
    return spec;
}

// The registry borrows a static factory. Its release and queue notification
// slots are intentionally inert. Only the query slot creates definitions.
void __fastcall releaseFactory(NativePlacementObjectFactory*, void*) {}
void __fastcall queued(NativePlacementObjectFactory*, void*, std::uint32_t) {}
std::uint32_t __fastcall applyNamed(NativePlacementObjectFactory*, void*, const char*, std::uintptr_t) {
    return 0; // 0049627c returns false for every name
}

using Factory = NativePlacementObjectFactoryMethods;
const Factory factoryMethods{
    reinterpret_cast<decltype(Factory::release)>(&releaseFactory),
    reinterpret_cast<decltype(Factory::query)>(&query),
    reinterpret_cast<decltype(Factory::applyNamed)>(&applyNamed),
    reinterpret_cast<decltype(Factory::queueRegistered)>(&queued)
};
NativePlacementObjectFactory factory{&factoryMethods};

struct PlacementStream : NativeCameraInput {
    foundation::ByteInput* source;
};
void __fastcall readPlacement(NativeCameraInput* stream, void*, void* dst, int size) {
    static_cast<PlacementStream*>(stream)->source->Read(dst, size);
}
const NativeCameraInputMethods streamMethods{0,
    reinterpret_cast<decltype(NativeCameraInputMethods::read)>(&readPlacement), {}, nullptr};
}

void GameProcessPhysicalObjects::RegisterSpectatorFactory() {
    RegisterFactory(&factory);
}

bool GameProcessPhysicalObjects::LoadObjectPlacements(foundation::ByteInput& input) { // 0069a360
    PlacementStream stream{{&streamMethods}, &input};
    std::int32_t count;
    input.Read(&count, sizeof(count));
    if (count < 0) return false;
    for (int n = 0; n < count; ++n) {
        std::int32_t length;
        input.Read(&length, sizeof(length));
        if (length <= 0 || length > 65535) return false;
        std::string name(length, '\0');
        input.Read(name.data(), length);
        unsigned char padding[3];
        if (length % 4) input.Read(padding, 4 - length % 4);
        auto* definition = FindClass(name.c_str());
        if (!definition) return false;
        definition->methods->query04(definition, name.data(), &stream,
            reinterpret_cast<void*>(static_cast<std::uintptr_t>(-1)));
    }
    return true;
}

void GameProcessPhysicalObjects::PlaceObject(const foundation::IniSection& section,
    const NativeScoreTransform& transform, const char* name, std::int32_t defaultId) {
    const auto* type = PhysicalIniSectionString(&section, nullptr, "obj", nullptr);
    auto* definition = FindClass(type);
    if (!definition) return;
    if (PhysicalIniSectionString(&section, nullptr, "remove_pid", nullptr)) {
        auto id = static_cast<std::int32_t>(PhysicalIniSectionReal(&section, nullptr, "remove_pid", 0));
        definition->methods->query0c(definition, const_cast<foundation::IniSection*>(&section),
            const_cast<char*>(name), reinterpret_cast<void*>(id));
        return;
    }
    auto id = static_cast<std::int32_t>(PhysicalIniSectionReal(&section, nullptr, "place_pid",
        static_cast<float>(defaultId)));
    definition->methods->instantiate(definition, &transform, &section, name, id);
}
}
