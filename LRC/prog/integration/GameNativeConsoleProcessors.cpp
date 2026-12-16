#include "GameNativeConsoleProcessors.h"
#include <cstdlib>
#include <stdexcept>

namespace lrc::game {
namespace {
GameNativeConsoleProcessorBindings* activeProcessors;
const NativeGameConsoleProcessorMethods baseTable={
    reinterpret_cast<decltype(baseTable.destroy)>(&DeleteGameNativeConsoleProcessor),
    reinterpret_cast<decltype(baseTable.removed)>(&::_purecall),
    {reinterpret_cast<std::uintptr_t>(&::_purecall),reinterpret_cast<std::uintptr_t>(&::_purecall)},
    reinterpret_cast<decltype(baseTable.command)>(&::_purecall)};
}
const NativeGameConsoleProcessorMethods& GameNativeConsoleProcessorBaseTable() noexcept {return baseTable;}
const NativeGameConsoleProcessorMethods& GameNativeConsoleProcessorMethodsOf(
    const NativeGameConsoleProcessor& value) noexcept {
    return *reinterpret_cast<const NativeGameConsoleProcessorMethods*>(
        static_cast<std::uintptr_t>(value.virtualTable));
}
GameNativeConsoleProcessorBindings::GameNativeConsoleProcessorBindings(
    GameProcessFoundation& process,console::ProcessorRegistry& registry) noexcept
    :process(process),registry(registry){}
GameNativeConsoleProcessorBindings::~GameNativeConsoleProcessorBindings(){Deactivate();}
void GameNativeConsoleProcessorBindings::Activate() {
    if(activeProcessors&&activeProcessors!=this)
        throw std::logic_error("Native console processor callbacks already have an owner");
    activeProcessors=this;
}
void GameNativeConsoleProcessorBindings::Deactivate() noexcept {
    if(activeProcessors==this)activeProcessors=nullptr;
}
GameNativeConsoleProcessorBindings& GameNativeConsoleProcessorBindings::Required() {
    if(!activeProcessors)throw std::logic_error("Native console processor bindings are required");
    return *activeProcessors;
}
console::Processor* GameNativeConsoleProcessorBindings::Binding(NativeGameConsoleProcessor* record) {
    if(!record)return nullptr;
    for(auto& binding:bindings_)if(&binding.record==record)return &binding;
    bindings_.push_back({*record,record,
        [](console::Processor& binding) {
            auto* record=static_cast<NativeGameConsoleProcessor*>(binding.context);
            GameNativeConsoleProcessorMethodsOf(*record).removed(record);
        },
        [](console::Processor& binding,char* const* arguments,std::int32_t count) {
            auto* record=static_cast<NativeGameConsoleProcessor*>(binding.context);
            return GameNativeConsoleProcessorMethodsOf(*record).command(record,arguments,count);
        }});
    return &bindings_.back();
}
NativeGameConsoleProcessor* __fastcall ConstructGameNativeConsoleProcessor(
    NativeGameConsoleProcessor* record,void*,std::int32_t priority) {
    console::ConstructProcessor(*record,priority);
    record->virtualTable=static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(&baseTable));
    return record;
}
void __fastcall DestroyGameNativeConsoleProcessorBase(NativeGameConsoleProcessor* record) {
    console::DestroyProcessorBase(*record);
    record->virtualTable=static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(&baseTable));
}
void __fastcall DeleteGameNativeConsoleProcessor(NativeGameConsoleProcessor* record,void*,std::uint32_t flags) {
    DestroyGameNativeConsoleProcessorBase(record);
    if(flags&1u)GameNativeConsoleProcessorBindings::Required().process.Bridge().ReleaseAnyMemory(record);
}
void __fastcall RegisterGameNativeConsoleProcessor(NativeGameConsoleProcessor* record) {
    auto& owner=GameNativeConsoleProcessorBindings::Required();
    owner.registry.Register(owner.Binding(record));
}
std::uint32_t __fastcall RemoveAndNotifyGameNativeConsoleProcessor(NativeGameConsoleProcessor* record) {
    auto& owner=GameNativeConsoleProcessorBindings::Required();
    return owner.registry.RemoveAndNotify(owner.Binding(record));
}
}
