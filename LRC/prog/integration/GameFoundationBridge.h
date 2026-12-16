#pragma once

#include "game/scoreholder_native.h"
#include "recovery/foundation_datablock.h"
#include "recovery/foundation_diagnostics.h"
#include "recovery/foundation_string_format.h"
#include "recovery/foundation_vfs.h"
#include <memory>

namespace lrc::memory { struct MemoryManagerState; class MemoryManagerPlatform; }
namespace lrc::gui { struct ScreenLogEntry; }

namespace lrc::game {

class ScoreParameters;
struct GamePlayerParameters;

// Borrow callbacks from a captured native allocator. This value owns no memory
// and never changes the allocator's lifetime or introduces a second manager.
foundation::ContainerAllocator BorrowGameNativeAllocator(NativeScoreAllocator*) noexcept;

// LRC-side composition of the existing recovered services. It owns only the
// ABI adapters; the allocators, VFS and diagnostics outlive this object and all
// game objects using its native allocator prefixes. No engine source changes.
class GameFoundationBridge {
public:
    GameFoundationBridge(foundation::ContainerAllocator& defaultMemory,
                         foundation::ContainerAllocator& manager2,
                         foundation::ContainerAllocator& score,
                         foundation::ContainerAllocator& strings,
                         foundation::ContainerAllocator& temporary,
                         foundation::FileSystemRegistry& files,
                         foundation::EngineDiagnostics& diagnostics,
                         memory::MemoryManagerState& memory,
                         std::uint8_t& memoryInitialized,
                         memory::MemoryManagerPlatform& memoryPlatform);
    ~GameFoundationBridge();
    GameFoundationBridge(const GameFoundationBridge&) = delete;
    GameFoundationBridge& operator=(const GameFoundationBridge&) = delete;

    void Activate();
    void Deactivate() noexcept;
    static GameFoundationBridge& Required();
    NativeScoreAllocator* DefaultAllocator() noexcept; // 009b6a28
    NativeScoreAllocator* Manager2Allocator() noexcept; // 009b6a2c
    NativeScoreAllocator* ScoreAllocator() noexcept;
    NativeScoreAllocator* StringAllocator() noexcept;
    NativeScoreAllocator* TemporaryAllocator() noexcept;
    NativeScoreAllocator* RequiredStringAllocator(); // getter007a7e50
    NativeScoreAllocator* RequiredDefaultAllocator(); // getter007a7e2c
    NativeScoreAllocator* RequiredManager2Allocator(); // getter007a7e38
    NativeScoreAllocator* RequiredScoreAllocator(); // getter007a7e44
    foundation::FileSystemRegistry& Files() noexcept;
    foundation::EngineDiagnostics& Diagnostics() noexcept;
    foundation::FormatWorkspace& FormatWorkspace() noexcept;
    foundation::ContainerAllocator& TemporaryBackend() noexcept;
    foundation::ContainerAllocator& StringBackend() noexcept;
    // Stable adapter for the exact allocator captured in a native Tab header.
    // The adapter owns no blocks and does not substitute the current allocator.
    foundation::ContainerAllocator& CapturedAllocator(NativeScoreAllocator*);
    // Reverse borrowed view for Engine record fields that carry a captured
    // ContainerAllocator. Existing native identities are returned unchanged.
    NativeScoreAllocator* NativeAllocatorForBackend(foundation::ContainerAllocator&);
    std::int32_t AppendFormatString(NativeScoreString&, std::int32_t initialSize,
        const char*, foundation::FormatArguments32); //00795c78/00795c9c
    void ReleaseAnyMemory(void*);
    void RequireMemorySynchronization();
    void SetMemorySynchronization(std::uint32_t enabled); //existing Engine007a7df0
    void LoadScoreParameters(ScoreParameters&);
    void LoadGamePlayerParameters(GamePlayerParameters&);
    void FormatScreenLogText(gui::ScreenLogEntry&, const char*, foundation::FormatArguments32);

private:
    struct State;
    std::unique_ptr<State> state_;
};

// Opaque handles represent the semantic DataBlock object only inside this
// bridge. They are never inspected as a native 0x30-byte DataBlock layout.
NativeScoreProfileBlock* ProfileHandle(foundation::DataBlock&) noexcept;
const NativeScoreProfileBlock* ProfileHandle(const foundation::DataBlock&) noexcept;
foundation::DataBlock& ProfileObject(NativeScoreProfileBlock&) noexcept;
const foundation::DataBlock& ProfileObject(const NativeScoreProfileBlock&) noexcept;
NativeScoreProfileBlock* CreateProfileBlock(NativeScoreAllocator*); // allocation0x30, 006806e4
void DestroyProfileBlock(NativeScoreProfileBlock*); // 00406d00 + 007a792c
void ClearProfileContents(NativeScoreProfileBlock&); // 006856d8: retain name pool and block name
// Semantic copy adapters for00680828/0068097c. They preserve values, duplicate
// parameters, null strings and child order, using the existing Engine owner API.
// Native NameMap pointer identity/refcount is not represented by these objects.
void AppendGameDataBlockCopy(foundation::DataBlock&, const foundation::DataBlock&);
NativeScoreProfileBlock* CloneProfileBlock(const foundation::DataBlock&, NativeScoreAllocator*);
foundation::DataBlock& AddGameDataBlockCopy(foundation::DataBlock& parent,
    const foundation::DataBlock& source, const char* overrideName);

}
