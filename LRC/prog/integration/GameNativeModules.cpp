#include "GameNativeModules.h"
#include <cstdlib>
#include <stdexcept>

namespace lrc::game {
namespace {
GameNativeModuleBindings* activeBindings;
void __fastcall pureModuleVoid(NativeGameModule*) {::_purecall();}
void __fastcall pureModuleWord(NativeGameModule*,void*,std::uint32_t) {::_purecall();}
const char* __fastcall pureModuleName(NativeGameModule*) {::_purecall();return nullptr;}
const NativeGameModuleBaseMethods baseTable={
    reinterpret_cast<decltype(baseTable.destroy)>(&DeleteGameNativeModule),
    {reinterpret_cast<std::uintptr_t>(&::_purecall),reinterpret_cast<std::uintptr_t>(&::_purecall),
     reinterpret_cast<std::uintptr_t>(&::_purecall),reinterpret_cast<std::uintptr_t>(&::_purecall)}};
const NativeGameModuleMethods maskedTable={
    reinterpret_cast<decltype(maskedTable.destroy)>(&DeleteGameNativeModule),
    reinterpret_cast<decltype(maskedTable.forceShutdown)>(&ForceShutdownGameNativeModule),
    reinterpret_cast<decltype(maskedTable.initializeMasked)>(&InitializeGameNativeModule),
    reinterpret_cast<decltype(maskedTable.shutdownMasked)>(&ShutdownGameNativeModule),
    reinterpret_cast<decltype(maskedTable.name)>(&pureModuleName),
    reinterpret_cast<decltype(maskedTable.initialize)>(&pureModuleVoid),
    reinterpret_cast<decltype(maskedTable.shutdown)>(&pureModuleVoid)};
}
const NativeGameModuleBaseMethods& GameNativeModuleBaseTable() noexcept {return baseTable;}
const NativeGameModuleMethods& GameNativeMaskedModuleTable() noexcept {return maskedTable;}
const NativeGameModuleMethods& GameNativeModuleMethodsOf(const NativeGameModule& value) noexcept {
    return *reinterpret_cast<const NativeGameModuleMethods*>(static_cast<std::uintptr_t>(value.virtualTable));
}
std::uint32_t GameNativeModuleTableWord(const void* table) noexcept {
    return static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(table));
}
GameNativeModuleBindings::GameNativeModuleBindings(GameProcessFoundation& process) noexcept:process(process) {}
GameNativeModuleBindings::~GameNativeModuleBindings() {Deactivate();}
void GameNativeModuleBindings::Activate() {
    if(activeBindings&&activeBindings!=this) throw std::logic_error("Native module callbacks already have a process owner");
    activeBindings=this;
}
void GameNativeModuleBindings::Deactivate() noexcept {if(activeBindings==this) activeBindings=nullptr;}
GameNativeModuleBindings& GameNativeModuleBindings::Required() {
    if(!activeBindings) throw std::logic_error("Native module callback bindings are required");
    return *activeBindings;
}
foundation::InitializationModule* GameNativeModuleBindings::Binding(NativeGameModule* record) {
    if(!record) return nullptr; //The original Register7a2cac skips a null record.
    for(auto& binding:bindings_) if(&binding.record==record) return &binding;
    bindings_.push_back({*record,record,
        [](foundation::InitializationModule& m) {
            auto* record=static_cast<NativeGameModule*>(m.context);
            return GameNativeModuleMethodsOf(*record).name(record);
        },
        [](foundation::InitializationModule& m) {
            auto* record=static_cast<NativeGameModule*>(m.context);
            GameNativeModuleMethodsOf(*record).initialize(record);
        },
        [](foundation::InitializationModule& m) {
            auto* record=static_cast<NativeGameModule*>(m.context);
            GameNativeModuleMethodsOf(*record).shutdown(record);
        },
        [](foundation::InitializationModule& m,std::uint32_t flags) {
            auto* record=static_cast<NativeGameModule*>(m.context);
            GameNativeModuleMethodsOf(*record).initializeMasked(record,flags);
        },
        [](foundation::InitializationModule& m,std::uint32_t flags) {
            auto* record=static_cast<NativeGameModule*>(m.context);
            GameNativeModuleMethodsOf(*record).shutdownMasked(record,flags);
        }});
    return &bindings_.back();
}
NativeGameModule* __fastcall ConstructGameNativeModuleBase(NativeGameModule* record,void*,std::int32_t priority) {
    foundation::ConstructModuleBase(*record,priority);
    record->virtualTable=GameNativeModuleTableWord(&baseTable);
    return record;
}
NativeGameModule* __fastcall ConstructGameNativeMaskedModule(NativeGameModule* record,void*,
    std::uint32_t mask,std::int32_t priority) {
    foundation::ConstructMaskedModule(*record,mask,priority);
    record->virtualTable=GameNativeModuleTableWord(&maskedTable);
    return record;
}
void __fastcall DestroyGameNativeModuleBase(NativeGameModule* record) {
    foundation::DestroyModuleBase(*record);
    record->virtualTable=GameNativeModuleTableWord(&baseTable);
}
void __fastcall DeleteGameNativeModule(NativeGameModule* record,void*,std::uint32_t flags) {
    DestroyGameNativeModuleBase(record);
    if(flags&1u) GameNativeModuleBindings::Required().process.Bridge().ReleaseAnyMemory(record);
}
void __fastcall ForceShutdownGameNativeModule(NativeGameModule* record) {
    foundation::ForceShutdownModule(*GameNativeModuleBindings::Required().Binding(record));
}
void __fastcall InitializeGameNativeModule(NativeGameModule* record,void*,std::uint32_t mask) {
    foundation::InitializeMaskedModule(*GameNativeModuleBindings::Required().Binding(record),mask);
}
void __fastcall ShutdownGameNativeModule(NativeGameModule* record,void*,std::uint32_t mask) {
    foundation::ShutdownMaskedModule(*GameNativeModuleBindings::Required().Binding(record),mask);
}
void __fastcall RegisterGameNativeModule(NativeGameModule* record) {
    auto& owner=GameNativeModuleBindings::Required();
    owner.process.Modules().Register(owner.Binding(record));
}
void __fastcall RemoveGameNativeModule(NativeGameModule* record) {
    auto& owner=GameNativeModuleBindings::Required();
    owner.process.Modules().Remove(owner.Binding(record));
}
}
