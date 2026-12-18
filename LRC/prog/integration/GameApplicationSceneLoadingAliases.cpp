#include "GameApplicationSceneLoadingCalls.h"
#include "game/GameCarPlayerClasses.h"
#include "game/GameAIRoadMarkup.h"
#include "game/GameVehicleFactory.h"
#include "game/GameGarageVisualServices.h"
#include "game/GamePlayerActors.h"
#include "GameProcessRoadGeometry.h"
#include "GameState.h"
#include "GameGarageTextureCapture.h"
#include "GameNativeConsoleProcessors.h"
#include "GameActorEngine.h"
#include "GameIniFiles.h"
#include "game/GameVehiclePhysicalRuntime.h"
#include "GameProcessWheelEffects.h"
#include "GameProcessMovies.h"
#include "GameSceneFileServices.h"
#include "game/GameCarDynamics.h"
#include "game/LadaGameMode.h"
#include "include/native_dx9_buffer_dispatch.h"
#include "recovery/game_resources.h"
#include "../lifted/Lifted_race.h"
#include <cstring>

namespace lrc::game::physical_native {
// The recovered naked entry is defined once in
// GameVehiclePhysicalRuntimeBodies.inc, inside GameVehiclePhysicalRuntime.cpp.
// This opaque declaration names that entry; it is never called as a cdecl
// function with an invented C++ parameter list.
void __cdecl Native0042c734();
}

