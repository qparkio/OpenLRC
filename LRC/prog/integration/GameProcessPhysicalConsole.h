#pragma once
#include "GameNativeConsoleProcessors.h"
#include "core/ConsoleLifecycle.h"
#include <memory>

namespace lrc::game {
class GameProcessPhysics;
class GameProcessPhysicalControls;

//Exact009c9820 layout: collection is+08, the zero-result query is+0c.
//The argument identities of the unused query remain unresolved; it reads
//neither argument and returns zero with native RET08.
struct NativePhysicalConsoleProcessorMethods {
    void (__thiscall* destroy)(NativeGameConsoleProcessor*,std::uint32_t); //0048f184
    void (__thiscall* removed)(NativeGameConsoleProcessor*); //00453994,literalRET0
    void (__thiscall* collect)(NativeGameConsoleProcessor*,console::ConsoleStringArray*); //00496284,RET04
    std::uint32_t (__thiscall* query)(NativeGameConsoleProcessor*,const void*,const void*); //0049627c,RET08
    std::uint32_t (__thiscall* command)(NativeGameConsoleProcessor*,char* const*,std::int32_t); //00498994,RET08
};
const NativePhysicalConsoleProcessorMethods& PhysicalConsoleProcessorMethods() noexcept;

//Finite genuine process composition of processor00931748. The caller supplies
//the SAME GameNativeConsoleProcessorBindings/ProcessorRegistry as other console
//processors; this owner does not create another global registry or display.
//The currently composed physics operations use the sole World/currentVehicle
//state. A matched unavailable effect/renderer/AI operation raises its explicit
//owner boundary instead of consuming a fictitiously successful command.
class GameProcessPhysicalConsole final {
public:
    GameProcessPhysicalConsole(GameProcessFoundation&,GameProcessPhysics&,
        GameProcessPhysicalControls&,GameNativeConsoleProcessorBindings&);
    ~GameProcessPhysicalConsole();
    GameProcessPhysicalConsole(const GameProcessPhysicalConsole&)=delete;
    GameProcessPhysicalConsole& operator=(const GameProcessPhysicalConsole&)=delete;
    void Activate(); //requires the supplied canonical bindings to be active
    void Register(); //real0067df00,priority1000; duplicate identity is removed
    void Shutdown(); //before console bindings/registry, controls, physics and foundation
    static GameProcessPhysicalConsole& Required();
    NativeGameConsoleProcessor& Processor() noexcept;
    bool Registered() const noexcept;
    void CollectCommands(console::ConsoleStringArray&); //appends17 native String records
    std::uint32_t Dispatch(char* const*,std::int32_t); //bounded00498994,exact native guards
private:
    struct State;
    std::unique_ptr<State> state_;
};
}
static_assert(sizeof(lrc::game::NativePhysicalConsoleProcessorMethods)==0x14);
static_assert(offsetof(lrc::game::NativePhysicalConsoleProcessorMethods,collect)==0x08);
static_assert(offsetof(lrc::game::NativePhysicalConsoleProcessorMethods,query)==0x0c);
static_assert(offsetof(lrc::game::NativePhysicalConsoleProcessorMethods,command)==0x10);
