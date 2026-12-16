#include "GameFoundationBridge.h"
#include "GameState.h"
#include "GameIniFiles.h"
#include "game/ScoreParameters.h"
#include "game/GamePlayerParameters.h"
#include "memory/MemoryManagers.h"
#include "gui/ScreenLog.h"

#include <cstdarg>
#include <cstring>
#include <new>
#include <stdexcept>
#include <list>
#include <intrin.h>
#include <windows.h>

namespace {
namespace f = lrc::foundation;

struct AllocatorAdapter {
    NativeScoreAllocator native;
    f::ContainerAllocator* backend;
    // Only the established Global allocator records have native007a7c64.
    lrc::memory::GlobalAllocatorContext* globalShrink = nullptr;
};
static_assert(offsetof(AllocatorAdapter, native) == 0);

AllocatorAdapter& allocatorAdapter(NativeScoreAllocator* value) {
    return *reinterpret_cast<AllocatorAdapter*>(value);
}

// An x86 fastcall function with an unused EDX argument is the callable
// thiscall thunk: ECX remains the object and stack arguments/cleanup agree.
std::uint32_t __fastcall blockSizeThunk(NativeScoreAllocator* self, void*, const void* block) {
    auto& a = *allocatorAdapter(self).backend;
    return a.getSize(a.context, const_cast<void*>(block));
}

void* __fastcall allocateThunk(NativeScoreAllocator* self, void*, std::uint32_t bytes) {
    auto& a = *allocatorAdapter(self).backend;
    auto* result = a.allocate(a.context, bytes);
    return result;
}

void* __fastcall reallocateThunk(NativeScoreAllocator* self, void*, void* block,
                                std::uint32_t bytes) {
    auto& a = *allocatorAdapter(self).backend;
    auto* result = a.reallocate(a.context, block, bytes);
    return result;
}

void __fastcall releaseThunk(NativeScoreAllocator* self, void*, void* block) {
    auto& a = *allocatorAdapter(self).backend;
    a.release(a.context, block);
}

//007a7c64 is a void shrink operation, distinct from +1c capacity and +20 realloc.
// Keep its native ownership/statistics/locking semantics in the existing Engine API.
void __fastcall shrinkThunk(NativeScoreAllocator* self, void*, void* block,
                            std::uint32_t bytes) {
    const auto* context = allocatorAdapter(self).globalShrink;
    if (!context)
        throw std::logic_error("Native shrink is not bound for this captured allocator backend");
    lrc::memory::ShrinkGlobal(*context->state, *context->platform, block, bytes);
}

bool __fastcall hasCapacityThunk(NativeScoreAllocator*, void*, void* block,
                                std::uint32_t bytes) {
    return lrc::memory::AllocationHasCapacity(block, bytes);
}

const NativeScoreAllocatorVTable allocatorMethods{
    0, 0,
    reinterpret_cast<decltype(NativeScoreAllocatorVTable::blockSize)>(&blockSizeThunk),
    0,
    reinterpret_cast<decltype(NativeScoreAllocatorVTable::allocate)>(&allocateThunk),
    0,
    reinterpret_cast<decltype(NativeScoreAllocatorVTable::shrink)>(&shrinkThunk),
    reinterpret_cast<decltype(NativeScoreAllocatorVTable::hasCapacity)>(&hasCapacityThunk),
    reinterpret_cast<decltype(NativeScoreAllocatorVTable::reallocate)>(&reallocateThunk),
    reinterpret_cast<decltype(NativeScoreAllocatorVTable::release)>(&releaseThunk),
};

f::ContainerAllocator containerAllocator(NativeScoreAllocator* native) {
    return {native,
        [](void* p, std::uint32_t bytes) {
            auto* a = static_cast<NativeScoreAllocator*>(p);
            return a->methods->allocate(a, bytes);
        },
        [](void* p, void* block) {
            auto* a = static_cast<NativeScoreAllocator*>(p);
            return a->methods->blockSize(a, block);
        },
        [](void* p, void* block, std::uint32_t bytes) {
            auto* a = static_cast<NativeScoreAllocator*>(p);
            return a->methods->reallocate(a, block, bytes);
        },
        [](void* p, void* block) {
            auto* a = static_cast<NativeScoreAllocator*>(p);
            a->methods->release(a, block);
        }};
}

lrc::game::GameFoundationBridge* activeBridge = nullptr;

lrc::game::GameFoundationBridge& bridge() {
    if (!activeBridge)
        throw std::logic_error("LRC foundation services must be activated before game initialization");
    return *activeBridge;
}

NativeScoreProfileBlock* __fastcall addBlockThunk(NativeScoreProfileBlock* self,
                                                void*, const char* name) {
    auto& block = lrc::game::ProfileObject(*self);
    return lrc::game::ProfileHandle(block.GetOrAddBlock(name));
}

std::int32_t __fastcall nameIdThunk(const NativeScoreProfileBlock* self,
                                  void*, const char* name) {
    return lrc::game::ProfileObject(*self).FindName(name);
}

const NativeScoreProfileBlock* __fastcall findBlockThunk(
    const NativeScoreProfileBlock* self, void*, std::int32_t name, std::int32_t after) {
    const auto* found = lrc::game::ProfileObject(*self).FindNextBlock(name, after);
    return found ? lrc::game::ProfileHandle(*found) : nullptr;
}

float __fastcall getRealThunk(const NativeScoreProfileBlock* self, void*,
                             const char* name, float fallback) {
    return lrc::game::ProfileObject(*self).GetReal(name, fallback);
}

void __fastcall setRealThunk(NativeScoreProfileBlock* self, void*,
                            const char* name, float value) {
    lrc::game::ProfileObject(*self).SetReal(name, value);
}

// Borrow the raw String header while the existing Engine formatter emits into
// it. No extra string allocation/copy and no cast to an owning StringBuffer.
class NativeStringOutput {
public:
    NativeStringOutput(NativeScoreString& text, f::ContainerAllocator& allocator)
        : text_(text), allocator_(allocator),
          storage_{text.capacity, text.count,
                   reinterpret_cast<unsigned char*>(text.characters)} {}