namespace lrc::game {

namespace {
void __cdecl registerRaceFactories() {
    RegisterGameRenderModule(raceRenderModules.get<NativeGameRenderModules, 8>(),
        &raceFactories.get<NativeGameRenderModule, 0x200>());
    RegisterGameNativeConsoleProcessor(
        &raceFactories.get<NativeGameConsoleProcessor, 0x218>());
}
}

void __fastcall LoadScenePhysicalPoints0046edd8(const foundation::IniSection& section) {
    ClearGamePhysicalPoints0046ed40();
    RegisterGameCarPlayerClass(&GameCarPlayerClassServices::Required().state.ai);

    // The remaining BLK reader takes the road registry in ECX and pops the
    // selected INI section from the stack. It may return without a road file.
    using ReadRoads = void (__thiscall*)(NativeScoreRoadRegistry*, const foundation::IniSection*);
    auto& roads = GameProcessRoadGeometry::Required().Registry();
    reinterpret_cast<ReadRoads>(&lrcFn_00459f0c)(&roads, &section);
    registerRaceFactories();
    BuildAIRoadMarkup();
}

void ClearGamePhysicalPoints0046ed40() {
    ClearAIBehaviorRoadCaches(); //00450e48, same AI jump/road markup owners
    GameProcessRoadGeometry::Required().ClearTrack(); //004566a0→004565a8
    auto& classes=GameCarPlayerClassServices::Required();
    RemoveGameCarPlayerClass(&classes.state.ai); //first identity; retain Tab capacity
}

//Paired original00466bf4/00465348. The result of0068ae48 is the node
//whose+0c mesh is consumed by00464b80, not a ShaderMaterial.
void ReleasePhysicalNitroNode00465348() {
    auto& node=GameVehiclePhysicalRuntime::Required().state.nitroNode;
    auto* old=node;node=nullptr; //publish null before virtual DObject release
    if(old)ReleaseActorReference(reinterpret_cast<NativeActorReferenceObject*>(old));
}

void __fastcall ConfigurePhysicalNitroNode00466bf4(foundation::IniReader& reader) {
    auto& state=GameVehiclePhysicalRuntime::Required().state;
    reader.SelectSection("nitro");
    const char* mesh=reader.GetString("mesh",nullptr); //009c6d00 literal; used as a presence gate
    const auto scale=reader.GetPoint2("scale",{100.0f,0.0f});
    const auto zscale=reader.GetPoint2("zscale",{100.0f,0.0f});
    const float divisor=100.0f; //PE008fa7e0=42c80000
    auto* destination=state.nitroScaleRanges;
    //Keep the original live x87 divisor and store order for each pair.
    __asm {
        mov eax,destination
        fld divisor
        fld dword ptr [scale]
        fdiv st(0),st(1)
        fld dword ptr [scale+4]
        fdivrp st(2),st(0)
        fstp dword ptr [eax]
        fstp dword ptr [eax+4]
        fld divisor
        fld dword ptr [zscale]
        fdiv st(0),st(1)
        fld dword ptr [zscale+4]
        fdivrp st(2),st(0)
        fstp dword ptr [eax+8]
        fstp dword ptr [eax+12]
    }
    state.field0092a730=static_cast<float>(ScoreIniReal(reader,"noise_freq",30.0f));
    if(!mesh)return;
    auto& resources=GameVehiclePhysicalRuntime::Required().factory.Resources();
    //00466cd4 deliberately acquires the literal"nitro", not the mesh value.
    const auto lease=resources.Acquire("nitro",true);
    if(!lease)return;
    auto* model=reinterpret_cast<NativeGarageVisualResource*>(lease);
    const auto id=FindNativeGameName(*model->names,"nitro"); //00698c88, names+20
    if(id==-1||model->lodCount<1)return; //native branch leaves this resource acquired
    auto* node=GameGarageVisualServices::Required().FindNode(*model->lods[0].resource,id);
    struct NodeLease {
        NativeActorReferenceObject* value;
        ~NodeLease(){if(value)ReleaseActorReference(value);}
    } temporary{reinterpret_cast<NativeActorReferenceObject*>(node)};
    if(node)AddActorReference(temporary.value);
    auto* old=state.nitroNode;
    state.nitroNode=node;
    if(node)AddActorReference(temporary.value);
    if(old)ReleaseActorReference(reinterpret_cast<NativeActorReferenceObject*>(old));
    //The local Ptr retires before the factory resource, as00466d67..85.
    if(temporary.value){ReleaseActorReference(temporary.value);temporary.value=nullptr;}
    resources.Release(lease);
}

// Original 0042c734 takes the IniReader in ECX and returns with RET0.
// A tail jump retains its register/stack ABI and every x87 instruction/store.
__declspec(naked) void __fastcall ConfigureSceneEffects0042c734(foundation::IniReader&) {
    using physical_native::Native0042c734;
    __asm { JMP Native0042c734 }
}

void ReleaseConfiguredSceneEffects0042c8c4() {
    auto& shadows=GameVehiclePhysicalRuntime::Required().state.shadows;
    if(!shadows.enabled)return; //0042c8c4..0042c8cf,retain the enable byte
    auto& vertices=shadows.deferredVertices;
    //0042c8d0 reads entries0093095c; ECX is allocator00930960.
    if(vertices.entries)
        vertices.allocator->methods->release(vertices.allocator,vertices.entries);
    vertices.entries=nullptr;vertices.count=vertices.capacity=0;
    if(shadows.thirdTexture) {
        GameProcessMovies::Required().Textures().Release(shadows.thirdTextureId,0);
        shadows.thirdTexture=nullptr;shadows.thirdTextureId=-1;
    }
    if(shadows.secondTexture) {
        GameProcessMovies::Required().Textures().Release(shadows.secondTextureId,0);
        shadows.secondTexture=nullptr;shadows.secondTextureId=-1;
    }
    if(shadows.firstTexture) {
        GameProcessMovies::Required().Textures().Release(shadows.firstTextureId,0);
        shadows.firstTexture=nullptr;shadows.firstTextureId=-1;
    }
    if(shadows.vertexBuffer)dagor_native::dx9::ReleaseBufferResource(shadows.vertexBuffer);
    shadows.vertexBuffer=nullptr;
}

void __fastcall InitializeSceneWheelEffects004cce54(const char* filename) {
    GameProcessWheelEffects::Required().InitializeScene(filename);
}
void ReleaseSceneWheelEffects004cc518() {
    GameProcessWheelEffects::Required().ReleaseScene();
}

void ClearGamePhysicalCameras004b5858() {
    auto& catalog=GameNewGamePreviewServices::Required().state.worldObject;
    if(catalog) {
        DestroyGameTrackCameraCatalog(catalog,nullptr,1); //004aebf8,RET04
        catalog=nullptr; //004b586b,after the deleting destructor
    }
}

void __fastcall ConfigureCarDynamicsTrack004cec48(foundation::IniReader& reader) {
    auto& state=GameCarDynamicsServices::Required().state;
    //00931aec..00931b10 is the suffix of the SAME dynamics storage00931a80.
    //It is neither a paint registry nor a separately owned clip-line object.
    static_assert(offsetof(NativeCarDynamicsStorage,unknown6c)==0x6c);
    static_assert(offsetof(NativeCarDynamicsStorage,snapshot)==0x90);
    std::memset(&state.unknown6c,0,0x28); //ten original DWORD stores
    auto* mode=GameModeServices::Required().state.mode;
    if(mode->methods->current(mode)==1)return;
    const char* filename=reader.GetString("clip_scene",nullptr);
    if(!filename)return;
    NativeGameSectorTree tree;
    auto& sceneEngine = GameApplicationSceneLoadingServices::Required().engine;
    sceneEngine.InitializeSectorTree(tree);
    try {
        sceneEngine.LoadSectorTree(filename,tree,5,1);
        UpdateGameSectorTree(tree.root);
        auto* start=FindGameSectorNode(tree.root,nullptr,"Start");
        auto* finish=FindGameSectorNode(tree.root,nullptr,"Finish");
        if(start&&finish) {
            std::memcpy(&state.from,reinterpret_cast<const unsigned char*>(&start->world)+0x24,12);
            std::memcpy(&state.to,reinterpret_cast<const unsigned char*>(&finish->world)+0x24,12);
            *reinterpret_cast<unsigned char*>(&state.unknown6c)=1; //00931aec low byte
        }
    } catch(...) {
        sceneEngine.DestroySectorTree(tree);throw;
    }
    sceneEngine.DestroySectorTree(tree);
}

// The recovered owner identifies 0046a43c as the local CarPlayer class
// registration entry. The scene's section argument is unused by that entry.
void __fastcall ConfigureSceneDamage0046a43c(const foundation::IniSection&) {
    RegisterLocalCarPlayerClass();
}

// Original 00469f70 unregisters that same class identity; it does not own
// a separate road allocation or duplicate class table.
void ClearGamePhysicalRoad00469f70() {
    UnregisterLocalCarPlayerClass();
}

}
