#pragma once
#include "RaceDriving.h"
#include "game/GameVehicleObjectSounds.h"
#include "game/GameAISourceBindings.h"
#include "game/GameCarPlayer.h"
#include "game/ScoreGameplayContext.h"
#include "game/GameModeRoutines.h"
#include "integration/GameRadioProfiles.h"
#include "integration/GameMenuVisualLifetime.h"
#include "integration/GameRacePlayerVehicleBindings.h"
#include "integration/GameProcessCameraGate.h"
#include "integration/GameReplayOrdinaryScene.h"

namespace {
namespace race_input {
void shift(Car& car, bool up) {
    auto& p = physics(car);
    if (car.automaticGearbox) return;
    auto sound = [&](NativeVehicleObjectSound* source) {
        if (source) PlayVehicleObjectSound3D(source,nullptr,1,&car.position,&car.velocity);
    };
    if (up && car.replayMultiplier<=0) {
        car.gearIndex = 0;
        car.replayMultiplier = -car.replayMultiplier;
        sound(p.sounds.upshift);
    } else if (!up && car.gearIndex<=0) {
        if (car.replayMultiplier<=0) return;
        sound(p.sounds.downshift);
        car.replayMultiplier = -car.replayMultiplier;
    } else {
        const int gear = car.gearIndex + (up ? 1 : -1);
        if (up && p.working.count < p.gearLimit)
            std::fprintf(stderr,"gear count %d, limit gear %g\n",p.working.count,p.gearLimit);
        if (gear<0 || gear>=p.working.count || (up && gear>=p.gearLimit)) return;
        car.gearIndex = gear;
        car.replayMultiplier = p.working.entries[gear].x;
        sound(up ? p.sounds.upshift : p.sounds.downshift);
    }
}
void gearboxMode(Car& car) {
    const auto* race = NativeTrackCatalog().getCurrentRace();
    if (race && race->manualGearbox) car.automaticGearbox = 0;
    else if (aiLocalPlayer()) {
        auto& setting = NativeUserOptions()->autoGBox;
        setting = !setting;
        car.automaticGearbox = setting;
    } else car.automaticGearbox = !car.automaticGearbox;
}
void selectDevice(Scene& scene, Car& car, int delta) {
    const auto& devices = scene.firstOwnedTable;
    int index = readMember<int>(&scene,0xa8) + delta;
    if (index < 0) index = devices.count-1;
    else if (index >= devices.count) index = devices.count ? 0 : -1;
    writeMember(&scene,0xa8,index);
    const int id = index>=0 ? static_cast<int*>(devices.entries)[index] : 0;
    HiliteSelectedAdrenalinDevice(&car, id>=0 && id<std::size(raceAbilities) ? raceAbilities[id] : nullptr);
}
void cycleCamera(Car* car, bool forward) {
    if (forward) NextCameraStage(&gate(),nullptr,1);
    else PreviousCameraStage(&gate(),nullptr,1);
    if (!car || !car->gameOwner) return;
    auto* player = reinterpret_cast<NativeGameCarPlayer*>(car->gameOwner)->player;
    auto* group = SelectedCameraGroup(&gate());
    if (player && group) player->currentCamera = group->selected;
}

struct ResetInterval {
    Byte complete, pad[3];
    Vector start, end;
};
static_assert(sizeof(ResetInterval)==28);
void markReset(Scene& scene, const Vector& position) {
    auto& intervals = reinterpret_cast<ScoreNativeTable<ResetInterval>&>(scene.secondOwnedTable);
    constexpr unsigned green = 0xff00ff00;
    if (!intervals.count || intervals.entries[intervals.count-1].complete) {
        intervals.append({0,{},position,{}});
        aiAddDebugText("Set start",nullptr,nullptr,green);
        return;
    }
    aiAddDebugText("Set end",nullptr,nullptr,green);
    auto& last = intervals.entries[intervals.count-1];
    last.end = position;
    last.complete = 1;
    RaceDataBlock data;
    for (int i=0; i<intervals.count; ++i) {
        const auto& record = intervals.entries[i];
        auto& block = data.AddBlock("intv");
        block.SetPoint3("start",{record.start.x,record.start.y,record.start.z});
        block.SetPoint3("end",{record.end.x,record.end.y,record.end.z});
    }
    writeRaceBlock(&data,nullptr,"reset.blk");
}
void restart() {
    ModeOwnerCall00510d50();
    StopGameReplayPlayback(0);
    auto& objects = raceVehiclePhysics.get<ScoreNativeTable<Car*>,0x0c>();
    for (int i=0; i<objects.count; ++i) {
        auto* car = objects.entries[i];
        if (!car || !car->collisionOwner) continue;
        auto* owner = car->collisionOwner;
        auto* heap = raceEditor.get<NativeScoreAllocator*,0x4434>();
        NativeScoreString message{0,0,nullptr,heap};
        constexpr int length = sizeof(raceText_echo_Restart_Scene);
        message.characters = static_cast<char*>(heap->methods->allocate(heap,length));
        if (message.characters) {
            std::memcpy(message.characters,raceText_echo_Restart_Scene,length);
            message.capacity = message.count = length;
        }
        using Command = void (__thiscall*)(void*, NativeScoreString*);
        guiMethod<Command>(owner,0x10)(owner,&message);
        if (message.characters) message.allocator->methods->release(message.allocator,message.characters);
    }
    ClearGameRacePhysicalPlacementRecords();
    SelectRaceSceneTiming(nullptr);
    raceVehiclePhysics.get<Word,0x2d0>() = 0;
    ClearCameraGroups(reinterpret_cast<NativeCameraGateBacking*>(&gate()));
    raceEffects.get<Car*,0xf8>() = nullptr;
    ClearGameRacePhysicalVehicles();
    SelectGameHudVehicle(nullptr);
    initializeVehicleControls(raceEffects.get<Byte,0x24>());
    StartGameRaceReplayRecording();
}

const char* shortcutName(int id) {
    return lrcGlobalNameText(guiEventNames(),nullptr,id);
}
Byte __fastcall shortcut(Scene* scene, void*, const int* id) {
    if (!id || consoleVisible()) return 0;
    // The input registry interns the names. Two bindings may share a handle.
    auto* name = shortcutName(*id);
    auto matches = [&](Control key) { return name == shortcutName(scene->vehicleClasses[key]); };
    auto* car = current();
    const bool debug = scene->flag315cf != 0;
    if (car && debug && matches(GearMode)) gearboxMode(*car);
    else if (car && matches(GearUp)) shift(*car,true);
    else if (car && matches(GearDown)) shift(*car,false);
    else if (car && matches(NextDevice)) selectDevice(*scene,*car,1);
    else if (car && matches(PrevDevice)) selectDevice(*scene,*car,-1);
    else if (debug && matches(Reload)) {
        if (car) {
            reloadRaceDriftSettings(reinterpret_cast<NativePhysicalCarStorage*>(car));
            writeRaceConsole(raceText_params_reloaded);
        }
    } else if (matches(Reset)) {
        if (car && readMember<float>(scene,0x9c)>readMember<float>(scene,0xa0) &&
            !car->resetting && GameCarPlayerServices::Required().state.raceElapsed>0) {
            car->speedLimitWarning = 1;
            scene->field9c = 0;
            raceEffects.get<Word,0xd0>() = raceDarkResetBits;
        }
    } else if (matches(Lights) || matches(SideLights)) {
        if (car && car->resetEventSink) {
            auto& flag = car->unknown780[0];
            flag = !flag;
            auto* sink = car->resetEventSink;
            sink->methods->emit(sink,2,flag);
        }
    } else if (debug && matches(Restart)) restart();
    else if (debug && matches(NextScene)) {
        NextCameraGroup(&gate(), nullptr, 1);
    } else if (matches(NextCam)) cycleCamera(car,true);
    else if (matches(PrevCam)) cycleCamera(car,false);
    else if (debug && matches(Finish)) {
        if (car && car->gameOwner) car->gameOwner->scorePaused = 1;
    } else if (debug && matches(Explode)) {
        if (car && car->gameOwner) ScoreGameplayContext::Required().collisions.ResetVehicle(car,nullptr);
    } else if (matches(Menu)) deferAction(lrcVt_009c9818);
    else if (matches(Playlist)) return 1; // original playlist callback returns immediately
    else if (matches(RadioNext)) GameRadioAction(0);
    else if (matches(RadioPrev)) GameRadioAction(1);
    else if (matches(Chat)) {
        if (SavedProfileNetworkActive())
            OpenGameMenuVisual(raceText_resources_gui_scripts_race_chat_gui,
                reinterpret_cast<void (*)()>(&RegisterMultiplayerLua));
    } else if (matches(ResetPoint) && car) markReset(*scene,car->position);
    else return 0;
    return 1;
}
} // namespace race_input
} // namespace
