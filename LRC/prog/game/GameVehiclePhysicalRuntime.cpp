#include "GameVehiclePhysicalRuntime.h"
#include "GameVehiclePhysicsWorld.h"
#include "GameVehicleFactory.h"
#include "GameVehicleSceneServices.h"
#include "GameVehicleWheelEffects.h"
#include "GameVehicleFactoryGeometry.h"
#include "GameVehicleDamageOwners.h"
#include "GameVehicleFlareRenderer.h"
#include "GameVehicleObjectSounds.h"
#include "UserPrefs.h"
#include "LadaGameMode.h"
#include "GameCarPlayer.h"
#include "GameCarPlayerClasses.h"
#include "integration/GameReplayLua.h"
#include "GameVehicleNativeException.h"
#include "ScoreModifierNames.h"
#include "scoreholder_native.h"
#include "GameCubemap.h"
#include "integration/GameApplicationScene.h"
#include <stdexcept>
extern "C" int __cdecl _purecall();

namespace lrc::game { namespace {
void ValidateCarNetworkRuntimeStorage(NativeGameCarNetwork&,NativeGameCarNetworkMetadata&);
void RestoreCarNetworkStorageBindings() noexcept;
} }

namespace lrc::game::physical_native {
// Every reference below is rebound to its canonical owner on activation.
// The generated bodies retain the original register/stack convention and
// native x87 destinations. There are no original executable code addresses.
#include "GameVehiclePhysicalRuntimeConstants.inc"
#include "GameVehiclePhysicalRuntimeDeclarations.inc"
#include "GameVehiclePhysicalRuntimeDependencyDeclarations.inc"
#include "GameVehiclePhysicalRuntimeUnwindActions.inc"
#include "GameVehiclePhysicalRuntimeUnwindInfo.inc"
#include "GameVehiclePhysicalRuntimeBodies.inc"

void BindRuntimeCells(GameVehiclePhysicalRuntime& runtime) {
    ValidateCarNetworkRuntimeStorage(runtime.state.carNetwork,runtime.state.carNetworkMetadata);
#include "GameVehiclePhysicalRuntimeCells.inc"
}
void UnbindRuntimeCells() noexcept {
#include "GameVehiclePhysicalRuntimeUnbind.inc"
    //The earlier CRT owner outlives the scene/runtime binding. Preserve its
    //cells for the genuine static destructor registered by0046ac84.
    RestoreCarNetworkStorageBindings();
}
}