    ~NativeStringOutput() { Publish(); }

    void Clear() {
        f::AssignStringStorage(storage_, allocator_, nullptr);
        Publish();
    }

    bool HasTerminator() const noexcept { return storage_.count != 0; }

    bool BeginAppend() {
        if (!HasTerminator()) Clear();
        if (!HasTerminator()) return false;
        position_ = storage_.count - 1;
        return true;
    }

    void Assign(const char* value) {
        f::AssignStringStorage(storage_, allocator_, value);
        Publish();
    }

    // 00795a68: append before the existing terminator, using the native
    // eight-byte growth quantum. The header is borrowed, never owned here.
    std::int32_t Append(const char* text) {
        if (!HasTerminator()) Clear();
        if (!HasTerminator()) return -1;
        if (!text) return storage_.count - 1;
        const auto result = f::InsertRecords(storage_, allocator_, storage_.count - 1,
            static_cast<std::int32_t>(std::strlen(text)), 1, text, 8);
        Publish();
        return result;
    }

    f::FormatSink Sink() noexcept {
        return {this,
            [](void* p, const char* bytes, std::int32_t count) {
                return static_cast<NativeStringOutput*>(p)->Write(bytes, count);
            },
            [](void* p, unsigned char c, std::int32_t count) {
                return static_cast<NativeStringOutput*>(p)->Repeat(c, count);
            }};
    }

private:
    void Publish() noexcept {
        text_.capacity = storage_.capacity;
        text_.count = storage_.count;
        text_.characters = reinterpret_cast<char*>(storage_.data);
    }

    void RollBack() {
        if (inserted_ != 0) {
            const auto tail = storage_.count - inserted_;
            if (tail > 0)
                std::memmove(storage_.data, storage_.data + inserted_, tail);
            storage_.count -= inserted_;
        }
        Publish();
    }

    std::int32_t Write(const char* bytes, std::int32_t count) {
        if (f::InsertRecords(storage_, allocator_, position_, count, 1, bytes, 1024) < 0) {
            RollBack();
            return -1;
        }
        position_ += count;
        inserted_ += count;
        Publish();
        return count;
    }

    std::int32_t Repeat(unsigned char c, std::int32_t count) {
        if (f::InsertRecords(storage_, allocator_, position_, count, 1, nullptr, 1024) < 0) {
            RollBack();
            return -1;
        }
        if (count > 0)
            std::memset(storage_.data + position_, c, count);
        position_ += count;
        inserted_ += count;
        Publish();
        return count;
    }

