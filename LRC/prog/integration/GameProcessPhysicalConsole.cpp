#include "GameProcessPhysicalConsole.h"
#include "GameProcessPhysics.h"
#include "GameProcessPhysicalControls.h"
#include "game/GameCarPlayer.h"
#include "game/GameVehiclePhysicalRuntime.h"
#include "game/GameVehicleObjectSounds.h"
#include "game/GameVehicleSceneServices.h"
#include "game/GameVehicleFactory.h"
#include "GameEditorEnvironmentCameraBodies.h"
#include "game/ScoreReplayServices.h"
#include "core/ConsoleValues.h"
#include "LrcLog.h"
#include <algorithm>
#include <cstring>
#include <limits>
#include <stdexcept>

namespace lrc::game {
namespace {
GameProcessPhysicalConsole* activePhysicalConsole;
const char* const commandNames[]={
    "brakecar","headlights","sidelights","tile","ph","cubtex","tdv","expl","kill",
    "dpr","l2d","breakwin","timescale","vehdebug","ai_enable","transport","tuner"};

[[noreturn]] void unavailable(const char* dependency) {throw std::logic_error(dependency);}
GameProcessPhysicalConsole& ownerFor(NativeGameConsoleProcessor* record) {
    auto& owner=GameProcessPhysicalConsole::Required();
    if(record!=&owner.Processor()) unavailable("Physical console callback does not reference canonical00931748");
    return owner;
}
void __fastcall deleteProcessor(NativeGameConsoleProcessor* record,void*,std::uint32_t flags) {
    //The original process processor is a static eight-byte CRT object. Flag1
    //is the scalar-delete branch for heap-created copies, not this host-owned
    //record. No heap-created physical-console variant is published here.
    if(flags&1u) unavailable("Physical console00931748 is process storage, not a heap-created processor");
    ownerFor(record).Shutdown();
}
void __fastcall removedProcessor(NativeGameConsoleProcessor*) noexcept {} //00453994 is literalRET0
void __fastcall collectProcessor(NativeGameConsoleProcessor* record,void*,console::ConsoleStringArray* output) {
    if(!output) throw std::invalid_argument("Native console collector requires a Tab<String> destination");
    ownerFor(record).CollectCommands(*output);
}
std::uint32_t __fastcall queryProcessor(NativeGameConsoleProcessor*,void*,const void*,const void*) noexcept {
    return 0; //complete0049627c: XOR EAX,EAX;RET08
}
std::uint32_t __fastcall commandProcessor(NativeGameConsoleProcessor* record,void*,
    char* const* arguments,std::int32_t count) {return ownerFor(record).Dispatch(arguments,count);}
const NativePhysicalConsoleProcessorMethods methods={
    reinterpret_cast<decltype(methods.destroy)>(&deleteProcessor),
    reinterpret_cast<decltype(methods.removed)>(&removedProcessor),
    reinterpret_cast<decltype(methods.collect)>(&collectProcessor),
    reinterpret_cast<decltype(methods.query)>(&queryProcessor),
    reinterpret_cast<decltype(methods.command)>(&commandProcessor)};

struct TemporaryCommand {
    console::ConsoleStoredString value;
    TemporaryCommand(foundation::ContainerAllocator* captured,const char* text):value{{},captured} {
        const auto bytes=static_cast<std::uint32_t>(std::strlen(text)+1);
        auto* data=static_cast<unsigned char*>(captured->reallocate(captured->context,nullptr,bytes));
        const auto capacity=captured->getSize(captured->context,data);
        if(!data) return; //native String remains its empty constructed value
        value.bytes={static_cast<std::int32_t>(capacity),static_cast<std::int32_t>(bytes),data};
        std::memcpy(data,text,bytes);
    }
    ~TemporaryCommand() {if(value.bytes.data) value.allocator->release(value.allocator->context,value.bytes.data);}
};
void appendCommand(GameProcessFoundation& process,console::ConsoleStringArray& output,
    const console::ConsoleStoredString& source) {
    auto& storage=output.strings;
    auto index=storage.count;
    if(storage.count+1>storage.capacity) {
        const auto requested=static_cast<std::uint32_t>((std::max)(storage.count+1,storage.capacity+8))*16u;
        auto& allocator=*output.allocator;
        auto* previous=storage.data;
        auto* native=process.Bridge().NativeAllocatorForBackend(allocator);
        if(!native) unavailable("Physical console String table requires a real captured native allocator+1c");
        const bool retained=native->methods->hasCapacity(native,previous,requested)!=0;
        const auto usable=allocator.getSize(allocator.context,previous);
        if(retained) {
            //Native +1c is a boolean capacity query. It retains the old data
            //address; the disassembler's byte return is not a replacement
            //allocation pointer. This is the same canonical allocator
            //contract used by the physical object/control owners.
            storage.data=previous;
            storage.capacity=static_cast<std::int32_t>(usable>>4);
            ++storage.count;
        } else {
            index=foundation::InsertRecords(storage,allocator,storage.count,1,16,nullptr,8);
            if(index<0) return;
        }
    } else ++storage.count;
    auto& destination=reinterpret_cast<console::ConsoleStoredString*>(storage.data)[index];
    destination={{},source.allocator};
    if(!source.bytes.count) return;
    auto& allocator=*destination.allocator;
    auto* data=static_cast<unsigned char*>(allocator.allocate(allocator.context,source.bytes.count));
    const auto capacity=allocator.getSize(allocator.context,data);
    if(!data) return;
    destination.bytes={static_cast<std::int32_t>(capacity),source.bytes.count,data};
    std::memcpy(data,source.bytes.data,source.bytes.count);
}
const char* argument(char* const* arguments,std::int32_t index) {
    if(!arguments || !arguments[index]) throw std::invalid_argument("Native physical console requires readable argument strings");
    return arguments[index];
}
void toggleOrParse(std::uint8_t& value,char* const* arguments,std::int32_t count) {
    value=count<3 ? value==0 : console::ParseBoolean(argument(arguments,2));
}
float kickCoordinate(float value,std::int32_t divisor) {
    float result;
    __asm {
        fild divisor
        fld value
        fdiv st(0),st(1)
        fstp result
        fstp st(0)
    }
    return result;
}
void kickFirstBody(GameVehiclePhysicsWorld& world,char* const* arguments,std::int32_t count) {
    //00498e07..00498ef5 moves body point positions (+20), not velocity.
    NativeScoreVector kick{0,10,0}; //008faed4=0,008faefc=10
    if(count>=5) {
        kick.x=static_cast<float>(console::ParseReal(argument(arguments,2)));
        kick.y=static_cast<float>(console::ParseReal(argument(arguments,3)));
        kick.z=static_cast<float>(console::ParseReal(argument(arguments,4)));
    } else if(count>=3) kick.y=static_cast<float>(console::ParseReal(argument(arguments,2)));
    const auto wrapped=static_cast<std::uint32_t>(world.state.substepCount)*100u;
    std::int32_t divisor;std::memcpy(&divisor,&wrapped,4); //native32-bit multiply wraps
    kick={kickCoordinate(kick.x,divisor),kickCoordinate(kick.y,divisor),kickCoordinate(kick.z,divisor)};
    auto& registered=world.state.vehicles93130c;
    if(!registered.count) return;
    auto* vehicle=registered.entries[0];
    if(!vehicle || vehicle->bodyCount<=0) return;
    if(!vehicle->bodies) unavailable("Physical console ph kick requires actual native body storage001c4");
    for(std::int32_t at=0;at<vehicle->bodyCount;++at) {
        auto& point=vehicle->bodies[at].position;
        point.x+=kick.x;point.y+=kick.y;point.z+=kick.z;
    }
}
void requireNoOtherPlayerVehicle(const char* dependency) {
    //Both original kick_ai and tp skip null entries, the local player and
    //players without a real physical car. Preserve those genuine guards;
    //do not manufacture a successful live AI-car operation.
    for(std::int32_t at=0;at<lrc_score_players::getActivePlayerCount();++at) {
        auto* player=lrc_score_players::getActivePlayer(at);
        if(!player || player==lrc_score_players::getLocalPlayer()) continue;
        if(PhysicalPlayerVehicle(player)) unavailable(dependency);
    }
}
}

struct GameProcessPhysicalConsole::State {
    GameProcessPhysicalConsole& owner;
    GameProcessFoundation& foundation;
    GameProcessPhysics& physics;
    GameProcessPhysicalControls& controls;
    GameNativeConsoleProcessorBindings& bindings;
    NativeGameConsoleProcessor processor{};
    bool active=false,registered=false,exitRegistered=false;
    State(GameProcessPhysicalConsole& owner,GameProcessFoundation& foundation,GameProcessPhysics& physics,
        GameProcessPhysicalControls& controls,GameNativeConsoleProcessorBindings& bindings)
        :owner(owner),foundation(foundation),physics(physics),controls(controls),bindings(bindings) {
        if(&bindings.process!=&foundation) unavailable("Physical console must borrow the same process foundation as console bindings");
        ConstructGameNativeConsoleProcessor(&processor,nullptr,1000); //CRT004a97c4
        processor.virtualTable=static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(&methods));
    }
    void Shutdown() {
        if(registered) {
            bindings.registry.RemoveAndNotify(bindings.Binding(&processor));
            registered=false;
        }
        if(activePhysicalConsole==&owner) activePhysicalConsole=nullptr;
        if(active) {
            DestroyGameNativeConsoleProcessorBase(&processor); //0048f184,static flag0
            active=false;
            LrcLog("[PHYSICAL_CONSOLE] Removed canonical00931748 processor; no scene/HUD publication\n");
        }
    }
};
GameProcessPhysicalConsole::GameProcessPhysicalConsole(GameProcessFoundation& foundation,
    GameProcessPhysics& physics,GameProcessPhysicalControls& controls,GameNativeConsoleProcessorBindings& bindings)
    :state_(std::make_unique<State>(*this,foundation,physics,controls,bindings)) {}
