#include "GameProcessAsyncFiles.h"
#include "GameProcessFoundation.h"
#include "recovery/foundation.h"
#include <algorithm>
#include <string>
#include <vector>
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <Windows.h>

namespace lrc::game {
namespace {
GameProcessAsyncFiles* processOwner=nullptr;
}
struct GameProcessAsyncFiles::State final : foundation::AsyncFileApi {
    GameProcessFoundation& foundation;
    foundation::AsyncFileRequests requests{};
    foundation::Win32AsyncFileApi files;
    foundation::Win32AsyncFileHandleApi handles;
    std::vector<std::uintptr_t> opened;
    std::uint32_t thread=0,started=0,minimum=0,rangeOffset=0;
    std::uintptr_t rangeFile=0;
    bool active=false,shutdown=false,range=false;
    explicit State(GameProcessFoundation& f):foundation(f) {}
    void CheckThread() const {
        if(!active||shutdown)throw foundation::StreamError("Process async files are not active");
        if(thread!=::GetCurrentThreadId())
            throw foundation::StreamError("Process async request pool must stay on its initiating APC thread");
    }
    bool Owns(std::uintptr_t file) const {
        return std::find(opened.begin(),opened.end(),file)!=opened.end();
    }
    std::uint32_t RequestIndex(foundation::AsyncFileRequest& request) {
        for(std::uint32_t at=0;at<requests.entries.size();++at)
            if(&requests.entries[at]==&request)return at;
        throw foundation::StreamError("Async request does not belong to the process pool");
    }
    bool Read(std::uintptr_t file,void* buffer,std::uint32_t bytes,
        foundation::AsyncFileRequest& request) override {
        CheckThread();
        if(!range||file!=rangeFile||request.offset!=rangeOffset||bytes<minimum||!Owns(file))
            throw foundation::StreamError("Async read does not match its bounded process range");
        const auto index=RequestIndex(request);
        const auto result=files.Read(file,buffer,bytes,request);
        if(result)started|=std::uint32_t{1}<<index;
        //Native treats a false ReadFileEx with GetLastError()==0 as pending.
        //There is no pending APC in that case. Preserve real failures explicitly.
        else if(!files.LastError())::SetLastError(ERROR_GEN_FAILURE);
        return result;
    }
    std::uint32_t LastError() override {return files.LastError();}
    std::uintptr_t CreatePollEvent() override {CheckThread();return files.CreatePollEvent();}
    std::uint32_t PollEvent(std::uintptr_t event) override {
        CheckThread();const auto result=files.PollEvent(event);Verify();return result;
    }
    void Verify() const {
        CheckThread();
        for(std::uint32_t index=0;index<requests.entries.size();++index){
            if(!(started&(std::uint32_t{1}<<index)))continue;
            const auto& request=requests.entries[index];
            if(request.completed&&(request.error||request.transferred<minimum)){
                const auto message="Original async texture read failed or ended before its payload: error="+
                    std::to_string(request.error)+" bytes="+std::to_string(request.transferred)+
                    " required="+std::to_string(minimum);
                throw foundation::StreamError(message.c_str());
            }
        }
    }
    void Drain() noexcept {
        //No diagnostic/loading callback may throw while an OS request still
        //borrows the caller's buffer. SleepEx delivers its genuine completion.
        for(std::uint32_t index=0;index<requests.entries.size();++index){
            const auto bit=std::uint32_t{1}<<index;
            if(started&bit)while(!requests.entries[index].completed)::SleepEx(1,TRUE);
            if(requests.used&bit)foundation::ReleaseAsyncFileRequest(requests,index);
        }
        started=0;range=false;rangeFile=0;minimum=rangeOffset=0;
    }
};
GameProcessAsyncFiles::GameProcessAsyncFiles(GameProcessFoundation& foundation)
    :state_(std::make_unique<State>(foundation)) {}
GameProcessAsyncFiles::~GameProcessAsyncFiles() {
    try{Shutdown();}catch(...){
        if(processOwner==this)processOwner=nullptr;
        (void)state_.release(); //retain a real OS borrower; retire the C++ locator
    }
}
void GameProcessAsyncFiles::Activate() {
    auto& state=*state_;
    if(state.shutdown)throw foundation::StreamError("Cannot reactivate shut-down process async files");
    if(processOwner&&processOwner!=this)
        throw foundation::StreamError("A process async request pool is already active");
    if(state.active){state.CheckThread();return;}
    state.thread=::GetCurrentThreadId();state.active=true;processOwner=this;
}
GameProcessAsyncFiles& GameProcessAsyncFiles::Required() {
    if(!processOwner)throw foundation::StreamError("Missing canonical process async file owner");
    processOwner->state_->CheckThread();return *processOwner;
}
GameProcessFoundation& GameProcessAsyncFiles::Foundation() noexcept{return state_->foundation;}
foundation::AsyncFileRequests& GameProcessAsyncFiles::Requests(){state_->CheckThread();return state_->requests;}
foundation::AsyncFileApi& GameProcessAsyncFiles::FileApi(){state_->CheckThread();return *state_;}
foundation::AsyncFileHandleApi& GameProcessAsyncFiles::HandleApi(){state_->CheckThread();return state_->handles;}
std::uintptr_t GameProcessAsyncFiles::Open(const char* path,bool direct) {
    auto& state=*state_;state.CheckThread();
    if(state.range)throw foundation::StreamError("Cannot open an async file during a borrowed range");
    const auto file=foundation::OpenAsyncFile(state.handles,path,direct?1:0);
    if(file){try{state.opened.push_back(file);}catch(...){state.handles.Close(file);throw;}}
    return file;
}
std::uint32_t GameProcessAsyncFiles::Alignment(const char* path) {
    state_->CheckThread();return foundation::GetAsyncFileAlignment(state_->handles,path);
}
std::uint32_t GameProcessAsyncFiles::Size(std::uintptr_t file) {
    auto& state=*state_;state.CheckThread();
    if(!state.Owns(file))throw foundation::StreamError("Async size requires a process-owned handle");
    return state.handles.Size(file);
}
void GameProcessAsyncFiles::Close(std::uintptr_t file) {
    auto& state=*state_;state.CheckThread();
    if(state.range||state.requests.used)
        throw foundation::StreamError("Cannot close an async handle while a real request owns its buffer");
    auto found=std::find(state.opened.begin(),state.opened.end(),file);
    if(file&&found==state.opened.end())throw foundation::StreamError("Cannot close another owner's async handle");
    foundation::CloseAsyncFile(state.requests,state.handles,file);
    if(found!=state.opened.end())state.opened.erase(found);
}
std::size_t GameProcessAsyncFiles::OpenHandles()const noexcept{return state_->opened.size();}
void GameProcessAsyncFiles::VerifyCompletedReads(){state_->Verify();}
GameProcessAsyncFiles::ReadScope::ReadScope(GameProcessAsyncFiles& owner)noexcept:owner_(&owner){}
GameProcessAsyncFiles::ReadScope::~ReadScope(){owner_->EndRead();}
GameProcessAsyncFiles::ReadScope GameProcessAsyncFiles::BeginRead(std::uintptr_t file,
    std::uint32_t offset,std::uint32_t minimum) {
    auto& state=*state_;state.CheckThread();
    if(state.range||state.requests.used)
        throw foundation::StreamError("Process async range cannot overlap another request or range");
    if(!state.Owns(file)||!minimum)throw foundation::StreamError("Invalid process async payload range");
    state.range=true;state.rangeFile=file;state.rangeOffset=offset;state.minimum=minimum;state.started=0;
    return ReadScope(*this);
}
void GameProcessAsyncFiles::EndRead()noexcept{state_->Drain();}
void GameProcessAsyncFiles::Shutdown() {
    auto& state=*state_;if(state.shutdown)return;
    if(!state.active){state.shutdown=true;return;}
    state.CheckThread();
    if(state.range||state.requests.used||!state.opened.empty())
        throw foundation::StreamError("Process async files still have a pack handle or pending range borrower");
    if(state.requests.pollEvent){state.handles.Close(state.requests.pollEvent);state.requests.pollEvent=0;}
    state.active=false;state.shutdown=true;
    if(processOwner==this)processOwner=nullptr;
}
}
