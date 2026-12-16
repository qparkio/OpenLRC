#include "GameInputShortcuts.h"
#include "core/GuiShortcutCreation.h"
#include "recovery/foundation_sort.h"
#include "integration/LrcLog.h"
#include <cstring>
#include <stdexcept>

namespace {
using lrc::input::GuiShortcutDefinition;
using lrc::input::GuiShortcutChord;
using lrc::input::GuiShortcutButton;
using lrc::input::GuiShortcutRuntime;
using lrc::input::GuiShortcutRegistry;
lrc::game::GameInputShortcutServices* activeInputShortcuts;

GuiShortcutDefinition* definitions(GuiShortcutRegistry& registry) noexcept {
    return reinterpret_cast<GuiShortcutDefinition*>(registry.definitions.data);
}
GuiShortcutChord* chords(GuiShortcutDefinition& definition) noexcept {
    return reinterpret_cast<GuiShortcutChord*>(definition.chords.data);
}
std::int32_t definitionClass(const GuiShortcutDefinition& definition) noexcept {
    return static_cast<std::int32_t>(definition.untouched14); //owned ClassId at native+14
}
void assignDefinitionClass(GuiShortcutDefinition& definition, std::int32_t id,
                           GuiShortcutRuntime& runtime) {
    const auto old = definitionClass(definition);
    definition.untouched14 = static_cast<std::uint32_t>(id);
    runtime.names->AddRef(id); //reload canonical009a1e24 before both calls
    if (old != -1) runtime.names->Release(old);
}
void initializeDefinition(GuiShortcutDefinition& definition, GuiShortcutRuntime& runtime) {
    definition.references = 0;
    definition.chords.data = nullptr;
    definition.chords.count = definition.chords.capacity = 0;
    definition.allocator = runtime.nameAllocator; //current009b6a30, no getter in native ctor
    definition.untouched14 = 0xffffffffu;
}
void destroyDefinitionMembers(GuiShortcutDefinition& definition, GuiShortcutRuntime& runtime) {
    const auto id = definitionClass(definition);
    if (id != -1) runtime.names->Release(id);
    if (definition.chords.data) {
        auto* allocator = definition.allocator;
        allocator->release(allocator->context, definition.chords.data);
    }
}
GuiShortcutDefinition* ensureDefinition(const std::int32_t& id, GuiShortcutRuntime& runtime) {
    auto& registry = runtime.registry;
    const auto at = id; //006da97e captures the index before allocator callbacks
    if (at < 0) return nullptr;
    if (at < registry.definitions.count) return definitions(registry) + at;
    const auto wanted = static_cast<std::int32_t>(static_cast<std::uint32_t>(at) + 1u);
    auto* records = definitions(registry);
    if (wanted > registry.definitions.capacity) {
        auto* allocator = registry.definitionAllocator;
        auto* replacement = static_cast<unsigned char*>(allocator->reallocate(
            allocator->context, registry.definitions.data,
            static_cast<std::uint32_t>(wanted) * 24u));
        const auto bytes = allocator->getSize(allocator->context, replacement);
        if (!replacement) {
            //006dafdf still computes the requested record on the old storage.
            //The existing Engine owner also makes this invalid access domain
            //explicit rather than returning invented successful load behavior.
            throw lrc::input::UnsafeGuiShortcutStorage(
                "native shortcut load growth retains an out-of-bounds definition destination");
        }
        registry.definitions.capacity = static_cast<std::int32_t>(bytes / 24u);
        registry.definitions.data = replacement;
        records = definitions(registry);
    }
    //Both native reserve branches include full construct/shrink member loops.
    //Callbacks may change count/pointer; the live globals are reloaded exactly
    //where the original loops reload them, not through an owning array copy.
    const auto oldCount = registry.definitions.count;
    if (oldCount < wanted) {
        for (auto next = oldCount; next < wanted; ++next) {
            initializeDefinition(records[next], runtime);
            records = definitions(registry);
        }
    } else {
        for (auto next = wanted; next < registry.definitions.count; ++next) {
            destroyDefinitionMembers(records[next], runtime);
            records = definitions(registry);
        }
    }
    registry.definitions.count = wanted;
    return records + at;
}
int compareButtons(void*, const void* left, const void* right) noexcept {
    //006d9a60: device descending, then button ascending. Preserve SUB's
    //32-bit result rather than normalizing it to -1/0/1.
    const auto& a = *static_cast<const GuiShortcutButton*>(left);
    const auto& b = *static_cast<const GuiShortcutButton*>(right);
    const auto device = static_cast<std::int32_t>(static_cast<std::uint32_t>(b.device)
                                               - static_cast<std::uint32_t>(a.device));
    if (device) return device;
    return static_cast<std::int32_t>(static_cast<std::uint32_t>(a.code)
                                   - static_cast<std::uint32_t>(b.code));
}
bool makeChord(const lrc::foundation::DataBlock& block, std::int32_t buttonNameId,
               GuiShortcutChord& output) {
    GuiShortcutChord captured; //native scratch slots are written only for accepted buttons
    auto used = 0;
    const auto count = block.BlockCount();
    for (std::int32_t at = 0; at < count && used < 3; ++at) {
        const auto* button = block.GetBlock(at);
        if (!button || block.FindName(button->BlockName()) != buttonNameId) continue;
        const auto device = button->GetInt("deviceId", 0); //00a0007c
        const auto code = button->GetInt("buttonId", -1); //009fe1ec
        captured.buttons[used] = {device, code};
        if (device) ++used;
    }
    if (used < 1) return false;
    if (used > 3) used = 3;
    auto compacted = 0;
    for (auto at = 0; at < used; ++at) {
        if (!captured.buttons[at].device) continue;
        output.buttons[compacted++] = captured.buttons[at];
    }
    if (!compacted) return false;
    for (auto at = compacted; at < 3; ++at) output.buttons[at] = {0, 0};
    lrc::foundation::SortRecords(output.buttons.data(), compacted, 8, compareButtons);
    return true;
}
void appendChord(GuiShortcutDefinition& definition, const GuiShortcutChord& value) {
    auto& table = definition.chords;
    if (table.count + 1 > table.capacity) {
        const auto wanted = ((table.count + 8) / 8) * 8;
        auto* allocator = definition.allocator;
        auto* replacement = static_cast<unsigned char*>(allocator->reallocate(
            allocator->context, table.data, static_cast<std::uint32_t>(wanted) * 24u));
        const auto bytes = allocator->getSize(allocator->context, replacement);
        if (!replacement) {
            lrc::foundation::InsertRecords(table, *definition.allocator,
                table.count, 1, 24, &value, 8);
            return; //fallback result ignored before the owner ClassId assignment
        }
        table.capacity = static_cast<std::int32_t>(bytes / 24u);
        table.data = replacement;
    }
    chords(definition)[table.count] = value;
    ++table.count;
}
}

