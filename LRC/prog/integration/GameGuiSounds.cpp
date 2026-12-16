#include "GameGuiSounds.h"
#include "GameFoundationBridge.h"
#include "game/GamePlayerCar.h"
#include <new>
#include <stdexcept>

namespace lrc::game {
namespace {
GameGuiSoundServices* activeGuiSounds = nullptr;
struct ConsumedClassId {
    std::int32_t id;
    ~ConsumedClassId() noexcept(false) { if (id != -1) GameGuiSoundServices::Required().names->Release(id); }
};
bool guiNameCapacity(void* context, void* block, std::uint32_t bytes) {
    auto* allocator = static_cast<NativeScoreAllocator*>(context);
    return allocator->methods->hasCapacity(allocator, block, bytes);
}
void guiNameContext(void*, const char* source, std::int32_t line) {
    GameFoundationBridge::Required().Diagnostics().SetContext(source, line);
}
void guiNameInvalidRelease(void*, std::int32_t references, const char* name,
    std::int32_t id, const char* label) {
    GameFoundationBridge::Required().Diagnostics().FatalWithShutdown(
        "attempt to decrement refcount %d of name='%s', id=%d in global name map %s",
        references, name, id, label); //existing Engine diagnostic text00a009a0
}
}
struct GuiSoundNameMapBinding {
    foundation::ContainerAllocator records;
    foundation::GlobalNameStorage* storage;
    std::unique_ptr<foundation::GlobalNameMap> owner;
    GuiSoundNameMapBinding(foundation::GlobalNameStorage* storage, NativeScoreAllocator* allocator)
        : records(BorrowGameNativeAllocator(allocator)), storage(storage) {
        ::new (storage) foundation::GlobalNameStorage;
        foundation::ConstructGlobalNameStorage(*storage, "GuiSounds", records);
        owner = std::make_unique<foundation::GlobalNameMap>(*storage,
            GameFoundationBridge::Required().StringBackend(),
            foundation::GlobalNameCallbacks{allocator, &guiNameCapacity, &guiNameContext, &guiNameInvalidRelease});
    }
    ~GuiSoundNameMapBinding() {
        owner.reset();
        GameFoundationBridge::Required().ReleaseAnyMemory(storage);
    }
};
GameGuiSoundServices::GameGuiSoundServices(ScoreNativeTable<NativeGameGuiSound*>& records,
    foundation::GlobalNameMap*& map, NativeAudioSystem*& audio, std::uint32_t& mode,
    const GameAudioImports& calls) noexcept
    : sounds(records), names(map), system(audio), soundCreationMode(mode), imports(calls) {}
GameGuiSoundServices::~GameGuiSoundServices() { Deactivate(); }
void GameGuiSoundServices::Activate() {
    if (activeGuiSounds && activeGuiSounds != this) throw std::logic_error("GUI sound owner already composed");
    activeGuiSounds = this;
}
void GameGuiSoundServices::Deactivate() noexcept { if (activeGuiSounds == this) activeGuiSounds = nullptr; }
GameGuiSoundServices& GameGuiSoundServices::Required() {
    if (!activeGuiSounds) throw std::logic_error("GUI sound owner is not composed"); return *activeGuiSounds;
}
void GameGuiSoundServices::InitializeNameMap() {
    if (names) return;
    auto& foundation = GameFoundationBridge::Required();
    auto* allocator = foundation.Manager2Allocator();
    auto* storage = static_cast<lrc::foundation::GlobalNameStorage*>(
        allocator->methods->allocate(allocator, 0x24));
    if (storage) {
        try {
            auto* recordsAllocator = foundation.RequiredDefaultAllocator();
            ownedNames_ = std::make_unique<GuiSoundNameMapBinding>(storage, recordsAllocator);
        } catch (...) { foundation.ReleaseAnyMemory(storage); throw; }
        names = ownedNames_->owner.get();
    } else names = nullptr;
}
void InitializeGameGuiSoundNameMap() { GameGuiSoundServices::Required().InitializeNameMap(); }
void __fastcall DestroyGameGuiSound(NativeGameGuiSound* sound, void*, std::uint8_t flags) {
    auto& owner = GameGuiSoundServices::Required();
    try { if (sound->sound) owner.imports.releaseSound(sound->sound); }
    catch (...) { if (sound->classId != -1) owner.names->Release(sound->classId); throw; }
    if (sound->classId != -1) owner.names->Release(sound->classId);
    if (flags & 1) GameFoundationBridge::Required().ReleaseAnyMemory(sound);
}
void ReleaseGameGuiSounds() {
    auto& sounds = GameGuiSoundServices::Required().sounds;
    auto* entries = sounds.entries;
    auto count = sounds.count;
    for (std::int32_t i = 0; i < count; ++i) {
        if (entries[i]) {
            DestroyGameGuiSound(entries[i], nullptr, 1);
            entries = sounds.entries;
            count = sounds.count;
        }
    }
    if (entries) sounds.allocator->methods->release(sounds.allocator, entries);
    sounds.entries = nullptr;
    sounds.count = sounds.capacity = 0;
}
void __fastcall LoadGameGuiSoundDefinition(const foundation::DataBlock& block) {
    const auto* file = block.GetStr("file", nullptr);
    const auto* name = block.BlockName(); //00680a04(blockName) on same DataBlock owner
    auto& owner = GameGuiSoundServices::Required();
    if (!file || !name || !*name || !owner.system) return;
    NativeAudioSound* loaded;
    if (owner.imports.createSound(owner.system, file, owner.soundCreationMode, nullptr, &loaded) != 0) return;
    auto* allocator = GameFoundationBridge::Required().TemporaryAllocator();
    auto* record = static_cast<NativeGameGuiSound*>(allocator->methods->allocate(allocator, 0x0c));
    if (record) {
        ::new (record) NativeGameGuiSound;
        try {
            const auto id = owner.names->Acquire(name);
            try {
                record->classId = id;
                owner.names->AddRef(id);
                record->volume = 1.0f;
                record->sound = nullptr;
            } catch (...) { if (id != -1) owner.names->Release(id); throw; }
            if (id != -1) owner.names->Release(id); //temporary ClassId consumed after construction
        } catch (...) { GameFoundationBridge::Required().ReleaseAnyMemory(record); throw; }
    }
    record->sound = loaded; //native allocation-failure branch also reaches this store
    record->volume = block.GetReal("vol", record->volume);
    owner.sounds.append(record); //source pointer-Tab grows in groups of8 through its captured allocator
}
void __fastcall LoadGameGuiSounds(const char* filename) {
    ReleaseGameGuiSounds();
    foundation::DataBlock definitions;
    if (!LoadGameDataBlockFile(definitions, filename)) return;
    for (std::int32_t i = 0; i < definitions.BlockCount(); ++i)
        LoadGameGuiSoundDefinition(*definitions.GetBlock(i));
}
void __stdcall PlayGameGuiSound(std::int32_t id) { //005c77fc,75instructions (257bytes)
    ConsumedClassId reference{id};
    auto& owner = GameGuiSoundServices::Required();
    bool found = false;
    for (std::int32_t index = 0; index < owner.sounds.count; ++index) {
        auto* sound = owner.sounds.entries[index];
        const auto* first = owner.names->Name(sound->classId);
        const auto* second = owner.names->Name(id);
        if (first != second) continue; //native compares shared character pointers, not text
        NativePreferenceChannel* channel;
        sound = owner.sounds.entries[index];
        if (owner.imports.playSound(owner.system, -1, sound->sound, false, &channel) == 0) {
            sound = owner.sounds.entries[index];
            owner.imports.preferences.setChannelVolume(channel, sound->volume);
            owner.imports.setChannelPriority(channel, 0);
        }
        found = true; break;
    }
    if (!found) { const char* volatile observedName = owner.names->Name(id); (void)observedName; }
}
}
