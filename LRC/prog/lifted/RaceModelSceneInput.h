#pragma once
#include "RaceModelReader.h"

namespace {
namespace race_models {
template<class T, class Release, class Init>
void resizeSceneTable(ScoreNativeTable<T>& table, int count, Release release, Init init) {
    const int old = table.count;
    for (int i = count; i < old; ++i) release(table.entries[i]);
    mesh::resizeRows(table, count);
    for (int i = old; i < count; ++i) init(table.entries[i]);
}

void dropSceneGroup(NativeGarageSceneLod& group) {
    for (auto* nodes : {&group.secondaryNodes, &group.nodes}) {
        for (int i = 0; i < nodes->count; ++i) drop(nodes->entries[i].node);
        nodes->release();
    }
}

void __fastcall readScene(Scene* scene, void*, RaceInput* stream, void* materials,
        lrc::foundation::NameMap32* nodeNames, lrc::foundation::NameMap32* boneNames,
        lrc::foundation::NameMap32* names, Word flags, Word resolver, const ScoreNativeTable<int>* excluded) {
    replace(scene->names[0], nodeNames);
    replace(scene->names[1], boneNames);
    replace(scene->names[2], names);
    ModelInput input(stream);
    constexpr Word drs0 = 0x30737264, drs1 = 0x31737264, drs2 = 0x32737264;
    const auto tag = input.read<Word>();
    if (tag != drs0 && tag != drs1 && tag != drs2) failRaceRead();
    resizeSceneTable(scene->groups, input.count(), dropSceneGroup, [](NativeGarageSceneLod& group) {
        group = {};
        group.nodes.initialize(mesh::storage());
        group.secondaryNodes.initialize(mesh::storage());
    });
    auto load = [&](int slot) {
        using Load = void* (__thiscall*)(Scene*, RaceInput*, void*, Word, Word);
        return guiMethod<Load>(scene, slot)(scene, stream, materials, flags, resolver);
    };
    auto readNodes = [&](ScoreNativeTable<NativeGarageSceneEntry>& nodes, bool secondary) {
        resizeSceneTable(nodes, input.read<std::uint16_t>(),
            [](NativeGarageSceneEntry& entry) { drop(entry.node); },
            [](NativeGarageSceneEntry& entry) { entry = {nullptr, -1, 0}; });
        for (int i = 0; i < nodes.count; ++i) {
            auto& entry = nodes.entries[i];
            const auto id = input.read<std::uint16_t>();
            entry.nameId = id == 0xffff ? -1 : int(id);
            const bool block = !secondary && tag == drs2;
            if (block) guiMethod<void (__thiscall*)(RaceInput*)>(stream, 0x1c)(stream);
            bool skip = false;
            if (block && excluded) {
                for (int j = 0; j < excluded->count; ++j)
                    if (excluded->entries[j] == entry.nameId) { skip = true; break; }
            }
            if (skip) drop(entry.node);
            else replace(entry.node, static_cast<NativeGarageSceneNode*>(load(secondary ? 0x44 : 0x3c)));
            if (block) guiMethod<void (__thiscall*)(RaceInput*)>(stream, 0x20)(stream);
        }
    };
    for (int i = 0; i < scene->groups.count; ++i) {
        auto& group = scene->groups.entries[i];
        group.transformIndex = input.read<std::uint16_t>();
        readNodes(group.nodes, false);
        if (tag != drs0) readNodes(group.secondaryNodes, true);
        const float bounds[] = {0, 0, 0, 1000};
        std::memcpy(group.unknown24, bounds, sizeof bounds);
    }
    resizeSceneTable(scene->auxiliary, input.count(),
        [](auto*& item) { drop(item); }, [](auto*& item) { item = nullptr; });
    for (int i = 0; i < scene->auxiliary.count; ++i)
        replace(scene->auxiliary.entries[i], static_cast<NativeActorReferenceObject*>(load(0x40)));
}
} // namespace race_models
}