    NativeScoreString& text_;
    f::ContainerAllocator& allocator_;
    f::RawStorage storage_;
    std::int32_t position_ = 0;
    std::int32_t inserted_ = 0;
};

void __fastcall formatStringThunk(NativeScoreString* text, void*, std::int32_t,
                                 const char* format, const std::int32_t* arguments) {
    auto allocator = containerAllocator(text->allocator);
    NativeStringOutput output(*text, allocator);
    output.Clear();
    if (output.HasTerminator())
        f::FormatTo(output.Sink(), format,
            {reinterpret_cast<const unsigned char*>(arguments)}, bridge().FormatWorkspace());
}

std::int32_t __fastcall appendStringThunk(NativeScoreString* text, void*, const char* suffix) {
    auto allocator = containerAllocator(text->allocator);
    NativeStringOutput output(*text, allocator);
    return output.Append(suffix);
}

void __fastcall assignStringThunk(NativeScoreString* text, void*, const char* value) {
    auto allocator = containerAllocator(text->allocator);
    NativeStringOutput output(*text, allocator);
    output.Assign(value);
}
}

namespace lrc::game {
foundation::ContainerAllocator BorrowGameNativeAllocator(NativeScoreAllocator* native) noexcept {
    return containerAllocator(native);
}
struct GameFoundationBridge::State {
    // Outlives all five native prefixes below; GameProcessFoundation composes
    // these established records from GlobalContainerAllocator (temporary aliases default).
    memory::GlobalAllocatorContext globalShrink;
    AllocatorAdapter defaultMemory, manager2, score, strings, temporary;
    struct CapturedView {
        NativeScoreAllocator* native;
        foundation::ContainerAllocator semantic;
    };
    std::list<CapturedView> capturedAllocators;
    std::list<AllocatorAdapter> backendNativeViews;
    foundation::FileSystemRegistry& files;
    foundation::EngineDiagnostics& diagnostics;
    memory::MemoryManagerState& memory;
    std::uint8_t& memoryInitialized;
    memory::MemoryManagerPlatform& memoryPlatform;
    foundation::FormatWorkspace formatter;
    bool memorySynchronizationRequired = false;

