#pragma once
#include "integration/GameProcessPhysicalControls.h"
#include "integration/GameInputShortcuts.h"
#include "core/GuiShortcuts.h"
#include "game/GameVehiclePhysicsControls.h"
#include "game/GameVehicleCarStorage.h"
#include "game/GameSavedProfiles.h"
#include "game/GameCarNetwork.h"

namespace {
namespace race_input {
using namespace lrc::game;
using Scene = NativePhysicalSceneStorage;
using Car = NativeScoreVehicle;
using Vector = NativeScoreVector;
enum Control {
    Left, Right, Gas, Brake, HandBrake, Nitro, LookBack, Reset, Horn, Lights, SideLights,
    Adrenalin, Gesture, GearUp, GearDown, GearMode, UseDevice, NextDevice, PrevDevice,
    Restart, Jump, RollLeft, RollRight, NextScene, NextCam, PrevCam, Finish, Explode,
    Reload, Menu, Playlist, RadioNext, RadioPrev, Chat, ResetPoint
};
static_assert(ResetPoint+1 == std::extent_v<decltype(Scene::vehicleClasses)>);

Car* current() { return raceEffects.get<Car*, 0xf8>(); }
NativePhysicalVehicleStorage& physics(Car& car) {
    return reinterpret_cast<NativePhysicalVehicleStorage&>(car);
}
NativeReplaySceneGate& gate() { return raceVehiclePhysics.get<NativeReplaySceneGate,0x120>(); }
bool consoleVisible() {
    auto* display = reinterpret_cast<void* (__cdecl*)()>(lrcTarget_0067d06c)();
    return display && guiMethod<Byte (__thiscall*)(void*)>(display,0x18)(display);
}
bool pressed(int id) {
    return lrc::input::IsGuiShortcutPressed(id,GameInputShortcutServices::Required().runtime);
}
void deferAction(void** methods, bool input = false) {
    auto* heap = raceEditor.get<NativeScoreAllocator*, 0x4438>();
    auto* memory = heap->methods->allocate(heap, input ? 8 : 4);
    if (memory) {
        writeMember(memory,0,methods);
        if (input) writeMember(memory,4,Byte(0));
    }
    enqueueGameAction(static_cast<NativeDeferredAction*>(memory));
}

template<class T> struct History {
    T* values;
    int count;
    int& index;
    T& total;

    void push(T sample) {
        if (!values || count <= 0) return;
        auto& old = values[index];
        auto accumulate = [](float& sum, float last, float next) {
            sum = float((double(sum) - last) + next);
        };
        if constexpr (std::is_same_v<T,Vector>) {
            accumulate(total.x, old.x, sample.x);
            accumulate(total.y, old.y, sample.y);
            accumulate(total.z, old.z, sample.z);
        } else accumulate(total,old,sample);
        old = sample;
        if (++index >= count) index = 0;
    }
};
float steer(NativePhysicalSteeringConfiguration& config, float angle, Vector velocity,
            bool turnLeft, bool turnRight, float dt) {
    History<Vector> motion{config.speedSamples,config.speedSampleCount,config.speedCursor,config.speedState};
    History<float> left{config.firstKeySamples,config.firstKeySampleCount,config.firstKeyCursor,config.firstKeyState};
    History<float> right{config.secondKeySamples,config.secondKeySampleCount,config.secondKeyCursor,config.secondKeyState};
    const double minSpeed = config.lowVelocity, maxSpeed = config.highVelocity;
    const double slowReturn = config.lowReturnSpeed, fastReturn = config.highReturnSpeed;
    const double slowTurn = config.lowWheelAngleSpeed, fastTurn = config.highWheelAngleSpeed;
    auto& returnRate = config.field7fc;
    motion.push(velocity);
    const auto& sum = motion.total;
    auto square = [&](double value) { value /= (std::max)(1,motion.count); return value*value; };
    const double speed = std::sqrt(square(sum.y) + square(sum.x) + square(sum.z));
    left.push(float(turnLeft));
    right.push(float(turnRight));
    double result = angle;
    if (turnLeft != turnRight && turnRight == (angle > 0)) returnRate = 0;
    else {
        const double rate = speed < minSpeed ? slowReturn : speed > maxSpeed ? fastReturn :
            slowReturn + (speed-minSpeed)*(fastReturn-slowReturn)/(maxSpeed-minSpeed);
        const double change = rate-returnRate;
        const double limit = double(config.maximumReturnSpeedDelta)*dt;
        const double next = returnRate + (std::max)(-limit,(std::min)(change,limit));
        returnRate = float(next);
        const double correction = (std::min)(std::abs(result),next*dt);
        result += angle > 0 ? -correction : correction;
    }
    if (turnLeft != turnRight) {
        // In the middle band the original uses the slope itself for
        // steering, but the interpolated value for self-centering.
        const double rate = speed < minSpeed ? slowTurn : speed > maxSpeed ? fastTurn :
            slowTurn + (fastTurn-slowTurn)/(maxSpeed-minSpeed);
        const auto& history = turnLeft ? left : right;
        const double fraction = double(history.total)/(std::max)(history.count,1);
        result += (turnLeft ? -rate : rate)*(1+fraction*config.longPressWeight)*dt;
    }
    return float(result);
}
bool unlocked(const Car& car) { return car.gameOwner && !car.gameOwner->resetRequested; }
void keyboardSteering(Car& car, bool left, bool right, float dt) {
    auto& p = physics(car);
    if (readMember<float>(&car,0x110)>0) p.turning.roll = p.turning.pitch = 0;
    if (!unlocked(car)) return;
    auto& steering = reinterpret_cast<NativePhysicalCarStorage&>(car).steering;
    const auto angle = steer(steering,p.turning.steeringAngle, car.velocity, left, right, dt);
    SetPhysicalVehicleTurn(&car,nullptr,angle);
}
struct Pedals { float gas, brake; };
float deadZone(float value, float dead) { return std::abs(value)<dead ? 0.f : value-dead; }
Pedals samplePedals(NativeJoystickDevice* device, const NativeJoystickParameters& axes) {
    const float value = device->axisPosition(axes.brakeId);
    if (!axes.singleBrakeThrottle) {
        const float gas = device->axisPosition(axes.throttleId);
        return {deadZone(gas,axes.throttleDeadzone),deadZone(value,axes.brakeDeadzone)};
    }
    const float delta = value-axes.btCenter;
    if (std::abs(delta)<axes.btDeadzone) return {};
    return value<axes.btCenter ? Pedals{0,-delta} : Pedals{delta,0};
}
void wake(Car& car) {
    if (car.flags250 & 1) car.methods->activate(&car);
}
void checkReverse(Car& car) {
    const auto transfer = VehicleTransferValue(&car,nullptr,car.transferNode);
    if (std::abs(double(transfer)*car.replayMultiplier) <= physics(car).stopRpm)
        ReversePhysicalVehicleDirection(&car,nullptr);
}
void brakeWheels(Car& car, float amount) {
    auto& rates = physics(car).resetRates;
    std::fill_n(rates,8,limitAnalogValue(amount,0,1));
}
void pedals(Car& car, Pedals values) {
    if (car.gameOwner && car.gameOwner->resetRequested) return;
    if (car.automaticGearbox && car.replayMultiplier<0) std::swap(values.gas,values.brake);
    if (values.gas || values.brake) {
        wake(car);
        if (values.brake>0) checkReverse(car);
    }
    SetPhysicalVehicleResetValue(&car,nullptr,values.gas);
    brakeWheels(car,values.brake);
}
void keyboardPedals(Car& car, bool gas, bool brake, float dt) {
    if (!unlocked(car)) return;
    if (car.automaticGearbox) {
        if (car.replayMultiplier<0) std::swap(gas,brake);
        if (car.replayMultiplier==0) gas = brake = false;
        if (brake) checkReverse(car);
    }
    if (gas || brake) wake(car);
    auto& p = physics(car);
    if (gas) SetPhysicalVehicleResetValue(&car,nullptr,float(p.resetValue+double(p.inverseFullGasTime)*dt));
    else p.resetValue = 0;
    brakeWheels(car,brake ? float(p.resetRates[0]+double(p.inverseFullBrakeTime)*dt) : 0);
}

void forceFeedback(Car& car, JoystickCondition& spring) {
    auto& p = physics(car);
    auto center = [&](float offset) { spring.setCenter(offset); };
    auto stiffness = [&](float strength) {
        spring.setCoefficient(false, strength);
        spring.setCoefficient(true, strength);
    };
    const auto v = car.velocity;
    const double speed = std::sqrt(double(v.z)*v.z + double(v.y)*v.y + double(v.x)*v.x);
    constexpr float threshold = 5.555556f;
    if (readMember<float>(&car,0x340)/p.scratchCapacity < .01f) {
        stiffness(.01f);
        center(0);
    } else if (speed <= threshold) {
        stiffness(float(speed*.02+.01));
        center(0);
    } else {
        NativeScoreTransform basis;
        car.methods->writeTransform(&car,&basis);
        const auto* m = basis.columns;
        const double turn = p.turning.steeringAngle;
        const double s = std::sin(turn), c = std::cos(turn);
        const double x = s*m[0]+c*m[6], y = s*m[1]+c*m[7], z = s*m[2]+c*m[8];
        const double length = std::sqrt(x*x+y*y+z*z);
        const double norm = length > 0 ? 1/(length*speed) : 0;
        double slip = std::asin((v.x*z-v.z*x)*norm);
        if (x*v.x+y*v.y+z*v.z < 0) slip = -slip;
        const double angle = std::remainder(slip+turn, double(6.2831855f));
        center(float(-angle*.99/p.turning.maximumTurn));
        stiffness(float((speed-threshold)*.025+.121));
    }
    spring.update();
}

void advanceStage(void* stage, float dt) {
    if (stage) guiMethod<void (__thiscall*)(void*,float)>(stage,0x18)(stage,dt);
}
void advanceStartCamera(Car& car, float dt) {
    auto* network = CurrentGameCarNetwork();
    if (!network || network->countdown <= 0) return;
    auto* controller = reinterpret_cast<NativeReplayCameraController*>(&car.controller);
    if (auto* group = FindCameraGroup(&gate(), nullptr, controller))
        advanceStage(FindNamedCameraStage(group, nullptr, "start"), dt);
}
void rearView(Scene& scene, bool held) {
    if (held && !scene.field15c) {
        auto* active = CurrentGameCameraStage(&gate());
        if (!active) return;
        const int rear = readMember<int>(active,8);
        if (rear < 0) return;
        scene.field15c = reinterpret_cast<std::uintptr_t>(active);
        SelectCameraStage(&gate(),nullptr,rear);
    } else if (!held && scene.field15c) {
        if (auto* group = SelectedCameraGroup(&gate()))
            ActivateCameraStage(group,nullptr,reinterpret_cast<NativeReplaySceneStage*>(scene.field15c));
        scene.field15c = 0;
    }
}
void auxiliary(Scene& scene, Car& car, float dt) {
    auto down = [&](Control key) { return pressed(scene.vehicleClasses[key]); };
    const bool jump = down(Jump) && scene.flag315cf;
    const bool left = down(RollLeft) && scene.flag315cf;
    const bool right = down(RollRight) && scene.flag315cf;
    const bool boost = down(Nitro), rear = down(LookBack), brake = down(HandBrake);
    updateVehicleInput(&car,nullptr,float(jump));
    SetPhysicalVehicleFlag300(&car,nullptr,dt,boost);
    if (left || right) scene.fields164[0] = scene.fields164[1] = 0;
    updateSteeringInput(&car,nullptr,float(int(right)-int(left)));
    auto& p = physics(car);
    if (brake) for (int wheel : {p.field4cc,p.field4d0})
        if (wheel>=0 && wheel<8) p.resetRates[wheel] = 1;
    p.field4d8 = brake;
    rearView(scene,rear);
    if (down(Horn)) startRaceHorn(&p);
    else stopRaceHorn(&p);
    if (car.resetting && scene.cameraCatalog) {
        float lens;
        if (sampleTrackCamera(scene.cameraCatalog,nullptr,scene.cameraPosition,dt,
                &car.position,&scene.cameraTransform,&lens))
            camera_state::setPerspective(lens);
    }
}
void __fastcall beginFrame(Scene* scene, void*, Word, Word) {
    if (!SavedProfileNetworkActive() && !Byte(raceRenderEnabled)) {
        if (!scene->flag315ce) {
            scene->flag315ce = 1;
            deferAction(lrcVt_009c9818);
        }
        return;
    }
    auto down = [&](Control key) { return pressed(scene->vehicleClasses[key]); };
    const bool gas = down(Gas), brake = down(Brake);
    const bool left = down(Left), right = down(Right);
    auto* device = scene->joystick;
    const auto& axes = scene->joystickParameters;
    if (device && !axes.digitalGasBrake) samplePedals(device,axes);
    updateScoreHud(&raceScoreHud.get<ScoreHudTable,8>(),nullptr,.01f);
    const double step = double(.01f)*raceRenderModules.get<float,0x20>();
    const float dt = float(step);
    writeMember(scene,0x9c,float(readMember<float>(scene,0x9c)+step));
    auto& time = raceEffects.get<float,0xd0>();
    time = float((std::max)(0.,time-step));
    if (!current()) return;
    advanceStage(scene->sceneContext,dt);
    if (!current()) return;
    advanceStartCamera(*current(),dt);
    if (isGameInputEnabled()) {
        if (std::any_of(std::begin(scene->vehicleClasses),std::end(scene->vehicleClasses),pressed))
            deferAction(lrcVt_009c97c8,true);
        else if (readInputMode()) return;
    }
    if (consoleVisible() || !current()) return;
    auto& car = *current();
    if (device && !axes.digitalSteering) {
        const float input = deadZone(device->axisPosition(axes.steerId),axes.steerDeadzone);
        SetPhysicalVehicleTurn(&car,nullptr,(std::min)(1.f,input)*physics(car).turning.maximumTurn);
    } else keyboardSteering(car,left,right,dt);
    if (device && !axes.digitalGasBrake) {
        if (!car.gameOwner || !car.gameOwner->resetRequested) pedals(car,samplePedals(device,axes));
    } else keyboardPedals(car,gas && !brake,brake && !gas,dt);
    if (device && scene->inputObjects[0]) forceFeedback(car,*static_cast<JoystickCondition*>(scene->inputObjects[0]));
    auxiliary(*scene,car,dt);
}
} // namespace race_input
} // namespace
