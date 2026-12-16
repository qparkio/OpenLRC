#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include "GameActorModuleHost.h"
#include "GameFoundationBridge.h"
#include "GameState.h"
#include "ScriptSys/NativeModuleInterface.h"
#include "LrcLog.h"
#include <cstdarg>
#include <cstdio>
#include <stdexcept>

namespace lrc::game {
namespace {
dagor::script::NativeModuleComponents components; //empty original00584F1C registry
void __fastcall CoreFree(void* p){
    auto* a=GameFoundationBridge::Required().RequiredDefaultAllocator();a->methods->release(a,p);
}
void __fastcall CoreFreeAnywhere(void* p){GameFoundationBridge::Required().ReleaseAnyMemory(p);}
void* __fastcall CoreAllocate(std::uint32_t bytes){
    auto* a=GameFoundationBridge::Required().RequiredDefaultAllocator();return a->methods->allocate(a,bytes);
}
std::uint32_t __fastcall CoreSize(void* p){
    auto* a=GameFoundationBridge::Required().RequiredDefaultAllocator();return a->methods->blockSize(a,p);
}
void* __fastcall CoreReallocate(void* p,std::uint32_t bytes){
    auto* a=GameFoundationBridge::Required().RequiredDefaultAllocator();return a->methods->reallocate(a,p,bytes);
}
void __cdecl CoreDebug(const char* format,...){
    char buffer[4096];va_list arguments;va_start(arguments,format);
    std::vsnprintf(buffer,sizeof(buffer),format?format:"",arguments);va_end(arguments);
    buffer[sizeof(buffer)-1]=0;LrcLog("[ACTOR_PDL] %s\n",buffer);
}
std::uintptr_t __fastcall Request(void*,void*,std::uint32_t type,std::uintptr_t argument){
    return dagor::script::requestModuleComponent(components,type,argument); //00584E40,RET8
}
void __fastcall Release(void*,void*,std::uint32_t type,std::uintptr_t argument){
    dagor::script::releaseModuleComponent(components,type,argument); //00584E98,RET8
}
void __fastcall Empty(void*,void*){} //two actual00453994 slots, no parameters
const std::uintptr_t interfaceMethods[]{reinterpret_cast<std::uintptr_t>(&Request),
    reinterpret_cast<std::uintptr_t>(&Release),reinterpret_cast<std::uintptr_t>(&Empty),
    reinterpret_cast<std::uintptr_t>(&Empty)}; //009DF940 has exactly four entries
dagor::script::NativeModuleInterfaceMemory AllocateInterface(void*,std::uint32_t bytes){
    auto* allocator=GameFoundationBridge::Required().RequiredManager2Allocator();
    auto* p=static_cast<unsigned char*>(allocator->methods->allocate(allocator,bytes));
    return {p,static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(p))};
}
template<class T> std::uint32_t Address(T p){return static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(p));}
}
struct GameActorModuleHost::State {
    foundation::FileSystemRegistry& files;
    dagor::script::NativeModuleInterfaceAllocator interfaceAllocator{nullptr,&AllocateInterface};
    dagor::script::NativeModuleInterfaceAllocator* currentAllocator=&interfaceAllocator;
    dagor::script::NativeModuleInterfaceState interfaceState{currentAllocator,Address(interfaceMethods)};
    explicit State(foundation::FileSystemRegistry& f):files(f){}
    static void Ensure(void* context){
        auto& owner=*static_cast<State*>(context);owner.interfaceState.ensure();
        //CORE exports the address of this pointer cell, never the interface
        //itself. The recovered allocator writes table/version to its eight bytes.
        raceDevices.get<void*, 0x26c>()=owner.interfaceState.image().storage;
    }
};
GameActorModuleHost::GameActorModuleHost(foundation::FileSystemRegistry& files):state_(std::make_unique<State>(files)){}
GameActorModuleHost::~GameActorModuleHost(){
    auto* storage=state_->interfaceState.image().storage;
    if(storage){
        if(raceDevices.get<void*, 0x26c>()==storage)raceDevices.get<void*, 0x26c>()=nullptr;
        GameFoundationBridge::Required().ReleaseAnyMemory(storage);
    }
}
dagor::script::NativeModuleMemory GameActorModuleHost::allocateImage(std::uint32_t bytes){
    auto* storage=static_cast<unsigned char*>(::VirtualAlloc(nullptr,bytes,MEM_COMMIT|MEM_RESERVE,PAGE_EXECUTE_READWRITE));
    if(!storage)throw dagor::script::NativeModuleError("Original Actor PDL executable allocation failed");
    return {storage,Address(storage),bytes};
}
void GameActorModuleHost::freeImage(dagor::script::NativeModuleMemory image){
    if(image.storage&&!::VirtualFree(image.storage,0,MEM_RELEASE))
        throw dagor::script::NativeModuleError("Original Actor PDL executable release failed");
}
std::uint32_t GameActorModuleHost::call(std::uint32_t address,const std::uint32_t* arguments,std::size_t count){
    ::FlushInstructionCache(::GetCurrentProcess(),nullptr,0);
    if(count==0)return reinterpret_cast<std::uint32_t(__cdecl*)()>(address)();
    //The installed PDL's RVA16BC and exported entry both have plain RET.
    //These are Dagor notifications, not Win32 stdcall DllMain callbacks.
    if(count==3)return reinterpret_cast<std::uint32_t(__cdecl*)(std::uint32_t,std::uint32_t,std::uint32_t)>(address)(
        arguments[0],arguments[1],arguments[2]);
    throw dagor::script::NativeModuleError("Actor PDL notification has an unexpected native argument count");
}
std::unique_ptr<dagor::script::NativeModuleInput> GameActorModuleHost::openDependency(const char* name){
    return std::make_unique<dagor::script::NativeModuleFileInput>(state_->files,name);
}
dagor::script::NativeModuleCore GameActorModuleHost::Core()const noexcept{
    return {Address(&CoreFree),Address(&CoreFreeAnywhere),Address(&CoreAllocate),Address(&CoreSize),
        Address(&CoreReallocate),Address(&CoreDebug),Address(&raceDevices.get<void*, 0x26c>())};
}
dagor::script::NativeModuleInterfaceInitializer GameActorModuleHost::Initializer()noexcept{return {state_.get(),&State::Ensure};}
}