GameProcessPhysicalConsole::~GameProcessPhysicalConsole() {Shutdown();}
void GameProcessPhysicalConsole::Activate() {
    auto& state=*state_;
    if(state.active) return;
    if(activePhysicalConsole && activePhysicalConsole!=this) unavailable("Canonical physical console00931748 already has a process owner");
    if(&GameNativeConsoleProcessorBindings::Required()!=&state.bindings ||
       &GameProcessPhysics::Required()!=&state.physics ||
       &GameProcessPhysicalControls::Required()!=&state.controls)
        unavailable("Physical console requires the canonical console/physics/control process owners");
    if(!state.exitRegistered) {
        const auto exits=state.foundation.Exits();
        exits.add(exits.context,[](void* context){static_cast<State*>(context)->Shutdown();},&state);
        state.exitRegistered=true;
    }
    state.processor.virtualTable=static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(&methods));
    state.active=true;activePhysicalConsole=this;
    LrcLog("[PHYSICAL_CONSOLE] Activated native8-byte00931748 priority1000; sole registry=%p\n",&state.bindings.registry);
}
void GameProcessPhysicalConsole::Register() {
    auto& state=*state_;
    if(!state.active || &GameNativeConsoleProcessorBindings::Required()!=&state.bindings)
        unavailable("Physical console registration requires its active real console bindings");
    RegisterGameNativeConsoleProcessor(&state.processor); //0067df00,actual sorted sole registry
    state.registered=true;
}
void GameProcessPhysicalConsole::Shutdown() {state_->Shutdown();}
GameProcessPhysicalConsole& GameProcessPhysicalConsole::Required() {
    if(!activePhysicalConsole) unavailable("Canonical physical console00931748 is not active");
    return *activePhysicalConsole;
}
NativeGameConsoleProcessor& GameProcessPhysicalConsole::Processor() noexcept {return state_->processor;}
bool GameProcessPhysicalConsole::Registered() const noexcept {return state_->registered;}
void GameProcessPhysicalConsole::CollectCommands(console::ConsoleStringArray& output) {
    if(!state_->active) unavailable("Physical console command collection requires its process owner");
    if(!output.allocator || output.strings.count<0 || output.strings.capacity<output.strings.count ||
       (output.strings.capacity && !output.strings.data) ||
       output.strings.capacity>(std::numeric_limits<std::int32_t>::max)()/16-8)
        throw std::invalid_argument("Native physical console collector requires valid captured Tab<String> storage");
    for(const auto* name:commandNames) {
        TemporaryCommand temporary(state_->foundation.StringBackendCell(),name); //capture009b6a34 per String
        appendCommand(state_->foundation,output,temporary.value);
    }
}
std::uint32_t GameProcessPhysicalConsole::Dispatch(char* const* arguments,std::int32_t count) {
    if(!state_->active) unavailable("Physical console dispatch requires its process owner");
    if(count<=0) return 0; //004989c6,argument array is not read
    const auto* name=argument(arguments,0);
    auto* current=state_->controls.CurrentVehicle(); //one00931818 cell
    auto& world=state_->physics.World();
    if(!std::strcmp(name,"brakecar")) {
        if(current) {
            //004989f5..00498a83 constants0 compare equal, so the wake branch
            //is skipped. The native inlined body stores all nine values0.
            current->resetValue=0;
            for(auto& rate:current->resetRates) rate=0;
        }
        return 1;
    }
    if(!std::strcmp(name,"headlights") || !std::strcmp(name,"sidelights")) {
        if(count<2 || !current) return 1;
        auto* sink=current->resetEventSink; //same native slot+77c in both branches
        if(!sink || !sink->methods || !sink->methods->emit)
            unavailable("Physical console lights require genuine vehicle event sink+77c/slot1c");
        auto& flag=current->unknown780[0]; //native headlight state at+780
        flag=flag==0;
        sink->methods->emit(sink,2,flag); //both original branches use event2
        return 1;
    }
    if(!std::strcmp(name,"reloadtrash"))
        unavailable("Physical console reloadtrash requires genuine attached-trash00466ab8 configuration/vehicle+790 owner");
    if(!std::strcmp(name,"reloadsparks"))
        unavailable("Physical console reloadsparks requires genuine sparks00419c80 owner");
    if(!std::strcmp(name,"reloadexplodefx"))
        unavailable("Physical console reloadexplodefx requires genuine explosion-effects00417328 owner");
    if(!std::strcmp(name,"ph") && count>=2) {
        const auto* operation=argument(arguments,1);
        if (!std::strcmp(operation, "d")) {
            toggleOrParse(GameVehiclePhysicalRuntime::Required().state.debugGeometry, arguments, count);
            return 1;
        }
        if (!std::strcmp(operation, "hide")) {
            toggleOrParse(GameVehiclePhysicalRuntime::Required().state.renderSuppressed, arguments, count);
            return 1;
        }
        if(!std::strcmp(operation,"lod_range")) {
            if(count>=3) world.state.distanceCoefficient=static_cast<float>(console::ParseReal(argument(arguments,2)));
            return 1;
        }
        if(!std::strcmp(operation,"lod_force")) {toggleOrParse(world.state.flag9312fc,arguments,count);return 1;}
        if(!std::strcmp(operation,"p")) {toggleOrParse(world.state.stepSuppressed,arguments,count);return 1;}
        if(!std::strcmp(operation,"wheel")) unavailable("Physical console ph wheel requires canonical wheelDebug009317e8 owner");
        if(!std::strcmp(operation,"a")) unavailable("Physical console ph a requires canonical wakeRadius0092a7a4 owner before genuine00487618");
        if(!std::strcmp(operation,"s")) {
            if(count>=3) world.state.stepInterval=console::ParseInteger(argument(arguments,2));
            if(world.state.stepInterval<1) world.state.stepInterval=1;
            return 1;
        }
        if(!std::strcmp(operation,"kick")) kickFirstBody(world,arguments,count);
        return 1; //native consumes unknown ph subcommands at00498e01
    }
    if(!std::strcmp(name,"kick_ai")) {
        requireNoOtherPlayerVehicle("Physical console kick_ai requires genuine AI car/native body lifetime before00498f3a");
        return 1;
    }
    if(!std::strcmp(name,"cubtex")) unavailable("Physical console cubtex requires GameCubemap00931970 and genuine GUI console output005c06ac");
    if(!std::strcmp(name,"expl")) unavailable("Physical console expl requires real local player physical car/position0048297c");
    if(!std::strcmp(name,"kill")) unavailable("Physical console kill requires real local physical car and damage004c76f4 owner");
    if(!std::strcmp(name,"dpr")) unavailable("Physical console dpr requires genuine physical car visual/controller0041bb58 and console output0067c0f0");
    if (!std::strcmp(name, "l2d")) {
        auto& enabled = GameVehicleSceneServices::Required().state.interpolateLighting;
        enabled = count > 1 ? console::ParseBoolean(argument(arguments, 1)) : !enabled;
        return 1;
    }
    if(!std::strcmp(name,"tp")) {
        requireNoOtherPlayerVehicle("Physical console tp requires genuine AI physical cars/transform004864e8/full native camera state");
        return 1;
    }
    if(!std::strcmp(name,"transport")) {
        if(!current) return 1;
        const auto pose = GameEditorEnvironmentCameraServices::Required().state.camera.inverse;
        const NativeScoreVector stopped{};
        SetPhysicalVehicleTransformAndVelocity(current, &pose, &stopped);
        return 1;
    }
    if(!std::strcmp(name,"breakwin")) {
        std::int32_t mode=1;
        if(count>1) {const auto parsed=console::ParseInteger(argument(arguments,1));if(parsed>=0 && parsed<3) mode=parsed;}
        if(!current) return 1;
        void* windows=nullptr;std::memcpy(&windows,&current->unknown780[4],sizeof(windows)); //+784
        if(!windows) return 1;
        (void)mode;
        unavailable("Physical console breakwin requires genuine vehicle window controller+784/004c996c owner");
    }
    if(!std::strcmp(name,"timescale")) unavailable("Physical console timescale requires canonical renderModules.timeScale009a14a0/network0053ea18/console0067c9cc bindings");
    if(!std::strcmp(name,"vehdebug")) unavailable("Physical console vehdebug requires native debug output005c06ac/current-vehicle0049ce70 owner");
    if(!std::strcmp(name,"ai_enable")) unavailable("Physical console ai_enable requires genuine AI00450e40 owner");
    if(!std::strcmp(name,"tune")) unavailable("Physical console tune requires genuine current vehicle tuner0049ae28 owner");
    if(!std::strcmp(name,"paint")) unavailable("Physical console paint requires genuine current physical car/model/palette00499c50 owner");
    if (!std::strcmp(name, "alarm")) {
        if (current) {
            const bool enabled = count > 1 ? console::ParseBoolean(argument(arguments, 1))
                                           : !VehicleAlarmPlaying(current);
            SetVehicleAlarm(current, nullptr, enabled);
        }
        return 1;
    }
    return 0; //also native advertised tile/tdv/tuner and bare ph
}
const NativePhysicalConsoleProcessorMethods& PhysicalConsoleProcessorMethods() noexcept {return methods;}
}
