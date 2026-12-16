#pragma once
#include "GameProcessFoundation.h"
#include <list>

namespace lrc::game {
//The existing Engine ModuleRecord is already the documented four-word native
//record. Callback bindings below borrow that same record and the sole registry.
using NativeGameModule = foundation::ModuleRecord;
struct NativeGameModuleBaseMethods {
    void (__thiscall* destroy)(NativeGameModule*,std::uint32_t);
    std::uintptr_t abstract04[4];
};
struct NativeGameModuleMethods {
    void (__thiscall* destroy)(NativeGameModule*,std::uint32_t);
    void (__thiscall* forceShutdown)(NativeGameModule*);
    void (__thiscall* initializeMasked)(NativeGameModule*,std::uint32_t);
    void (__thiscall* shutdownMasked)(NativeGameModule*,std::uint32_t);
    const char* (__thiscall* name)(NativeGameModule*);
    void (__thiscall* initialize)(NativeGameModule*);
    void (__thiscall* shutdown)(NativeGameModule*);
};
const NativeGameModuleBaseMethods& GameNativeModuleBaseTable() noexcept; //00a0fc80, five slots
const NativeGameModuleMethods& GameNativeMaskedModuleTable() noexcept; //00a0fc94, seven slots
const NativeGameModuleMethods& GameNativeModuleMethodsOf(const NativeGameModule&) noexcept;
std::uint32_t GameNativeModuleTableWord(const void*) noexcept;

//Stable callbacks adapt native method tables to existing ModuleRegistry.
//The list owns callback identities only; records and lifecycle state are shared.
class GameNativeModuleBindings final {
public:
    explicit GameNativeModuleBindings(GameProcessFoundation&) noexcept;
    ~GameNativeModuleBindings();
    void Activate();
    void Deactivate() noexcept;
    static GameNativeModuleBindings& Required();
    foundation::InitializationModule* Binding(NativeGameModule*);
    GameProcessFoundation& process;
private:
    std::list<foundation::InitializationModule> bindings_;
};
NativeGameModule* __fastcall ConstructGameNativeModuleBase(NativeGameModule*,void*,std::int32_t); //007a324c,RET04
NativeGameModule* __fastcall ConstructGameNativeMaskedModule(NativeGameModule*,void*,
    std::uint32_t,std::int32_t); //007a3224,RET08
void __fastcall DestroyGameNativeModuleBase(NativeGameModule*); //007a2ca4,RET0
void __fastcall DeleteGameNativeModule(NativeGameModule*,void*,std::uint32_t); //007a2c84,RET04
void __fastcall ForceShutdownGameNativeModule(NativeGameModule*); //007a3260,RET0
void __fastcall InitializeGameNativeModule(NativeGameModule*,void*,std::uint32_t); //007a3274,RET04
void __fastcall ShutdownGameNativeModule(NativeGameModule*,void*,std::uint32_t); //007a32c0,RET04
void __fastcall RegisterGameNativeModule(NativeGameModule*); //007a2cac,RET0
void __fastcall RemoveGameNativeModule(NativeGameModule*); //007a2f64,RET0
}
static_assert(sizeof(lrc::game::NativeGameModule)==0x10);
static_assert(offsetof(lrc::game::NativeGameModule,priority)==4);
static_assert(offsetof(lrc::game::NativeGameModule,mask)==8);
static_assert(offsetof(lrc::game::NativeGameModule,state)==12);
static_assert(sizeof(lrc::game::NativeGameModuleBaseMethods)==0x14);
static_assert(sizeof(lrc::game::NativeGameModuleMethods)==0x1c);
