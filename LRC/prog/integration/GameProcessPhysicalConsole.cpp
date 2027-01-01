#include "GameProcessPhysicalConsole.h"
#include "GameProcessPhysics.h"
#include "GameApplicationStartup.h"
#include "GameReplayLua.h"
#include "GameSceneDiagnostics.h"
#include "GameVehicleConsoleCustomization.h"
#include "game/GameAISourceBindings.h"
#include "game/GameCubemap.h"
#include "game/GameParticles.h"
#include "game/GamePlayerCar.h"
#include "game/GameSavedProfiles.h"
#include "game/GameVehiclePhysicalDamage.h"
#include "game/GameVehicleFactoryEffects.h"
#include "SparkTrails.h"
#include <cmath>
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
    "brakecar", "headlights", "sidelights", "ph", "cubtex", "expl", "kill", "kick_ai",
    "dpr", "l2d", "breakwin", "timescale", "vehdebug", "ai_enable", "tp", "transport",
    "tune", "tuner", "paint", "visclipmesh", "alarm", "reloadtrash", "reloadsparks", "reloadexplodefx"};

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
    return float(double(value) / divisor);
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
    if (!divisor) return;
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
template<class... Args>
void report(const char* format, Args... args) {
    auto& host = GameApplicationStartupServices::Required();
    console::PrintConsole(host.console, host.consoleFormatting, format, args...);
}

NativeScoreVehicle* playerCar() {
    auto* player = lrc_score_players::getLocalPlayer();
    return player ? PhysicalPlayerVehicle(player) : nullptr;
}

template<class Action>
int forOpponents(Action action) {
    int changed = 0;
    auto* local = lrc_score_players::getLocalPlayer();
    for (int i = 0; i < lrc_score_players::getActivePlayerCount(); ++i) {
        auto* player = lrc_score_players::getActivePlayer(i);
        if (!player || player == local) continue;
        auto* car = PhysicalPlayerVehicle(player);
        if (!car || !car->bodies || !car->bodyCount || car == playerCar()) continue;
        action(*car);
        ++changed;
    }
    return changed;
}

void kickOpponent(NativeScoreVehicle& car) {
    auto& seed = GameVehicleFactory::Required().state.indicatorRandom;
    auto random = [&] {
        seed = 0x41c64e6du * seed + 12345u;
        return float((seed >> 16) & 0x7fff) / 32768.f;
    };
    const float sideways = (2 * random() - 1) * .03f;
    const float lift = (8 * random() + 1) * .03f;
    const auto spin = [&] { return (2 * random() - 1) * .05f; };
    const NativeScoreVector angular{spin(), spin(), spin()};
    NativeScoreVector center{};
    aiVehiclePosition(&car, nullptr, &center);
    // Verlet integration stores velocity as the difference between samples.
    // Add linear and angular velocity without moving the current body.
    car.methods->activate(&car);
    for (int i = 0; i < car.bodyCount; ++i) {
        auto& body = car.bodies[i];
        const auto x = body.position.x - center.x, y = body.position.y - center.y;
        const auto z = body.position.z - center.z;
        body.previous.x -= sideways + angular.y * z - angular.z * y;
        body.previous.y -= lift + angular.z * x - angular.x * z;
        body.previous.z -= angular.x * y - angular.y * x;
    }
}

void transport(NativeScoreVehicle& car, const NativeScoreTransform& pose) {
    const NativeScoreVector stopped{};
    car.resetValue = 0;
    std::fill_n(car.resetRates, 8, 0.f);
    car.methods->activate(&car);
    SetPhysicalVehicleTransformAndVelocity(&car, &pose, &stopped);
    for (int i = 0; i < car.wheelCount; ++i) car.wheels[i].replayValueD4 = 0;
    car.speedLimitWarning = 0;
    car.flags250 |= 0x10000;
    RecomputePhysicalVehicle(&car);
}

void showVehicle(NativeScoreVehicle& vehicle) {
    auto& car = reinterpret_cast<NativePhysicalCarStorage&>(vehicle).base;
    float engine = 0;
    if (unsigned(car.transferNode) < unsigned(car.transferNodes.count) && car.transferNodes.entries)
        engine = float(VehicleTransferValue(&vehicle, nullptr, car.transferNode) * vehicle.replayMultiplier);
    auto* owner = vehicle.gameOwner;
    const auto road = owner && owner->methods->roadParameter ? owner->methods->roadParameter(owner) : 0.f;
    report("\npos=(%.1f, %.1f, %.1f) road=%.2f progress=%.1f gas=%.2f brake=%.2f steering=%.1f"
           " rpm=%.0f torque=%.1f gear=%d energy=%.1f\n",
           vehicle.position.x, vehicle.position.y, vehicle.position.z, road, owner ? owner->progress94 : 0.f,
           car.resetValue, car.resetRates[0], car.turning.steeringAngle * 57.29578f,
           engine * 9.549297f, PhysicalVehicleTorque(&vehicle, nullptr, engine), vehicle.gearIndex, vehicle.energy);
}