    State(foundation::ContainerAllocator& defaults, foundation::ContainerAllocator& second,
          foundation::ContainerAllocator& a, foundation::ContainerAllocator& b,
          foundation::ContainerAllocator& c, foundation::FileSystemRegistry& fs,
          foundation::EngineDiagnostics& d, memory::MemoryManagerState& m, std::uint8_t& initialized,
          memory::MemoryManagerPlatform& mp)
        : globalShrink{&m, &mp},
          defaultMemory{{&allocatorMethods}, &defaults, &globalShrink},
          manager2{{&allocatorMethods}, &second, &globalShrink},
          score{{&allocatorMethods}, &a, &globalShrink},
          strings{{&allocatorMethods}, &b, &globalShrink},
          temporary{{&allocatorMethods}, &c, &globalShrink}, files(fs), diagnostics(d),
          memory(m), memoryInitialized(initialized), memoryPlatform(mp) {}
};

GameFoundationBridge::GameFoundationBridge(foundation::ContainerAllocator& defaultMemory,
    foundation::ContainerAllocator& manager2,
    foundation::ContainerAllocator& score,
    foundation::ContainerAllocator& strings, foundation::ContainerAllocator& temporary,
    foundation::FileSystemRegistry& files, foundation::EngineDiagnostics& diagnostics,
    memory::MemoryManagerState& memory, std::uint8_t& memoryInitialized,
    memory::MemoryManagerPlatform& memoryPlatform)
    : state_(std::make_unique<State>(defaultMemory, manager2, score, strings, temporary, files, diagnostics,
                                    memory, memoryInitialized, memoryPlatform)) {}

GameFoundationBridge::~GameFoundationBridge() { Deactivate(); }

void GameFoundationBridge::Activate() {
    if (activeBridge && activeBridge != this)
        throw std::logic_error("Only one LRC foundation service context can be active");
    activeBridge = this;
    lrc_score_host::defaultAllocator = DefaultAllocator(); raceEditor.get<NativeScoreAllocator*, 0x4428>() = lrc_score_host::defaultAllocator; //mirrored for lifted code
    lrc_score_host::manager2Allocator = Manager2Allocator(); raceEditor.get<NativeScoreAllocator*, 0x442c>() = lrc_score_host::manager2Allocator; //mirrored for lifted code
    lrc_score_host::scoreAllocator = ScoreAllocator(); raceEditor.get<NativeScoreAllocator*, 0x4430>() = lrc_score_host::scoreAllocator; //mirrored for lifted code
    lrc_score_host::stringAllocator = StringAllocator(); raceEditor.get<NativeScoreAllocator*, 0x4434>() = lrc_score_host::stringAllocator; //mirrored for lifted code
    lrc_score_host::temporaryAllocator = TemporaryAllocator(); raceEditor.get<NativeScoreAllocator*, 0x4438>() = lrc_score_host::temporaryAllocator; //mirrored for lifted code
}

void GameFoundationBridge::Deactivate() noexcept {
    if (activeBridge == this) {
        lrc_score_host::defaultAllocator = nullptr; raceEditor.get<NativeScoreAllocator*, 0x4428>() = lrc_score_host::defaultAllocator; //mirrored for lifted code
        lrc_score_host::manager2Allocator = nullptr; raceEditor.get<NativeScoreAllocator*, 0x442c>() = lrc_score_host::manager2Allocator; //mirrored for lifted code
        lrc_score_host::scoreAllocator = nullptr; raceEditor.get<NativeScoreAllocator*, 0x4430>() = lrc_score_host::scoreAllocator; //mirrored for lifted code
        lrc_score_host::stringAllocator = nullptr; raceEditor.get<NativeScoreAllocator*, 0x4434>() = lrc_score_host::stringAllocator; //mirrored for lifted code
        lrc_score_host::temporaryAllocator = nullptr; raceEditor.get<NativeScoreAllocator*, 0x4438>() = lrc_score_host::temporaryAllocator; //mirrored for lifted code
        activeBridge = nullptr;
    }
}

GameFoundationBridge& GameFoundationBridge::Required() { return bridge(); }

NativeScoreAllocator* GameFoundationBridge::DefaultAllocator() noexcept { return &state_->defaultMemory.native; }
NativeScoreAllocator* GameFoundationBridge::Manager2Allocator() noexcept { return &state_->manager2.native; }
NativeScoreAllocator* GameFoundationBridge::ScoreAllocator() noexcept { return &state_->score.native; }
NativeScoreAllocator* GameFoundationBridge::StringAllocator() noexcept { return &state_->strings.native; }
NativeScoreAllocator* GameFoundationBridge::TemporaryAllocator() noexcept {
    //007a8054 publishes009b6a38 as the very same record as009b6a28.
    //Captured native pointers must retain that identity when current names
    //one of the four established manager slots.
    const auto* current=state_->memory.current;
    if (current && current==state_->memory.manager1) return DefaultAllocator();
    if (current && current==state_->memory.manager2) return Manager2Allocator();
    if (current && current==state_->memory.manager3) return ScoreAllocator();
    if (current && current==state_->memory.manager4) return StringAllocator();
    return &state_->temporary.native;
}
void GameFoundationBridge::RequireMemorySynchronization() {
    SetMemorySynchronization(1);
    state_->memorySynchronizationRequired = true;
}
void GameFoundationBridge::SetMemorySynchronization(std::uint32_t enabled) {
    // Network discovery can finish while the input workers still use the heap.
    if (state_->memorySynchronizationRequired && static_cast<std::uint8_t>(enabled) == 0) return;
    memory::SetMemorySynchronization(state_->memory, state_->memoryPlatform, enabled);
}
NativeScoreAllocator* GameFoundationBridge::RequiredStringAllocator() {
    memory::GetMemoryManager(state_->memory, state_->memoryInitialized, state_->memoryPlatform, 4);
    lrc_score_host::stringAllocator = StringAllocator(); raceEditor.get<NativeScoreAllocator*, 0x4434>() = lrc_score_host::stringAllocator; //mirrored for lifted code
    return lrc_score_host::stringAllocator;
}
NativeScoreAllocator* GameFoundationBridge::RequiredDefaultAllocator() {
    memory::GetMemoryManager(state_->memory, state_->memoryInitialized, state_->memoryPlatform, 1);
    lrc_score_host::defaultAllocator = DefaultAllocator(); raceEditor.get<NativeScoreAllocator*, 0x4428>() = lrc_score_host::defaultAllocator; //mirrored for lifted code
    return lrc_score_host::defaultAllocator;
}
NativeScoreAllocator* GameFoundationBridge::RequiredScoreAllocator() {
    memory::GetMemoryManager(state_->memory, state_->memoryInitialized, state_->memoryPlatform, 3);
    lrc_score_host::scoreAllocator = ScoreAllocator(); raceEditor.get<NativeScoreAllocator*, 0x4430>() = lrc_score_host::scoreAllocator; //mirrored for lifted code
    return lrc_score_host::scoreAllocator;
}
NativeScoreAllocator* GameFoundationBridge::RequiredManager2Allocator() {
    memory::GetMemoryManager(state_->memory, state_->memoryInitialized, state_->memoryPlatform, 2);
    lrc_score_host::manager2Allocator = Manager2Allocator(); raceEditor.get<NativeScoreAllocator*, 0x442c>() = lrc_score_host::manager2Allocator; //mirrored for lifted code
    return lrc_score_host::manager2Allocator;
}
foundation::FileSystemRegistry& GameFoundationBridge::Files() noexcept { return state_->files; }
foundation::EngineDiagnostics& GameFoundationBridge::Diagnostics() noexcept { return state_->diagnostics; }
foundation::FormatWorkspace& GameFoundationBridge::FormatWorkspace() noexcept { return state_->formatter; }
foundation::ContainerAllocator& GameFoundationBridge::TemporaryBackend() noexcept { return *state_->temporary.backend; }
foundation::ContainerAllocator& GameFoundationBridge::StringBackend() noexcept { return *state_->strings.backend; }

foundation::ContainerAllocator& GameFoundationBridge::CapturedAllocator(NativeScoreAllocator* native) {
    for (auto& view : state_->capturedAllocators)
        if (view.native == native) return view.semantic;
    state_->capturedAllocators.push_back({native, BorrowGameNativeAllocator(native)});
    return state_->capturedAllocators.back().semantic;
}

NativeScoreAllocator* GameFoundationBridge::NativeAllocatorForBackend(
    foundation::ContainerAllocator& backend) {
    for (auto* adapter : {&state_->defaultMemory, &state_->manager2, &state_->score,
                         &state_->strings, &state_->temporary})
        if (adapter->backend == &backend) return &adapter->native;
    for (auto& view : state_->capturedAllocators)
        if (&view.semantic == &backend) return view.native;
    for (auto& adapter : state_->backendNativeViews)
        if (adapter.backend == &backend) return &adapter.native;
    state_->backendNativeViews.push_back({{&allocatorMethods}, &backend});
    return &state_->backendNativeViews.back().native;
}

std::int32_t GameFoundationBridge::AppendFormatString(NativeScoreString& text,
    std::int32_t, const char* format, foundation::FormatArguments32 arguments) {
    auto allocator = containerAllocator(text.allocator);
    NativeStringOutput output(text, allocator);
    if (!output.BeginAppend()) return -1;
    return foundation::FormatTo(output.Sink(), format, arguments, FormatWorkspace());
}

void GameFoundationBridge::ReleaseAnyMemory(void* block) {
    memory::ReleaseAnyMemory(state_->memory, state_->memoryPlatform, block);
}

void GameFoundationBridge::LoadScoreParameters(ScoreParameters& parameters) {
    foundation::IniReader reader;
    GameIniFiles files(state_->files);
    // Native 004d23d0 constructs the reader on the stack and invokes each
    // section loader regardless of the file constructor's load result.
    reader.LoadFile("resources/game/score_params.cfg", files);
    parameters.Load(reader);
}

void GameFoundationBridge::LoadGamePlayerParameters(GamePlayerParameters& parameters) {
    foundation::IniReader reader;
    GameIniFiles files(state_->files);
    reader.LoadFile("resources/game/game_params.cfg", files);
    parameters.Load(reader);
}

void GameFoundationBridge::FormatScreenLogText(gui::ScreenLogEntry& entry,
    const char* format, foundation::FormatArguments32 arguments) {
    NativeScoreString text{entry.text.capacity, entry.text.count,
                          reinterpret_cast<char*>(entry.text.data), nullptr};
    {
        NativeStringOutput output(text, *entry.textAllocator);
        output.Clear();
        if (output.HasTerminator())
            foundation::FormatTo(output.Sink(), format, arguments, state_->formatter);
    }
    entry.text.capacity = text.capacity;
    entry.text.count = text.count;
    entry.text.data = reinterpret_cast<unsigned char*>(text.characters);
}

NativeScoreProfileBlock* ProfileHandle(foundation::DataBlock& block) noexcept {
    return reinterpret_cast<NativeScoreProfileBlock*>(&block);
}
const NativeScoreProfileBlock* ProfileHandle(const foundation::DataBlock& block) noexcept {
    return reinterpret_cast<const NativeScoreProfileBlock*>(&block);
}
foundation::DataBlock& ProfileObject(NativeScoreProfileBlock& block) noexcept {
    return *reinterpret_cast<foundation::DataBlock*>(&block);
}
const foundation::DataBlock& ProfileObject(const NativeScoreProfileBlock& block) noexcept {
    return *reinterpret_cast<const foundation::DataBlock*>(&block);
}
NativeScoreProfileBlock* CreateProfileBlock(NativeScoreAllocator* allocator) {
    static_assert(sizeof(foundation::DataBlock) <= 0x30);
    void* storage = allocator->methods->allocate(allocator, 0x30);
    if (!storage) return nullptr;
    try {
        return ProfileHandle(*new (storage) foundation::DataBlock());
    } catch (...) {
        lrc_score_host::releaseAnyMemory(storage);
        throw;
    }
}
void DestroyProfileBlock(NativeScoreProfileBlock* block) {
    if (!block) return;
    ProfileObject(*block).~DataBlock();
    lrc_score_host::releaseAnyMemory(block);
}
void ClearProfileContents(NativeScoreProfileBlock& block) {
    auto& object = ProfileObject(block);
    // Use the existing semantic owner API. Removing contents retains the
    // shared NameMap and block name; DataBlock::Reset creates a new pool.
    while (object.ParamCount() > 0) object.RemoveParams(object.ParamName(0));
    while (object.BlockCount() > 0) {
        const auto* name = object.GetBlock(0)->BlockName();
        if (!name) throw std::logic_error("Semantic DataBlock API cannot remove an unnamed child");
        object.RemoveBlocks(name);
    }
}

void AppendGameDataBlockCopy(foundation::DataBlock& destination, const foundation::DataBlock& source) {
    destination.SetBlockName(source.BlockName());
    for (std::int32_t index = 0; index < source.ParamCount(); ++index) {
        const auto* name = source.ParamName(index);
        switch (source.GetParamType(index)) {
        case foundation::ParamType::String: destination.AddStr(name, source.GetStr(index)); break;
        case foundation::ParamType::Int: destination.AddInt(name, source.GetInt(index)); break;
        case foundation::ParamType::Real: destination.AddReal(name, source.GetReal(index)); break;
        case foundation::ParamType::Point2: destination.AddPoint2(name, source.GetPoint2(index)); break;
        case foundation::ParamType::Point3: destination.AddPoint3(name, source.GetPoint3(index)); break;
        case foundation::ParamType::Point4: destination.AddPoint4(name, source.GetPoint4(index)); break;
        case foundation::ParamType::IPoint2: destination.AddIPoint2(name, source.GetIPoint2(index)); break;
        case foundation::ParamType::IPoint3: destination.AddIPoint3(name, source.GetIPoint3(index)); break;
        case foundation::ParamType::Bool: destination.AddBool(name, source.GetBool(index)); break;
        case foundation::ParamType::Color: destination.AddColor(name, source.GetColor(index)); break;
        case foundation::ParamType::Matrix: destination.AddMatrix(name, source.GetMatrix(index)); break;
        default: throw std::logic_error("DataBlock copy encountered a parameter type absent from the Engine owner API");
        }
    }
    for (std::int32_t index = 0; index < source.BlockCount(); ++index) {
        const auto& child = *source.GetBlock(index);
        AppendGameDataBlockCopy(destination.AddBlock(child.BlockName()), child);
    }
}

NativeScoreProfileBlock* CloneProfileBlock(const foundation::DataBlock& source, NativeScoreAllocator* allocator) {
    auto* result = CreateProfileBlock(allocator);
    if (!result) return nullptr;
    try {
        AppendGameDataBlockCopy(ProfileObject(*result), source);
        return result;
    } catch (...) {
        DestroyProfileBlock(result);
        throw;
    }
}

foundation::DataBlock& AddGameDataBlockCopy(foundation::DataBlock& parent,
    const foundation::DataBlock& source, const char* overrideName) {
    auto& result = parent.AddBlock(overrideName ? overrideName : source.BlockName());
    AppendGameDataBlockCopy(result, source);
    result.SetBlockName(overrideName ? overrideName : source.BlockName());
    return result;
}
}

