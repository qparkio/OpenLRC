#pragma once
#include "GameVehicleEffectServices.h"
#include "ScoreNativeString.h"
#include "NativeNameString.h"
#include "integration/GamePortalVisibility.h"
#include <cmath>
#include <algorithm>

namespace lrc::game::effect_world {
using Manager = NativeVehicleEffectManager;
using Entity = NativeVehicleEffectEntity;
using Prototype = NativeVehicleEffectPrototype;
using ClassId = NativeVehicleEffectClassId;
using Record = NativeVehicleEffectWorldRecord;
using Services = GameVehicleEffectServices;
using String = NativeScoreString;

inline const char* text(const String& name) {
    return name.characters && name.count > 0 ? name.characters : "";
}

// The Win32 callers pass three or five owning String headers on the stack.
// Release them in reverse order, even when a prototype or attachment is missing.
struct Arguments {
    String& type;
    String& path;
    String& texture;
    String* parent = nullptr;
    String* socket = nullptr;
    ~Arguments() {
        for (auto* s : {socket, parent, &texture, &path, &type})
            if (s && s->characters) s->allocator->methods->release(s->allocator, s->characters);
    }
};
struct Pending {
    Entity* object;
    ~Pending() { if (object) object->methods->release(object); }
    Entity* commit() {
        auto* entity = object;
        object = nullptr;
        return entity;
    }
};

inline void __fastcall add(Manager* manager, void*, Entity* entity) {
    Services::Required().AddToWorld(manager, entity);
}

inline void __fastcall remove(Manager*, void*, Entity* entity) {
    auto& world = Services::Required().state.world;
    for (int i = 0; i < world.count; ++i) {
        if (world.entries[i].entity != entity) continue;
        auto tagAt = [&]() { return reinterpret_cast<NativeGamePortalVisibilityTag*>(world.entries[i].field00); };
        if (auto* tag = tagAt()) {
            UnregisterGamePortalVisibilityTag(tag);
            if (i >= world.count || world.entries[i].entity != entity) return;
            if (auto* remaining = tagAt()) {
                remaining->methods->destroy(remaining, 1);
                world.entries[i].field00 = 0;
            }
        }
        world.erase(i);
        return;
    }
}
inline Entity* __fastcall byTexture(Manager*, void*, const String* texture) {
    auto& world = Services::Required().state.world;
    for (int i = 0; i < world.count; ++i) {
        auto* entity = world.entries[i].entity;
        if (!entity) continue;
        ScoreLocalString name;
        entity->methods->copyTexture(entity, &name.value);
        if (!std::strcmp(name.text(), text(*texture))) return entity;
    }
    return nullptr;
}
inline void __fastcall interfaceName(Manager*, void*, String* output) {
    AssignNativeName(*output, "SampleParticlesIface");
}

constexpr NativeScoreTransform identity{{1,0,0, 0,1,0, 0,0,1, 0,0,0}};
inline void place(Record& entry, const NativeScoreTransform& pose) {
    entry.transform = pose;
    auto* entity = entry.entity;
    const auto* p = pose.columns;
    auto length = [&](int start) {
        double squared = 0;
        for (int i = start; i < start + 3; ++i) {
            const double d = double(p[i]) - identity.columns[i];
            squared += d*d;
        }
        return std::sqrt(squared);
    };
    constexpr double tolerance = 0.0001;
    entry.field10a = 1;
    if (length(0) >= tolerance || length(3) >= tolerance || length(6) >= tolerance)
        entry.field109 = !entity->methods->applyTransform(entity, &pose);
    else if (length(9) > tolerance)
        entry.field109 = !entity->methods->applyTranslation(entity, p[9], p[10], p[11]);
    else
        entry.field10a = entry.field109 = 0;
}

inline Entity* spawn(Manager* manager, const Arguments& args, const NativeScoreTransform* transform) {
    auto& services = Services::Required();
    const auto* type = text(args.type);
    auto* prototype = services.FindPrototype(type);
    constexpr ClassId particles{0x16ff0b04u, 0x27d6696eu};
    if (!prototype || !prototype->methods->isClass(prototype, particles.first, particles.second))
        return nullptr;
    Pending pending{prototype->methods->create(prototype)};
    auto* entity = pending.object;
    if (!entity) return nullptr;

    ScoreLocalString actual;
    entity->methods->typeName(entity, &actual.value);
    ClassId expected{}, id{};
    entity->methods->classId(entity, &id);
    using ReadId = ClassId* (__thiscall*)(Prototype*, ClassId*);
    reinterpret_cast<ReadId>(prototype->methods->unknown08)(prototype, &expected);
    if (!entity->methods->isClass(entity, particles.first, particles.second) ||
        std::strcmp(actual.text(), type) || id.first != expected.first || id.second != expected.second)
        return nullptr;

    // Failure to open the optional preset still leaves a usable prototype.
    services.LoadEntityResource(entity, args.path);
    entity->methods->setTexture(entity, &args.texture);
    Record record{};
    record.entity = entity;
    record.enabled = record.field10b = 1;
    record.transform = identity;
    std::strncpy(record.name, text(args.path), sizeof(record.name) - 1);
    if (transform) place(record, *transform);
    if (services.state.world.append(record) < 0) return nullptr;
    manager->methods->add(manager, pending.commit());
    return entity;
}
inline Entity* __fastcall create(Manager* manager, void*, String type, String path, String texture) {
    const Arguments args{type, path, texture};
    return spawn(manager, args, nullptr);
}
inline Entity* __fastcall createPlaced(Manager* manager, void*, String type, String path, String texture,
                                      const NativeScoreTransform* transform) {
    const Arguments args{type, path, texture};
    return spawn(manager, args, transform);
}
inline Entity* __fastcall createAttached(Manager* manager, void*, String type, String path, String texture,
                                        String parent, String socket) {
    const Arguments args{type, path, texture, &parent, &socket};
    NativeScoreTransform pose = identity;
    {
        auto* prototype = Services::Required().FindPrototype(text(parent));
        if (!prototype || !prototype->methods->isClass(prototype, 0xb5721254u, 0x721ace99u))
            return nullptr;
        Pending source{prototype->methods->create(prototype)};
        if (!source.object) return nullptr;
        // The attachment provider has a different interface from the particle entity.
        using Location = std::uint8_t (__thiscall*)(Entity*, const char*, NativeScoreTransform*);
        const auto* methods = reinterpret_cast<const std::uintptr_t*>(source.object->methods);
        if (!reinterpret_cast<Location>(methods[11])(source.object, text(socket), &pose)) return nullptr;
    }
    std::copy_n(identity.columns, 9, pose.columns);
    return spawn(manager, args, &pose);
}
} // namespace lrc::game::effect_world
