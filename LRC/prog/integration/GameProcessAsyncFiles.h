#pragma once
#include "recovery/async_file_handles.h"
#include <memory>

namespace lrc::game {
class GameProcessFoundation;

//One process request pool009B6560/009B6960/009B6964 and the original Win32
//ReadFileEx/APC providers. Requests belong to the initiating alertable thread.
class GameProcessAsyncFiles final {
public:
    explicit GameProcessAsyncFiles(GameProcessFoundation&);
    ~GameProcessAsyncFiles();
    GameProcessAsyncFiles(const GameProcessAsyncFiles&)=delete;
    GameProcessAsyncFiles& operator=(const GameProcessAsyncFiles&)=delete;
    void Activate();
    static GameProcessAsyncFiles& Required();
    GameProcessFoundation& Foundation() noexcept;
    foundation::AsyncFileRequests& Requests();
    foundation::AsyncFileApi& FileApi();
    foundation::AsyncFileHandleApi& HandleApi();
    std::uintptr_t Open(const char* actualPath,bool direct);
    std::uint32_t Alignment(const char* actualPath);
    std::uint32_t Size(std::uintptr_t file);
    void Close(std::uintptr_t file); //007A5608, no outstanding range borrower
    std::size_t OpenHandles() const noexcept;
    void VerifyCompletedReads();

    //Contains native failed/short-read paths before their metadata dereference.
    //Destruction drains real APC completions before releasing request slots;
    //the caller must keep its buffer alive until this scope is destroyed.
    class ReadScope final {
    public:
        ~ReadScope();
        ReadScope(const ReadScope&)=delete;
        ReadScope& operator=(const ReadScope&)=delete;
    private:
        friend class GameProcessAsyncFiles;
        explicit ReadScope(GameProcessAsyncFiles&) noexcept;
        GameProcessAsyncFiles* owner_;
    };
    ReadScope BeginRead(std::uintptr_t file,std::uint32_t offset,
        std::uint32_t minimumReadableBytes);
    void Shutdown(); //after pack owners and range scopes; before Foundation
private:
    struct State;
    std::unique_ptr<State> state_;
    void EndRead() noexcept;
};
}