namespace lrc::game {
GameInputShortcutServices::GameInputShortcutServices(input::GuiShortcutRuntime& runtime)
    : runtime(runtime) {}
GameInputShortcutServices::~GameInputShortcutServices() { Deactivate(); }
void GameInputShortcutServices::Activate() {
    if (activeInputShortcuts && activeInputShortcuts != this)
        throw std::logic_error("game input shortcuts already active");
    activeInputShortcuts = this;
}
void GameInputShortcutServices::Deactivate() noexcept {
    if (activeInputShortcuts == this) activeInputShortcuts = nullptr;
}
GameInputShortcutServices& GameInputShortcutServices::Required() {
    if (!activeInputShortcuts) {
        LrcLog("[WARN] GameInputShortcutServices::Required() activeInputShortcuts is null - initializing default!\n");
        static input::GuiShortcutRegistry s_defaultRegistry{};
        static input::InputEventTypes s_defaultTypes{};
        static input::InputDeviceProviders s_defaultDevices{};
        static foundation::GlobalNameMap* s_defaultNames = nullptr;
        static foundation::ContainerAllocator* s_defaultAlloc = nullptr;
        static input::GuiShortcutRuntime s_defaultRuntime{
            s_defaultRegistry,
            s_defaultNames,
            s_defaultAlloc,
            s_defaultTypes,
            s_defaultDevices,
            nullptr,
            nullptr
        };
        static GameInputShortcutServices s_defaultShortcuts(s_defaultRuntime);
        s_defaultShortcuts.Activate();
    }
    return *activeInputShortcuts;
}
std::uint32_t SaveGameInputShortcuts(foundation::DataBlock& destination) {
    auto& runtime = GameInputShortcutServices::Required().runtime;
    auto& registry = runtime.registry;
    std::uint32_t saved = 0;
    for (std::int32_t at = 0; at < registry.definitions.count; ++at) {
        auto* captured = definitions(registry) + at; //006da611 captures009a1b30
        if (!captured->references && definitionClass(*captured) == -1) continue;
        auto& event = destination.AddBlock("event");
        auto id = -1;
        if (runtime.names->ReferenceCount(at) > 0) {
            id = at;
            runtime.names->AddRef(at);
        }
        event.SetStr("name", runtime.names->Name(id));
        if (id != -1) runtime.names->Release(id);
        for (std::int32_t chord = 0; chord < captured->chords.count; ++chord) {
            auto& shortcut = event.AddBlock("shortcut");
            auto* buttons = chords(*captured)[chord].buttons.data();
            for (std::int32_t button = 0; button < 3 && buttons[button].device; ++button) {
                auto& output = shortcut.AddBlock("button");
                output.SetInt("deviceId", buttons[button].device);
                output.SetInt("buttonId", buttons[button].code);
            }
        }
        if (captured->chords.count != 0) saved = 1;
    }
    return saved; //emitting an event with no chords alone leaves return0
}
void LoadGameInputShortcuts(const foundation::DataBlock& source) {
    auto& runtime = GameInputShortcutServices::Required().runtime;
    auto& registry = runtime.registry;
    for (std::int32_t at = 0; at < registry.definitions.count; ++at) {
        auto* captured = definitions(registry) + at;
        assignDefinitionClass(*captured, -1, runtime);
        if (captured->chords.data) {
            auto* allocator = captured->allocator;
            allocator->release(allocator->context, captured->chords.data);
        }
        captured->chords.data = nullptr;
        captured->chords.count = captured->chords.capacity = 0;
    }
    const auto eventId = source.FindName("event");
    const auto shortcutId = source.FindName("shortcut");
    const auto buttonId = source.FindName("button");
    const auto count = source.BlockCount();
    for (std::int32_t at = 0; at < count; ++at) {
        const auto* event = source.GetBlock(at);
        if (!event || source.FindName(event->BlockName()) != eventId) continue;
        const auto* name = event->GetStr("name", nullptr);
        if (!name) continue;
        const auto id = runtime.names->Acquire(name); //real006df4d0, existing-name +2 behavior
        try { LoadGameInputShortcutDefinition(id, *event, shortcutId, buttonId); }
        catch (...) { if (id != -1) runtime.names->Release(id); throw; }
        if (id != -1) runtime.names->Release(id);
    }
}
void LoadGameInputShortcutDefinition(const std::int32_t& classId,
    const foundation::DataBlock& event, std::int32_t shortcutNameId, std::int32_t buttonNameId) {
    auto& runtime = GameInputShortcutServices::Required().runtime;
    auto* definition = ensureDefinition(classId, runtime);
    if (!definition) return;
    assignDefinitionClass(*definition, classId, runtime); //owned even if no valid button follows
    const auto count = event.BlockCount();
    for (std::int32_t at = 0; at < count; ++at) {
        const auto* shortcut = event.GetBlock(at);
        if (!shortcut || event.FindName(shortcut->BlockName()) != shortcutNameId) continue;
        GuiShortcutChord candidate;
        if (!makeChord(*shortcut, buttonNameId, candidate)) continue;
        bool found = false;
        const auto capturedCount = definition->chords.count;
        auto* capturedChords = chords(*definition);
        for (std::int32_t chord = 0; chord < capturedCount; ++chord) {
            if (std::memcmp(capturedChords + chord, &candidate, 24) != 0) continue;
            found = true;
            break;
        }
        if (found) continue; //duplicates do not repeat the second ClassId assignment
        appendChord(*definition, candidate);
        assignDefinitionClass(*definition, classId, runtime);
    }
}
void AddGameInputShortcut(std::int32_t classId,const input::GuiShortcutChord& chord) {
    //The text loader and native006D9A70 use the same compact/sort/deduplicate
    //operation and owned ClassId. Reuse that canonical operation, not a second
    //set of bindings that the vehicle input code would never see.
    foundation::DataBlock event;auto& shortcut=event.AddBlock("shortcut");
    for(const auto& button:chord.buttons) {
        auto& out=shortcut.AddBlock("button");out.SetInt("deviceId",button.device);out.SetInt("buttonId",button.code);
    }
    LoadGameInputShortcutDefinition(classId,event,event.FindName("shortcut"),event.FindName("button"));
}
void RemoveGameInputShortcut(std::int32_t classId,const input::GuiShortcutChord& chord) {
    auto& runtime=GameInputShortcutServices::Required().runtime;auto& registry=runtime.registry;
    if(classId<0||classId>=registry.definitions.count)return;
    auto& definition=definitions(registry)[classId];
    if(!definition.references&&definitionClass(definition)==-1)return;
    foundation::DataBlock block;
    for(const auto& button:chord.buttons) {
        auto& out=block.AddBlock("button");out.SetInt("deviceId",button.device);out.SetInt("buttonId",button.code);
    }
    input::GuiShortcutChord sorted;if(!makeChord(block,block.FindName("button"),sorted))return;
    auto& table=definition.chords;auto* entries=chords(definition);
    for(std::int32_t i=0;i<table.count;++i) {
        if(std::memcmp(entries+i,&sorted,24))continue;
        const auto tail=table.count-i-1;if(tail>0)std::memmove(entries+i,entries+i+1,tail*24);
        --table.count;assignDefinitionClass(definition,classId,runtime);return; //only first match,006DA1DB
    }
}
}
