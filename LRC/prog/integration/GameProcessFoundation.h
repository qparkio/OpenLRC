#pragma once

#include "GameFoundationBridge.h"
#include "GameIniFiles.h"
#include "memory/MemoryManagers.h"
#include "recovery/foundation.h"
#include "recovery/foundation_core_startup.h"
#include "recovery/foundation_vfs_startup.h"
#include "core/RecoveredThreadContexts.h"
#include "core/RecoveredThreadExceptions.h"
#include <memory>

namespace lrc::game {

// One process owns the existing heap, manager slots, VFS, module registry and
// diagnostic storage. Game/Engine service contexts borrow these same objects.
// This host composition object is not an overlay of discontiguous PE globals.
class GameProcessFoundation final {
public:
    GameProcessFoundation();
    ~GameProcessFoundation();
    GameProcessFoundation(const GameProcessFoundation&) = delete;
    GameProcessFoundation& operator=(const GameProcessFoundation&) = delete;

    void Activate();
    void Deactivate() noexcept;
    void RunProcessExits(); //while all borrowed game/Engine services remain active
    void InitializeCore(); //00702fdc core-module slice, before game callbacks
    void InitializeRuntimeTables(); //00702fdc seed +0067ae9c MathTables
    void ShutdownCore(); //00794238
    void AddSearchPath(const char*); //00793d78
    void InitializeMemory(); //007a8054

    GameFoundationBridge& Bridge() noexcept;
    GameIniFiles& IniFiles() noexcept;
    foundation::FileSystemRegistry& Files() noexcept;
    foundation::ModuleRegistry& Modules() noexcept;
    foundation::CoreStartupState& CoreState() noexcept;
    foundation::EngineDiagnostics& Diagnostics() noexcept;
    foundation::DiagnosticState& DiagnosticState() noexcept;
    foundation::DiagnosticCallbacks& DiagnosticCallbacks() noexcept;
    foundation::DiagnosticPlatform& DiagnosticPlatform() noexcept;
    foundation::EngineClock& Clock() noexcept;
    foundation::EngineTimeState& Time() noexcept;
    foundation::LifecycleCallbacks& Lifecycle() noexcept;
    foundation::LifecycleExitRegistration Exits() noexcept;
    foundation::ContainerAllocator& DefaultBackend() noexcept;
    foundation::ContainerAllocator& Manager2Backend() noexcept;
    foundation::ContainerAllocator& ScoreBackend() noexcept;
    foundation::ContainerAllocator*& ScoreBackendCell() noexcept; //009b6a30 semantic current manager3 cell
    foundation::ContainerAllocator& StringBackend() noexcept;
    foundation::ContainerAllocator& TemporaryBackend() noexcept;
    foundation::ContainerAllocator*& StringBackendCell() noexcept; //009b6a34 semantic view
    memory::MemoryManagerState& MemoryState() noexcept; //009b6a00..47
    memory::MoreCoreState& MoreCoreState() noexcept; //009b6a60..d6f
    memory::MemoryManagerPlatform& MemoryPlatform() noexcept;
    const LegacyHeapPlatform& HeapPlatform() const noexcept;
    std::uint8_t& MemoryInitialized() noexcept; //0092da18
    void*& CrtHeap() noexcept; //009ba670, shared by native CRT/socket adapters
    diagnostics::ThreadContextRegistry& ThreadContexts() noexcept; //009b6440
    diagnostics::ThreadExceptionRuntime& ThreadExceptions() noexcept;
    std::int32_t& ArgumentCount() noexcept; //009b6f84
    const char* const*& Arguments() noexcept; //009b6f88
    std::int32_t& SavedArgumentCount() noexcept; //009a11fc
    const char**& SavedArguments() noexcept; //009a1200
    std::uint32_t& AnimationRandom() noexcept; //0092d8f4
    std::uint32_t& MathCpuClassification() noexcept; //009b7508
    foundation::MathTables& MathTables(); //same sole0067ae9c owner

private:
    struct State;
    std::unique_ptr<State> state_;
};
}
