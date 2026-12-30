#include "GameVehicleEffectServices.h"
#include "ScoreNativeString.h"
#include "recovery/foundation_file_streams.h"
#include <cstring>
#include <stdexcept>

namespace lrc::game {
namespace {

GameVehicleEffectServices* activeEffects = nullptr;
constexpr NativeVehicleEffectClassId vehicleEffectClass{0x16ff0b04u, 0x27d6696eu};

//006e5fe0 captures009b6a34 directly, including native realloc failure behavior.
// Unlike006d0c48 this local String does not invoke the lazy allocator getter.
struct CapturedEffectString {
    NativeScoreString value{0, 0, nullptr, lrc_score_host::stringAllocator};
    explicit CapturedEffectString(const char* source) {
        const auto count = static_cast<std::int32_t>(std::strlen(source)) + 1;
        auto* memory = value.allocator;
        auto* replacement = static_cast<char*>(memory->methods->reallocate(memory, nullptr, count));
        const auto bytes = memory->methods->blockSize(memory, replacement);
        if (replacement) {
            value.capacity = bytes;
            value.count = count;
            value.characters = replacement;
            std::memcpy(replacement, source, count);
        }
    }
    ~CapturedEffectString() {
        if (value.characters) value.allocator->methods->release(value.allocator, value.characters);
    }
};

}

GameVehicleEffectServices::GameVehicleEffectServices(NativeVehicleEffectState state,
    GameFoundationBridge& foundation) noexcept : state(state), foundation_(foundation) {}
GameVehicleEffectServices::~GameVehicleEffectServices() { Deactivate(); }
void GameVehicleEffectServices::Activate() {
    if (activeEffects && activeEffects != this)
        throw std::logic_error("Another native vehicle effect owner is active");
    activeEffects = this;
}
void GameVehicleEffectServices::Deactivate() noexcept {
    if (activeEffects == this) activeEffects = nullptr;
}
GameVehicleEffectServices& GameVehicleEffectServices::Required() {
    if (!activeEffects) throw std::logic_error("The native vehicle effect owner is not active");
    return *activeEffects;
}

NativeVehicleEffectPrototype* GameVehicleEffectServices::FindPrototype(const char* name) {
    ScoreLocalString actualName;
    auto count = state.prototypes.count;
    for (std::int32_t groupIndex = 0; groupIndex < count; ++groupIndex) {
        auto* group = state.prototypes.entries[groupIndex];
        if (group) {
            for (std::int32_t index = 0; index < group->entries.count; ++index) {
                auto* prototype = group->entries.entries[index];
                prototype->methods->name(prototype, &actualName.value);
                if (std::strcmp(name, actualName.text()) == 0)
                    return group->entries.entries[index];
                count = state.prototypes.count;
            }
        }
    }
    return nullptr;
}

bool GameVehicleEffectServices::LoadEntityResource(NativeVehicleEffectEntity* entity,
    const NativeScoreString& path) {
    if (!entity) return false;
    const char* filename = path.characters && path.count > 0 ? path.characters : "";
    auto* file = foundation_.Files().Open(filename, 1);
    if (!file) return false;
    std::uint32_t header;
    NativeVehicleEffectClassId resourceId{0, 0};
    NativeVehicleEffectClassId actualId;
    // FileHandle is an opaque bridge handle. Its filesystem ABI is interpreted
    // only by the existing Engine file owner, never as an entity/resource view.
    if (foundation::ReadFile(*file, &header, 4) != 4 || header != 0x49544e45u
        || foundation::ReadFile(*file, &header, 4) != 4 || header != 0xcf07af28u
        || foundation::ReadFile(*file, &resourceId, 8) != 8) {
        foundation_.Files().Close(file);
        return false;
    }
    entity->methods->classId(entity, &actualId);
    if (actualId.first != resourceId.first || actualId.second != resourceId.second) {
        foundation_.Files().Close(file);
        return false;
    }
    const auto loaded = entity->methods->load(entity, reinterpret_cast<NativeScoreFile*>(file));
    foundation_.Files().Close(file);
    return loaded != 0;
}

NativeVehicleEffectManager* GameVehicleEffectServices::Manager() {
    if (state.manager) return state.manager;
    auto* allocator = lrc_score_host::manager2Allocator;
    auto* owner = static_cast<NativeVehicleEffectManager*>(allocator->methods->allocate(allocator, 8));
    if (owner) {
        owner->methods = &state.managerMethods;
        owner->timeScale = 1.0f;
    }
    state.manager = owner;
    return owner;
}

void GameVehicleEffectServices::AddToWorld(NativeVehicleEffectManager* manager,
    NativeVehicleEffectEntity* entity) {
    if (entity->methods->manager(entity) == manager) return;
    for (std::int32_t index = 0; index < state.world.count; ++index) {
        if (state.world.entries[index].entity && state.world.entries[index].entity == entity) {
            entity->methods->setManager(entity, manager);
            return;
        }
    }
    NativeVehicleEffectWorldRecord entry; //native leaves name[8..ff] unwritten
    entry.tag = nullptr;
    entry.entity = entity;
    entry.enabled = 1;
    entry.applyWorldTransform = entry.placed = entry.ownsEntity = 0;
    entry.transform = {{1, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0}};
    std::memcpy(entry.name, "Unknown", 8);
    state.world.append(entry);
    //006c4fe4 forwards even when Tab insertion failed; no manufactured entry.
    entity->methods->setManager(entity, manager);
}

NativeVehicleEffectEntity* GameVehicleEffectServices::Create(const char* prototypeName,
    const char* resourcePath, const char* texture, std::uint8_t addToWorld) {
    auto* prototype = FindPrototype(prototypeName);
    if (!prototype) return nullptr;
    if (!prototype->methods->isClass(prototype, vehicleEffectClass.first, vehicleEffectClass.second))
        return nullptr;
    auto* entity = prototype->methods->create(prototype);
    if (!entity) return nullptr;
    if (!entity->methods->isClass(entity, vehicleEffectClass.first, vehicleEffectClass.second)) {
        entity->methods->release(entity);
        return nullptr;
    }
    if (resourcePath) {
        CapturedEffectString path(resourcePath);
        LoadEntityResource(entity, path.value); //native ignores this result
    }
    if (!entity->methods->initialize(entity)) {
        entity->methods->release(entity);
        return nullptr;
    }
    if (texture) {
        CapturedEffectString name(texture);
        entity->methods->setTexture(entity, &name.value);
    }
    if (addToWorld) {
        auto* manager = Manager();
        manager->methods->add(manager, entity);
    }
    return entity;
}

}
