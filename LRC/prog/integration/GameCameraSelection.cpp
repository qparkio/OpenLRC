#include "GameCameraSelection.h"
#include "GameMultiplayerLua.h"
#include <stdexcept>
#include <cstring>

namespace lrc::game {
namespace {
GameCameraSelectionServices* cameraSelection;
using Group = NativeReplaySceneGroup;
using Stage = NativeReplaySceneStage;
using Gate = NativeReplaySceneGate;

Stage* stageAt(Group* group, int index) {
    return group && index >= 0 && index < group->count ? group->entries[index] : nullptr;
}
Group* groupAt(Gate* gate, int index) {
    return index >= 0 && index < gate->groupCount ? gate->groups[index] : nullptr;
}
int matchingStage(Group* group, int index, int step, std::uint32_t mask) {
    for (; index >= 0 && index < group->count; index += step) {
        auto* stage = group->entries[index];
        if (stage && (stage->flags & mask)) return index;
    }
    return -1;
}

Stage* activateStage(Group* group, int index) {
    if (auto* old = stageAt(group, group->selected)) old->methods->stop(old);
    group->selected = index;
    if (auto* next = stageAt(group, index)) next->methods->start(next);
    // Start and stop callbacks can replace entries in the group.
    return stageAt(group, index);
}
Stage* cycleStage(Group* group, int step, std::uint32_t mask) {
    if (!group || group->count <= 0) return nullptr;
    const int first = step > 0 ? 0 : group->count - 1;
    const int current = group->selected;
    int index = current >= 0 && current < group->count
        ? matchingStage(group, current + step, step, mask) : -1;
    if (index < 0) index = matchingStage(group, first, step, mask);
    return index < 0 ? nullptr : activateStage(group, index);
}
} // namespace

GameCameraSelectionServices::GameCameraSelectionServices(NativeReplaySceneGate& owner) noexcept : gate(owner) {}
GameCameraSelectionServices::~GameCameraSelectionServices() { Deactivate(); }
void GameCameraSelectionServices::Activate() {
    if (cameraSelection && cameraSelection != this)
        throw std::logic_error("Game camera selection owner is already active");
    cameraSelection = this;
}
void GameCameraSelectionServices::Deactivate() noexcept {
    if (cameraSelection == this) cameraSelection = nullptr;
}
GameCameraSelectionServices& GameCameraSelectionServices::Required() {
    if (!cameraSelection) throw std::logic_error("Game camera selection owner is not active");
    return *cameraSelection;
}
NativeReplaySceneGate* NativeGameCameraGate() { return &GameCameraSelectionServices::Required().gate; }
NativeReplayCameraController* __fastcall QueryGameCameraController(Group* group) {
    auto* stage = stageAt(group, 0);
    return stage ? stage->methods->queryController(stage) : nullptr;
}
Stage* __fastcall GameCameraStageAt(Group* group, void*, int index) {
    return stageAt(group, index);
}
Group* __fastcall SelectedCameraGroup(Gate* gate) {
    return groupAt(gate, gate->selected);
}
Stage* __fastcall CurrentGameCameraStage(Gate* gate) {
    auto* group = SelectedCameraGroup(gate);
    return gate->current = group ? stageAt(group, group->selected) : nullptr;
}
NativeReplayCameraController* __fastcall CurrentCameraController(Gate* gate) {
    auto* stage = gate->current;
    return stage ? stage->methods->queryController(stage) : nullptr;
}
// Selecting by identity restarts even the currently active stage. The
// active group owns the index, while the gate refreshes its cache on query.
std::uint32_t __fastcall ActivateCameraStage(Group* group, void*, Stage* target) {
    if (!group) return 0;
    for (int i = 0; i < group->count; ++i) {
        if (group->entries[i] == target) {
            activateStage(group, i);
            return 1;
        }
    }
    return 0;
}

void EnsureCameraStageMask(Gate* gate, unsigned mask) {
    if (!gate->current || !(gate->current->flags & mask))
        SelectFirstCameraStage(SelectedCameraGroup(gate), nullptr, mask);
}

void __fastcall SelectFirstCameraStage(Group* group, void*, unsigned mask) {
    if (!group) return;
    const int index = matchingStage(group, 0, 1, mask);
    if (index != -1 && index != group->selected) activateStage(group, index);
}
Stage* __fastcall NextCameraStage(Gate* gate, void*, unsigned mask) {
    return gate->current = cycleStage(SelectedCameraGroup(gate), 1, mask);
}
Stage* __fastcall PreviousCameraStage(Gate* gate, void*, unsigned mask) {
    return gate->current = cycleStage(SelectedCameraGroup(gate), -1, mask);
}
Stage* __fastcall SelectCameraStage(Gate* gate, void*, int index) {
    auto* group = SelectedCameraGroup(gate);
    auto* next = stageAt(group, index);
    if (!next) return gate->current = nullptr;
    next->unknown08[5] = 0; // explicit selection clears the byte at +0x0d
    return gate->current = activateStage(group, index);
}
Stage* __fastcall LookupCameraStage(Gate* gate, void*, int index) {
    return gate->current = stageAt(SelectedCameraGroup(gate), index);
}
void __fastcall SelectGameCamera(Gate* gate, void*, int index, unsigned mask) {
    auto* group = groupAt(gate, index);
    if (!group) return;
    if (gate->selected != index) {
        gate->selected = index;
        activateStage(group, group->selected);
        CurrentGameCameraStage(gate);
    }
    if (!gate->current) {
        NextCameraStage(gate, nullptr, mask);
    } else if (!(gate->current->flags & mask)) {
        // This branch only changes the group's selection. The native gate
        // refreshes its cached pointer on the next current-stage query.
        SelectFirstCameraStage(group, nullptr, mask);
    }
}

namespace GameMultiplayerLua {
int multi_switchCam(lua_State*) {
    auto* gate = NativeGameCameraGate();
    const int start = gate->selected;
    int index = start;
    for (int visited = 0; visited < gate->groupCount; ++visited) {
        index = (index >= 0 && index < gate->groupCount - 1) ? index + 1 : 0;
        if (index == start) break;
        auto* controller = QueryGameCameraController(groupAt(gate, index));
        if (!controller) continue;
        const auto* prefix = reinterpret_cast<const NativeCameraControllerProbePrefix*>(
            reinterpret_cast<const unsigned char*>(controller) - sizeof(NativeCameraControllerProbePrefix));
        if (prefix->flags & 0x10000u) continue;
        SelectGameCamera(gate, nullptr, index, 1);
        break;
    }
    return 0;
}
} // namespace GameMultiplayerLua
} // namespace lrc::game

