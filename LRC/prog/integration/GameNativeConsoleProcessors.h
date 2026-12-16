#pragma once
#include "GameProcessFoundation.h"
#include "core/ConsoleRegistry.h"
#include <list>

namespace lrc::game {
// ProcessorRecord is the documented native eight-byte record. The separate
// Processor callback identity adapts that record to the sole console registry.
using NativeGameConsoleProcessor=console::ProcessorRecord;
struct NativeGameConsoleProcessorMethods {
    void (__thiscall* destroy)(NativeGameConsoleProcessor*,std::uint32_t);
    void (__thiscall* removed)(NativeGameConsoleProcessor*);
    std::uintptr_t abstract08[2];
    std::uint32_t (__thiscall* command)(NativeGameConsoleProcessor*,char* const*,std::int32_t);
};
const NativeGameConsoleProcessorMethods& GameNativeConsoleProcessorBaseTable() noexcept;
const NativeGameConsoleProcessorMethods& GameNativeConsoleProcessorMethodsOf(
    const NativeGameConsoleProcessor&) noexcept;
class GameNativeConsoleProcessorBindings final {
public:
    GameNativeConsoleProcessorBindings(GameProcessFoundation&,console::ProcessorRegistry&) noexcept;
    ~GameNativeConsoleProcessorBindings();
    void Activate();
    void Deactivate() noexcept;
    static GameNativeConsoleProcessorBindings& Required();
    console::Processor* Binding(NativeGameConsoleProcessor*);
    GameProcessFoundation& process;
    console::ProcessorRegistry& registry;
private:
    std::list<console::Processor> bindings_;
};
NativeGameConsoleProcessor* __fastcall ConstructGameNativeConsoleProcessor(
    NativeGameConsoleProcessor*,void*,std::int32_t); //0067ce70,RET04
void __fastcall DestroyGameNativeConsoleProcessorBase(NativeGameConsoleProcessor*); //0067b220
void __fastcall DeleteGameNativeConsoleProcessor(NativeGameConsoleProcessor*,void*,std::uint32_t); //0067b228,RET04
void __fastcall RegisterGameNativeConsoleProcessor(NativeGameConsoleProcessor*); //0067df00
std::uint32_t __fastcall RemoveAndNotifyGameNativeConsoleProcessor(NativeGameConsoleProcessor*); //0067cde8
}
static_assert(sizeof(lrc::game::NativeGameConsoleProcessor)==8);
static_assert(sizeof(lrc::game::NativeGameConsoleProcessorMethods)==0x14);
static_assert(offsetof(lrc::game::NativeGameConsoleProcessorMethods,command)==0x10);