namespace lrc::game {
namespace {
GameVehiclePhysicalRuntime* activePhysicalRuntime;
NativeGameCarNetwork* canonicalCarNetwork;
NativeGameCarNetworkMetadata* canonicalCarNetworkMetadata;
void ValidateCarNetworkRuntimeStorage(NativeGameCarNetwork& network,NativeGameCarNetworkMetadata& metadata) {
    if(canonicalCarNetwork && (canonicalCarNetwork!=&network || canonicalCarNetworkMetadata!=&metadata))
        throw std::logic_error("Physical runtime must borrow the canonical CRT CarNetwork storage");
}
void RestoreCarNetworkStorageBindings() noexcept {
    using namespace physical_native;
    if(!canonicalCarNetwork)return;
    physicalRuntimeGlobal009310e8=canonicalCarNetwork;
    physicalRuntimeGlobal009310f8=&canonicalCarNetwork->players.entries;
    physicalRuntimeGlobal009310fc=&canonicalCarNetwork->players.allocator;
    physicalRuntimeGlobal0093111c=&canonicalCarNetworkMetadata->words[0];
    physicalRuntimeGlobal00931120=&canonicalCarNetworkMetadata->words[1];
    physicalRuntimeGlobal00931124=&canonicalCarNetworkMetadata->words[2];
    physicalRuntimeGlobal00931128=&canonicalCarNetworkMetadata->words[3];
    physicalRuntimeGlobal0093112c=&canonicalCarNetworkMetadata->words[4];
    physicalRuntimeGlobal00931130=&canonicalCarNetworkMetadata->words[5];
    physicalRuntimeGlobal00931134=&canonicalCarNetworkMetadata->words[6];
    physicalRuntimeGlobal00931138=&canonicalCarNetworkMetadata->words[7];
    physicalRuntimeTable009c74b8=&GameCarNetworkBaseMethods();
    physicalRuntimeTable009c74d4=&GameCarNetworkMethods();
}
}

void BindGameCarNetworkStorage(NativeGameCarNetwork& network,NativeGameCarNetworkMetadata& metadata) {
    if(canonicalCarNetwork && (canonicalCarNetwork!=&network || canonicalCarNetworkMetadata!=&metadata))
        throw std::logic_error("Another canonical CRT CarNetwork is already bound");
    if(activePhysicalRuntime && (&activePhysicalRuntime->state.carNetwork!=&network ||
        &activePhysicalRuntime->state.carNetworkMetadata!=&metadata))
        throw std::logic_error("CRT CarNetwork storage differs from the active physical runtime");
    canonicalCarNetwork=&network;canonicalCarNetworkMetadata=&metadata;
    RestoreCarNetworkStorageBindings();
}
void UnbindGameCarNetworkStorage(NativeGameCarNetwork& network) {
    if(canonicalCarNetwork!=&network)return;
    if(activePhysicalRuntime)
        throw std::logic_error("Physical runtime must deactivate before CRT CarNetwork storage");
    canonicalCarNetwork=nullptr;canonicalCarNetworkMetadata=nullptr;
    using namespace physical_native;
    physicalRuntimeGlobal009310e8=nullptr;
    physicalRuntimeGlobal009310f8=nullptr;physicalRuntimeGlobal009310fc=nullptr;
    physicalRuntimeGlobal0093111c=nullptr;physicalRuntimeGlobal00931120=nullptr;
    physicalRuntimeGlobal00931124=nullptr;physicalRuntimeGlobal00931128=nullptr;
    physicalRuntimeGlobal0093112c=nullptr;physicalRuntimeGlobal00931130=nullptr;
    physicalRuntimeGlobal00931134=nullptr;physicalRuntimeGlobal00931138=nullptr;
    physicalRuntimeTable009c74b8=nullptr;physicalRuntimeTable009c74d4=nullptr;
}

GameVehiclePhysicalRuntime::GameVehiclePhysicalRuntime(NativePhysicalRuntimeState nativeState,
    GameVehiclePhysicsWorld& nativeWorld, GameVehiclePhysicsControls& nativeControls,
    GameVehicleFactory& nativeFactory, GameVehicleSceneServices& nativeScene,
    GameVehicleWheelEffects& nativeWheelEffects, GameCubemapServices& nativeCubemap,
    GameApplicationSceneServices& nativeApplicationScene,physics::PhysicalMaterials& nativeMaterials)
    : state(nativeState), world(nativeWorld), controls(nativeControls), factory(nativeFactory),
      scene(nativeScene), wheelEffects(nativeWheelEffects), cubemap(nativeCubemap),
      applicationScene(nativeApplicationScene),materialViews(nativeMaterials) {}
GameVehiclePhysicalRuntime::~GameVehiclePhysicalRuntime() { Deactivate(); }
void GameVehiclePhysicalRuntime::Activate() {
    if (activePhysicalRuntime && activePhysicalRuntime != this)
        throw std::logic_error("Another physical runtime binding is already active");
    physical_native::BindRuntimeCells(*this);
    activePhysicalRuntime = this;
}
void GameVehiclePhysicalRuntime::Deactivate() noexcept {
    if (activePhysicalRuntime == this) {
        physical_native::UnbindRuntimeCells();
        activePhysicalRuntime = nullptr;
    }
}
GameVehiclePhysicalRuntime& GameVehiclePhysicalRuntime::Required() {
    if (!activePhysicalRuntime)
        throw std::logic_error("The physical runtime binding is not active");
    return *activePhysicalRuntime;
}

const NativeGameCarNetworkMethods& GameCarNetworkBaseMethods() {
    static const NativeGameCarNetworkMethods methods {
        reinterpret_cast<decltype(NativeGameCarNetworkMethods::destroy)>(&physical_native::Native0046a44c),
        reinterpret_cast<decltype(NativeGameCarNetworkMethods::advance)>(&_purecall),
        reinterpret_cast<decltype(NativeGameCarNetworkMethods::reset)>(&_purecall),
        reinterpret_cast<decltype(NativeGameCarNetworkMethods::unused0c)>(&_purecall),
        reinterpret_cast<decltype(NativeGameCarNetworkMethods::unusedWord)>(&_purecall),
        reinterpret_cast<decltype(NativeGameCarNetworkMethods::playerCount)>(&_purecall),
        reinterpret_cast<decltype(NativeGameCarNetworkMethods::collectPlayers)>(&_purecall)
    };
    return methods;
}
const NativeGameCarNetworkMethods& GameCarNetworkMethods() {
    static const NativeGameCarNetworkMethods methods {
        reinterpret_cast<decltype(NativeGameCarNetworkMethods::destroy)>(&physical_native::Native0046a464),
        reinterpret_cast<decltype(NativeGameCarNetworkMethods::advance)>(&AdvanceGameCarNetwork),
        reinterpret_cast<decltype(NativeGameCarNetworkMethods::reset)>(&physical_native::Native0046adf0),
        reinterpret_cast<decltype(NativeGameCarNetworkMethods::unused0c)>(&physical_native::Native00453994),
        reinterpret_cast<decltype(NativeGameCarNetworkMethods::unusedWord)>(&physical_native::Native0048fda8),
        reinterpret_cast<decltype(NativeGameCarNetworkMethods::playerCount)>(&physical_native::Native0046aab4),
        reinterpret_cast<decltype(NativeGameCarNetworkMethods::collectPlayers)>(&physical_native::Native0046aabc)
    };
    return methods;
}
__declspec(naked) void __fastcall ConstructGameCarNetwork(NativeGameCarNetwork*) {
    using physical_native::Native0046acec;
    __asm { JMP Native0046acec }
}
__declspec(naked) void __cdecl InitializeGameCarNetworkCRT() {
    using physical_native::Native0046ac84;
    __asm { JMP Native0046ac84 }
}
__declspec(naked) void __fastcall DestroyGameCarNetwork(NativeGameCarNetwork*,void*,std::uint32_t) {
    using physical_native::Native0046a464;
    __asm { JMP Native0046a464 }
}
__declspec(naked) NativeGameCarNetwork* CurrentGameCarNetwork() {
    using physical_native::Native0046a4f4;
    __asm { JMP Native0046a4f4 }
}
void __fastcall AdvanceGameCarNetwork(NativeGameCarNetwork* network,void*,float deltaTime) {
    //The full advance body touches World/replay/vehicle state. The earlier
    //genuine CRT construction alone does not make that dispatch available.
    GameVehiclePhysicalRuntime::Required();
    reinterpret_cast<void (__thiscall*)(NativeGameCarNetwork*,float)>(
        &physical_native::Native0046a4fc)(network,deltaTime);
}
__declspec(naked) void __fastcall ResetGameCarNetwork(NativeGameCarNetwork*) {
    using physical_native::Native0046adf0;
    __asm { JMP Native0046adf0 }
}
__declspec(naked) void __cdecl DestroyStaticGameCarNetwork() {
    using physical_native::Native0046ad80;
    __asm { JMP Native0046ad80 }
}
__declspec(naked) void __stdcall AddGameRaceElapsed(float) {
    using physical_native::Native004dab90;
    __asm { JMP Native004dab90 }
}

__declspec(naked) float __fastcall ReadPhysicalSimpleParamReal(const NativePhysicalSimpleParams*,void*,
    std::uint32_t,float) {
    using physical_native::Native006e5b78;
    __asm { JMP Native006e5b78 }
}
__declspec(naked) std::int32_t __fastcall ReadPhysicalSimpleParamInt(const NativePhysicalSimpleParams*,void*,
    std::uint32_t,std::int32_t) {
    using physical_native::Native006e5bc8;
    __asm { JMP Native006e5bc8 }
}
__declspec(naked) foundation::Color32* __fastcall ReadPhysicalSimpleParamColor(
    const NativePhysicalSimpleParams*,void*,foundation::Color32*,std::uint32_t,foundation::Color32) {
    using physical_native::Native006e5c18;
    __asm { JMP Native006e5c18 }
}

void AdvanceGamePhysicalVehicle(NativeScoreVehicle* vehicle, float deltaTime) {
    
    GameVehiclePhysicalRuntime::Required();
    reinterpret_cast<void (__thiscall*)(NativeScoreVehicle*, float)>(
        &physical_native::Native004780e8)(vehicle, deltaTime);
}
void* ActiveGameSceneContext() {
    return GameVehiclePhysicalRuntime::Required().state.sceneContext;
}
void AdvanceGamePhysicalImpactEffects(NativeVehicleImpactEffects* effects, float deltaTime) {
    GameVehiclePhysicalRuntime::Required();
    reinterpret_cast<void (__thiscall*)(NativeVehicleImpactEffects*, float)>(
        &physical_native::Native00461f98)(effects, deltaTime);
}
void ApplyGameReplayVehicleState(NativeScoreVehicle* vehicle) {
    GameVehiclePhysicalRuntime::Required();
    reinterpret_cast<void (__thiscall*)(NativeScoreVehicle*)>(
        &physical_native::Native004a44e8)(vehicle);
}
__declspec(naked) void __fastcall ApplyReplayPhysicalSegment(NativeScoreVehicle*,std::int32_t) {
    using physical_native::Native0050bd48;
    __asm { JMP Native0050bd48 }
}
__declspec(naked) float __fastcall ReplayPhysicalVehicleSpeed(NativeScoreVehicle*) {
    using physical_native::Native0050c8fc;
    __asm { JMP Native0050c8fc }
}
void PrepareGamePhysicalVehicles(std::int32_t) {
    GameVehiclePhysicalRuntime::Required();
    //00476460 ignores the caller's milliseconds and has no stack argument.
    physical_native::Native00476460();
}
void DrawGamePhysicalVehiclesOpaque() {
    GameVehiclePhysicalRuntime::Required();
    physical_native::Native00476914();
}
void DrawGamePhysicalVehiclesTransparent() {
    GameVehiclePhysicalRuntime::Required();
    physical_native::Native0047697c();
}
void PrepareGamePhysicalWheelEffects() {
    GameVehiclePhysicalRuntime::Required();
    physical_native::Native004cc910();
}
void DrawGamePhysicalWheelEffects() {
    GameVehiclePhysicalRuntime::Required();
    physical_native::Native004ccbdc();
}
__declspec(naked) void __fastcall DrawGamePhysicalEnvironment(std::uint32_t) {
    using physical_native::Native004aaf94;
    __asm { JMP Native004aaf94 }
}
//These source endpoints add no prologue, intermediate float store or change
//to the callback's native stack layout. The single implementation is above.
__declspec(naked) void __fastcall PlayVehicleObjectSound(NativeVehicleObjectSound*,void*,std::uint8_t) {
    using physical_native::Native00690d04;
    __asm { JMP Native00690d04 }
}
__declspec(naked) void __fastcall PlayVehicleObjectSound3D(NativeVehicleObjectSound*,void*,float,
    const NativeScoreVector*,const NativeScoreVector*) {
    using physical_native::Native00690e20;
    __asm { JMP Native00690e20 }
}
__declspec(naked) void __fastcall SetVehicleObjectSoundPosition(NativeVehicleObjectSound*,void*,const NativeScoreVector*) {
    using physical_native::Native00690f90;
    __asm { JMP Native00690f90 }
}
__declspec(naked) void __fastcall SetVehicleObjectSoundVelocity(NativeVehicleObjectSound*,void*,const NativeScoreVector*) {
    using physical_native::Native00690fd4;
    __asm { JMP Native00690fd4 }
}
__declspec(naked) void __fastcall SetVehicleObjectSoundVolume(NativeVehicleObjectSound*,void*,float) {
    using physical_native::Native00691018;
    __asm { JMP Native00691018 }
}
__declspec(naked) std::uint8_t __fastcall IsVehicleObjectSoundPlaying(NativeVehicleObjectSound*) {
    using physical_native::Native006918a0;
    __asm { JMP Native006918a0 }
}
__declspec(naked) void __fastcall StopVehicleObjectSound(NativeVehicleObjectSound*) {
    using physical_native::Native00692698;
    __asm { JMP Native00692698 }
}
__declspec(naked) NativeVehicleObjectSound* __fastcall SelectPhysicalMaterialSound(NativePhysicalMaterialSelector*,
    void*,std::int32_t,float,const NativeScoreVector*,const NativeScoreVector*,std::uint8_t) {
    using physical_native::Native00691640;
    __asm { JMP Native00691640 }
}
__declspec(naked) void __fastcall StopPhysicalMaterialSounds(NativePhysicalMaterialSelector*) {
    using physical_native::Native006925d4;
    __asm { JMP Native006925d4 }
}
}
#include "GameVehiclePhysicalRuntime.lifted_thunks.inc"