namespace lrc::game {
NativeReplaySceneGroup* __fastcall FindCameraGroup(NativeReplaySceneGate* gate, void*,
    NativeReplayCameraController* controller) {
    if (!controller) return nullptr;
    for (int i = 0; i < gate->groupCount; ++i) {
        auto* group = gate->groups[i];
        if (group && QueryGameCameraController(group) == controller) return gate->groups[i];
    }
    return nullptr;
}
NativeReplaySceneStage* __fastcall FindNamedCameraStage(NativeReplaySceneGroup* group, void*,
    const char* name) {
    for (int i = 0; i < group->count; ++i) {
        auto* stage = group->entries[i];
        if (!stage) continue;
        const auto& text = stage->name;
        const char* stored = text.count > 0 && text.characters ? text.characters : "";
        if (!_stricmp(name, stored)) return stage;
    }
    return nullptr;
}

void __fastcall ClearCameraGroup(NativeReplaySceneGroup* group) {
    try {
        for (int i = 0; i < group->count; ++i)
            if (auto* stage = group->entries[i]) stage->methods->release(stage);
    } catch (...) {
        group->release();
        throw;
    }
    group->release();
    group->selected = -1;
}

NativeReplaySceneGroup* __fastcall NextCameraGroup(NativeReplaySceneGate* gate, void*,
    std::uint32_t mask) {
    if (gate->groupCount <= 0) {
        gate->current = nullptr;
        return nullptr;
    }
    const int next = gate->selected + 1;
    const int index = next >= gate->groupCount ? 0 : next;
    SelectGameCamera(gate, nullptr, index, mask);
    return gate->groups[index];
}

void __fastcall RemoveEmptyCameraGroups(NativeReplaySceneGate* gate, void*, std::uint32_t mask) {
    for (int i = 0; i < gate->groupCount;) {
        auto* group = gate->groups[i];
        if (group && group->count) {
            ++i;
            continue;
        }
        if (group) {
            try {
                ClearCameraGroup(group);
            } catch (...) {
                if (group->entries) group->allocator->methods->release(group->allocator, group->entries);
                throw;
            }
            lrc_score_host::releaseAnyMemory(group);
        }
        const int tail = gate->groupCount - i - 1;
        if (tail > 0)
            std::memmove(gate->groups + i, gate->groups + i + 1, tail * sizeof(*gate->groups));
        --gate->groupCount;
        if (gate->selected == i) gate->selected = -1;
        else if (gate->selected > i) --gate->selected;
    }
    if (gate->selected == -1) NextCameraGroup(gate, nullptr, mask);
}
}