namespace lrc_score_host {
NativeScoreAllocator* defaultAllocator = nullptr;
NativeScoreAllocator* manager2Allocator = nullptr;
NativeScoreAllocator* scoreAllocator = nullptr;
NativeScoreAllocator* stringAllocator = nullptr;
NativeScoreAllocator* temporaryAllocator = nullptr;

const NativeScoreProfileApi profileApi{
    reinterpret_cast<decltype(NativeScoreProfileApi::getOrAddBlock)>(&addBlockThunk),
    reinterpret_cast<decltype(NativeScoreProfileApi::getNameId)>(&nameIdThunk),
    reinterpret_cast<decltype(NativeScoreProfileApi::findBlock)>(&findBlockThunk),
    reinterpret_cast<decltype(NativeScoreProfileApi::getReal)>(&getRealThunk),
    reinterpret_cast<decltype(NativeScoreProfileApi::setReal)>(&setRealThunk),
};

void (__thiscall* formatString)(NativeScoreString*, std::int32_t, const char*, const std::int32_t*) =
    reinterpret_cast<decltype(formatString)>(&formatStringThunk);

std::int32_t (__thiscall* appendString)(NativeScoreString*, const char*) =
    reinterpret_cast<decltype(appendString)>(&appendStringThunk);

void (__thiscall* assignString)(NativeScoreString*, const char*) =
    reinterpret_cast<decltype(assignString)>(&assignStringThunk);

NativeScoreFile* __fastcall openFile(const char* path, std::int32_t flags) {
    return reinterpret_cast<NativeScoreFile*>(bridge().Files().Open(path, flags));
}

std::int32_t __fastcall fileSize(NativeScoreFile* file) {
    return bridge().Files().GetSize(*reinterpret_cast<f::FileHandle*>(file));
}

void __fastcall readFile(NativeScoreFile* file, void* destination, std::int32_t bytes) {
    f::ReadFile(*reinterpret_cast<f::FileHandle*>(file), destination, bytes);
}

std::int32_t __fastcall closeFile(NativeScoreFile* file) {
    return bridge().Files().Close(reinterpret_cast<f::FileHandle*>(file)) ? 1 : 0;
}

void __fastcall releaseAnyMemory(void* storage) {
    bridge().ReleaseAnyMemory(storage);
}
NativeScoreAllocator* requiredStringAllocator() {
    return bridge().RequiredStringAllocator();
}
NativeScoreAllocator* requiredScoreAllocator() {
    return bridge().RequiredScoreAllocator();
}

std::int32_t __fastcall insertArray(void** entries, std::int32_t* capacity,
    std::int32_t* count, NativeScoreAllocator* native, std::int32_t at,
    std::int32_t added, std::int32_t itemBytes, const void* items, std::int32_t growth) {
    auto allocator = containerAllocator(native);
    f::RawStorage storage{*capacity, *count, static_cast<unsigned char*>(*entries)};
    const auto result = f::InsertRecords(storage, allocator, at, added, itemBytes, items, growth);
    *entries = storage.data;
    *capacity = storage.capacity;
    *count = storage.count;
    return result;
}

void __fastcall setDiagnosticLocation(const char* file, std::int32_t line) {
    bridge().Diagnostics().SetContext(file, line);
}

void __cdecl reportDiagnostic(const char* message, ...) {
    va_list args;
    va_start(args, message);
    try {
        bridge().Diagnostics().VFatal(1, message, reinterpret_cast<const unsigned char*>(args));
    } catch (...) {
        va_end(args);
        throw;
    }
    va_end(args);
}
}