bool reloadTrash(NativeScoreVehicle* vehicle) {
    auto* effects = vehicle ? vehicle->methods->impactEffects(vehicle) : nullptr;
    if (!effects) return false;
    foundation::DataBlock settings;
    if (!LoadGameDataBlockFile(settings, "resources/game/fx.blk")) return false;
    auto* block = settings.GetBlockByName("crushTrash");
    return block && ConfigurePhysicalAttachedTrash(effects, *block);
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
    float wakeRadius = 5.f;
    std::uint8_t wheelDebug = 0;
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
        if (activePhysicalConsole == &owner) {
            SetWheelOverlay(false);
            activePhysicalConsole = nullptr;
        }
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
    if (!std::strcmp(name, "visclipmesh")) {
        GroundOverlayCommand(arguments, count);
        return 1;
    }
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
    if (!std::strcmp(name, "reloadtrash") || !std::strcmp(name, "reloadsparks") ||
        !std::strcmp(name, "reloadexplodefx")) {
        try {
            const bool ok = !std::strcmp(name, "reloadtrash") ? reloadTrash(current ? current : playerCar()) :
                !std::strcmp(name, "reloadsparks") ? ReloadGameSparkTrailsConfiguration() :
                ReloadGameParticlesConfiguration();
            report("\n%s: %s\n", name, ok ? "reloaded" : "missing effect, car or configuration");
        } catch (const std::exception& error) {
            report("\n%s: %s\n", name, error.what());
        }
        return 1;
    }
    if (!std::strcmp(name, "ph") && count == 1) {
        report("\nph {d|hide|lod_range|lod_force|p|wheel|a [radius]|s|kick}\n");
        return 1;
    }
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
        if (!std::strcmp(operation, "wheel")) {
            toggleOrParse(state_->wheelDebug, arguments, count);
            SetWheelOverlay(state_->wheelDebug != 0);
            report("\nWheel diagnostics %s\n", state_->wheelDebug ? "ON" : "OFF");
            return 1;
        }
        if (!std::strcmp(operation, "a")) {
            const float radius = count >= 3 ? float(console::ParseReal(argument(arguments, 2))) : state_->wakeRadius;
            if (!(radius > 0) || !std::isfinite(radius) || radius > 10000.f) {
                report("\nInvalid activation radius\n");
                return 1;
            }
            state_->wakeRadius = radius;
            if (world.state.vehicles93130c.count > 0 && world.spatial.cellSize > 0)
                WakePhysicalVehiclesInRadius(&GameCubemapServices::Required().state.camera.position, nullptr, radius);
            report("\nActivation radius: %.2f\n", radius);
            return 1;
        }
        if(!std::strcmp(operation,"s")) {
            if(count>=3) world.state.stepInterval=console::ParseInteger(argument(arguments,2));
            if(world.state.stepInterval<1) world.state.stepInterval=1;
            return 1;
        }
        if(!std::strcmp(operation,"kick")) kickFirstBody(world,arguments,count);
        return 1; //native consumes unknown ph subcommands at00498e01
    }
    if (!std::strcmp(name, "kick_ai") || !std::strcmp(name, "tp")) {
        if (SavedProfileNetworkActive()) {
            report("\nOpponent commands are local only\n");
            return 1;
        }
        const int changed = !std::strcmp(name, "kick_ai") ? forOpponents(kickOpponent) :
            forOpponents([](NativeScoreVehicle& car) {
                // The original diagnostic target is independent of the camera.
                const NativeScoreTransform target{{1,0,0, 0,0,1, 0,1,0, 100,100,100}};
                transport(car, target);
            });
        report("\n%s: %d opponent(s)\n", name, changed);
        return 1;
    }
    if (!std::strcmp(name, "cubtex")) {
        auto& debug = GameCubemapServices::Required().state.debug;
        debug = !debug;
        report("\nCubTex change msg %s\n", debug ? "ON" : "OFF");
        return 1;
    }
    if (!std::strcmp(name, "expl") || !std::strcmp(name, "kill")) {
        auto* car = playerCar();
        if (!car || !car->bodies || SavedProfileNetworkActive()) {
            report("\nRequires a local player car\n");
            return 1;
        }
        NativeScoreVector position{};
        aiVehiclePosition(car, nullptr, &position);
        const NativeScoreVector normal{0,1,0};
        if (!std::strcmp(name, "expl")) {
            auto* effects = car->methods->impactEffects(car);
            if (effects && effects->data && effects->source)
                ExplodePhysicalCar(effects, nullptr, &position, &normal);
            else report("\nVehicle effects are not loaded\n");
        } else if (car->scoreDamage && car->scoreDamage->owner && car->scoreDamage->contactCount > 0) {
            std::uint8_t destroyed = 0;
            const NativeScoreVector impact{1e6f,1e6f,1e6f};
            car->scoreDamage->process(nullptr, 0, 1e6f, 1e6f, 0, 0, &impact, &impact, 1,
                                      &destroyed, &position, &normal);
            report("\nDamage %.1f, destroyed %d\n", car->scoreDamage->totalDamage, int(destroyed));
        } else report("\nCar has no damage controller\n");
        return 1;
    }
    if (!std::strcmp(name, "l2d")) {
        auto& enabled = GameVehicleSceneServices::Required().state.interpolateLighting;
        enabled = count > 1 ? console::ParseBoolean(argument(arguments, 1)) : !enabled;
        return 1;
    }
    if (!std::strcmp(name, "transport")) {
        auto* car = playerCar();
        if (!car || SavedProfileNetworkActive()) report("\nRequires a local player car\n");
        else transport(*car, GameEditorEnvironmentCameraServices::Required().state.camera.inverse);
        return 1;
    }
    if (!std::strcmp(name, "timescale")) {
        if (SavedProfileNetworkActive()) {
            report("\nNetwork game controls the time scale\n");
            return 1;
        }
        auto& clock = GameReplayLuaServices::Required().state;
        auto& scale = clock.timeScale;
        if (clock.paused && count > 1) {
            report("\nResume playback before changing the time scale\n");
            return 1;
        }
        if (count > 1) {
            const float proposed = float(console::ParseReal(argument(arguments, 1)));
            if (std::isfinite(proposed) && proposed >= 0.f && proposed <= 16.f) scale = proposed;
            else report("\nExpected a time scale between 0 and 16\n");
        }
        report("\nWorld time scale is '%g'\n", scale);
        return 1;
    }
    if (!std::strcmp(name, "ai_enable")) {
        auto& enabled = GameAIPlayerServices::Required().state.enabled;
        if (!SavedProfileNetworkActive()) enabled = count == 1 || console::ParseBoolean(argument(arguments, 1));
        report("\nAI %s\n", enabled ? "ON" : "OFF");
        return 1;
    }
    if (!std::strcmp(name, "breakwin") || !std::strcmp(name, "vehdebug") ||
        !std::strcmp(name, "tune") || !std::strcmp(name, "tuner") ||
        !std::strcmp(name, "paint") || !std::strcmp(name, "dpr")) {
        if (!current) current = playerCar();
        if (!current || current->methods->isPhysicalObject(current)) {
            report("\nNo car selected\n");
            return 1;
        }
        auto& car = reinterpret_cast<NativePhysicalCarStorage&>(*current);
        if (!std::strcmp(name, "vehdebug")) showVehicle(*current);
        else if (!std::strcmp(name, "breakwin")) {
            const int mode = count > 1 ? console::ParseInteger(argument(arguments, 1)) : 1;
            if (unsigned(mode) > 2 || !car.property) report("\nbreakwin 0 (intact), 1 (broken), 2 (removed)\n");
            else for (int i = 0; i < 4; ++i) SetPhysicalWindow(car.property, nullptr, i, mode);
        } else if (SavedProfileNetworkActive()) report("\nCustomization requires a local game\n");
        else CustomizePhysicalVehicle(car, arguments, count);
        return 1;
    }
    if (!std::strcmp(name, "alarm")) {
        if (current) {
            const bool enabled = count > 1 ? console::ParseBoolean(argument(arguments, 1))
                                           : !VehicleAlarmPlaying(current);
            SetVehicleAlarm(current, nullptr, enabled);
        }
        return 1;
    }
    return 0;
}
const NativePhysicalConsoleProcessorMethods& PhysicalConsoleProcessorMethods() noexcept {return methods;}
}
