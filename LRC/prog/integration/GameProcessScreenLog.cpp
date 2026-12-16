#include "GameProcessScreenLog.h"
#include "GameProcessFoundation.h"
#include "gui/ScreenLogLifecycle.h"
#include <stdexcept>

namespace lrc::game {

struct GameProcessScreenLog::Storage {
    static Storage* canonicalActive;
    struct ExitTicket {
        Storage* owner;
        void (*callback)(void*);
        void* context;
    };
    GameProcessFoundation& foundation;
    foundation::RawStorage entries{}; //009333C4..CC, native Tab<String,metadata>
    foundation::ContainerAllocator* entryAllocator = nullptr; //009333D0
    std::uint32_t wordD4 = 0, wordD8 = 0; //BSS; Initialize writes0/1
    float originX = 0.0f, originY = 0.0f;
    std::int32_t font = 0;
    float elapsed = 0.0f;
    gui::ScreenLog queue;
    gui::ScreenLogLifecycle lifecycle;
    ExitTicket* ticket = nullptr;
    bool initialized = false, retired = false;

    gui::ScreenLogState View() noexcept {
        return {entries, entryAllocator, foundation.StringBackendCell(),
            originX, originY, font, elapsed};
    }
    static foundation::ContainerAllocator& DefaultStrings(void* context) {
        auto& owner = *static_cast<Storage*>(context);
        //007A7E50 publishes manager4. The semantic current-slot view must
        //observe that publication; each existing entry retains its own copy.
        (void)owner.foundation.Bridge().RequiredStringAllocator();
        auto*& current = owner.foundation.StringBackendCell();
        current = &owner.foundation.Bridge().StringBackend();
        return *current;
    }
    static std::uint32_t Resize(void*, foundation::ContainerAllocator&,
        void* previous, std::uint32_t bytes) {
        //Original allocator+1C is the boolean007A8814 capacity query. Native
        //Append calls it only for a larger-than-capacity Tab; no new allocator
        //or pointer-return interpretation replaces that original invariant.
        return memory::AllocationHasCapacity(previous, bytes);
    }
    static std::uint32_t EntryCallback(void*, std::uint32_t callbackWord,
        std::uint32_t event, gui::ScreenLogEntry* entry) {
        using Callback = std::uint32_t (__fastcall*)(std::uint32_t, gui::ScreenLogEntry*);
        return reinterpret_cast<Callback>(static_cast<std::uintptr_t>(callbackWord))(event, entry);
    }
    static std::int32_t RegisterExit(void* context, void (*callback)(void*), void* value) {
        auto& owner = *static_cast<Storage*>(context);
        auto ticket = std::make_unique<ExitTicket>();
        *ticket = {&owner, callback, value};
        const auto exits = owner.foundation.Exits();
        exits.add(exits.context, &Storage::Exit, ticket.get());
        owner.ticket = ticket.release();
        return 0;
    }
    static void Exit(void* context) {
        std::unique_ptr<ExitTicket> ticket(static_cast<ExitTicket*>(context));
        if (!ticket->owner) return;
        auto& owner = *ticket->owner;
        owner.ticket = nullptr;
        if (!owner.initialized || owner.retired) return;
        //Invoke the actual lifecycle callback/context registered by Initialize;
        //a host ticket only prevents a later CRT call into a destroyed wrapper.
        ticket->callback(ticket->context);
        owner.Retire();
    }
    void Retire() noexcept {
        retired = true;
        if (canonicalActive == this) canonicalActive = nullptr;
    }
    void Destroy() {
        if (!initialized || retired) return;
        lifecycle.Destroy(); //005C0F54; no callbacks, no raw metadata rewrite
        Retire();
    }
    explicit Storage(GameProcessFoundation& process)
        : foundation(process), queue(View(), {this, &DefaultStrings, &Resize, &EntryCallback}),
          lifecycle({View(), foundation.ScoreBackendCell(), wordD4, wordD8},
              {this, &RegisterExit}) {}
    ~Storage() {
        Destroy();
        if (ticket) ticket->owner = nullptr;
    }
};
GameProcessScreenLog::Storage* GameProcessScreenLog::Storage::canonicalActive = nullptr;

GameProcessScreenLog::GameProcessScreenLog(GameProcessFoundation& foundation)
    : storage_(std::make_unique<Storage>(foundation)) {}
GameProcessScreenLog::~GameProcessScreenLog() = default;
void GameProcessScreenLog::Activate() {
    auto& owner = *storage_;
    if (owner.retired) throw std::logic_error("Native screen-log storage has already been destroyed");
    if (Storage::canonicalActive && Storage::canonicalActive != &owner)
        throw std::logic_error("Another canonical screen-log queue is already active");
    if (!owner.initialized) {
        owner.lifecycle.Initialize();
        owner.initialized = true;
    }
    Storage::canonicalActive = &owner;
}
void GameProcessScreenLog::Shutdown() { storage_->Destroy(); }
bool GameProcessScreenLog::Active() const noexcept {
    return storage_->initialized && !storage_->retired && Storage::canonicalActive == storage_.get();
}
void GameProcessScreenLog::ClearActive() {
    if (auto* owner = Storage::canonicalActive) owner->queue.Clear();
}
gui::ScreenLog& GameProcessScreenLog::Log() { Activate(); return storage_->queue; }
gui::ScreenLogState GameProcessScreenLog::State() { Activate(); return storage_->View(); }
}
