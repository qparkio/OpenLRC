#pragma once
#include "game/ScoreGameplayNative.h"
#include "game/scoreholder_native.h"
#include "GameFoundationBridge.h"
#include "GameTrackCamera.h"
#include "GameProcessFoundation.h"
#include "GameNativeModules.h"
#include "GameNativeConsoleProcessors.h"
#include "GameGarageTextureCapture.h"
#include "core/ConsoleDisplay.h"
#include "native_shader_script.h"
#include <list>

namespace lrc::game {
class GamePortalVisibilityServices;
struct NativeGamePortalVisibilityTag;
struct NativeGamePortalComplex;
struct NativeGamePortalSector;
struct NativeGamePortal;
struct NativeGameCamera;
struct NativeGameSectorGeometry;
class GamePhysicalMaterialViews;
// The allocation used by scene flares is8bytes. Only this deleting slot
// belongs to9f4d08;9f4d0c starts another owner's table.
struct NativeGamePortalVisibilityTagMethods {
    void (__thiscall* destroy)(NativeGamePortalVisibilityTag*,std::uint32_t);
};
struct NativeGamePortalVisibilityTag {
    const NativeGamePortalVisibilityTagMethods* methods;
    std::int32_t visibilityCount; //+04, assigned by the shared portal traversal
};
struct NativeGamePortalEdge {
    std::int32_t vertexIndices[2],faceIndices[2];
    float plane[3];
};
struct NativeGamePortalFace {
    NativeScoreBoundingBox bounds;
    std::int32_t edgeIndices[3];
    float plane[3];
    float offset;
    NativeScoreVector normal;
    std::uint32_t surface;
    std::uint8_t reversed;
    std::uint8_t untouched45[3];
};
struct NativeGamePortalSectorGeometry {
    ScoreNativeTable<NativeGamePortalEdge> edges;
    ScoreNativeTable<NativeGamePortalFace> faces;
    std::int32_t group;
};
struct NativeGamePortalSector {
    NativeGamePortalComplex* owner;
    NativeGamePortalSectorGeometry* geometry;
    NativeScoreBoundingBox bounds;
    std::int32_t firstTriangle,triangleCount;
    ScoreNativeTable<std::int32_t> portalIndices;
    ScoreNativeTable<NativeGamePortalVisibilityTag*> tags;
    std::uint8_t visible;
    std::uint8_t previousVisible, padding[2];
};
struct NativeGamePortalPoint2 {float x,y;};
struct NativeGamePortal {
    NativeGamePortalSector* sectors[2];
    ScoreNativeTable<NativeScoreVector> points,viewPoints,clippedPoints;
    ScoreNativeTable<NativeGamePortalPoint2> projectedPoints,clippedProjectedPoints;
    NativeScoreVector normal;
    std::uint8_t enabled;
    std::uint8_t untouched65[3];
    NativeScoreBoundingBox bounds;
    float projectedBounds[4];
};
struct NativeGamePortalQuery;
struct NativeGamePortalQueryMethods {
    void (__thiscall* drawSectors)(NativeGamePortalQuery*, ScoreNativeTable<std::uint32_t>*, int);
    void (__thiscall* drawPortals)(NativeGamePortalQuery*, const std::uint32_t*, int);
    void (__thiscall* drawSector)(NativeGamePortalQuery*, int);
    void (__thiscall* drawSectorPortals)(NativeGamePortalQuery*, int);
    void (__thiscall* drawPortal)(NativeGamePortalQuery*, int);
    void (__thiscall* getPortal)(NativeGamePortalQuery*, ScoreNativeTable<NativeScoreVector>*, NativeScoreVector*, int);
    int (__thiscall* portalCount)(NativeGamePortalQuery*);
};
struct NativeGamePortalQuery {const NativeGamePortalQueryMethods* methods;};
struct NativeGamePortalComplexMethods {
    void (__thiscall* destroy)(NativeGamePortalComplex*); //006b5d18,RET0
    std::int32_t (__thiscall* findSector)(NativeGamePortalComplex*,float,float,float); //006b5d88,RET0c
    void (__thiscall* bindTag)(NativeGamePortalComplex*,NativeGamePortalVisibilityTag*,std::int32_t); //006b6064,RET08
    void (__thiscall* removeTag)(NativeGamePortalComplex*,NativeGamePortalVisibilityTag*); //006b6154,RET04
    NativeGamePortalQuery* (__thiscall* query)(NativeGamePortalComplex*); //006a8f60,self+04
};
struct NativeGamePortalTriangle {std::uint16_t indices[3];};
struct NativeGamePortalComplex {
    const NativeGamePortalComplexMethods* methods;
    NativeGamePortalQuery query;
    ScoreNativeTable<NativeGamePortalSector*> sectors;
    ScoreNativeTable<std::int32_t> portalIndices;
    ScoreNativeTable<NativeScoreVector> points;
    ScoreNativeTable<NativeGamePortalTriangle> triangles;
};
// One contiguous native storage record for009a1590..009a1693. Consumers borrow
// the same record; the constructor initializes only the original CRT fields.
struct NativeGamePortalRegistrationMethods {
    void (__thiscall* inside)(const NativeGamePortalRegistrationMethods**, NativeGamePortalVisibilityTag*,
                              NativeGamePortalSector*);
    void (__thiscall* outside)(const NativeGamePortalRegistrationMethods**, NativeGamePortalVisibilityTag*);
};
struct NativeGamePortalVisibilityStorage {
    ScoreNativeTable<NativeGamePortalSector*> sectors; //+00
    ScoreNativeTable<std::int32_t> portalIndices,freePortalIndices; //+10,+20
    ScoreNativeTable<NativeGamePortalSector*> visibleSectors; //+30
    ScoreNativeTable<NativeGamePortal*> portals; //+40
    ScoreNativeTable<NativeGamePortalVisibilityTag*> tags; //+50
    ScoreNativeTable<NativeGamePortalComplex*> complexes; //+60
    std::uint8_t drawDebug,untouched71[3]; //+70
    std::uint8_t outsideVisibility,untouched75[3]; //+74
    std::uint8_t previousOutsideVisibility,untouched79[3]; //+78
    NativeGameRenderModule* renderModule; //+7c
    NativeGameConsoleProcessor* consoleProcessor; //+80
    ScoreNativeTable<NativeGamePortalSector*> traversalScratch,clipScratch; //+84,+94
    std::uint32_t fieldA4;
    float scaleX,scaleY,nearPlane; //+a8,+ac,+b0
    NativeScoreTransform transform; //+b4
    NativeScoreVector position; //+e4
    const NativeGamePortalRegistrationMethods* tagClassifier; //+f0,inline one-word callback object
    NativeGameModule* module; //+f4
    std::uint32_t fieldF8,fieldFC;
    std::uint8_t restrictOutsideTags,untouched101[3];
};
struct NativeGamePortalVisibilityState {
    NativeGamePortalVisibilityStorage& registry;
    std::uint32_t& meshOrder; //0092d244, native branches read only the low byte
    const dagor_native::shaders::ShaderAffineMatrix& identity; //009787c8, 48-byte TMatrix
    NativeGameCamera& camera; //009799c0
    NativeGameRenderModules& renderModules; //009a1488
    dagor_native::dx9::InitializingDriver*& driver; //009b560c
};
class GamePortalVisibilityServices final {
public:
    GamePortalVisibilityServices(NativeGamePortalVisibilityState,GameProcessFoundation&,
        console::ConsoleDisplayState&,console::ConsoleFormatApi,GamePhysicalMaterialViews&) noexcept;
    ~GamePortalVisibilityServices();
    void Activate();
    void Deactivate() noexcept;
    static GamePortalVisibilityServices& Required();
    void RegisterExit(void (__cdecl*)());
    NativeGamePortalVisibilityState state;
    GameProcessFoundation& process;
    console::ConsoleDisplayState& console;
    console::ConsoleFormatApi consoleFormatting;
    GamePhysicalMaterialViews& materials;
private:
    std::list<void (__cdecl*)()> exits_;
};
const NativeGamePortalVisibilityTagMethods& GamePortalVisibilityTagMethods();
void __fastcall DestroyGamePortalVisibilityTag(NativeGamePortalVisibilityTag*,void*,std::uint32_t); //0065c208,RET04
void __fastcall BindGamePortalVisibilityTag(NativeGamePortalVisibilityTag*,
    const NativeScoreVector* position,float radius,const NativeScoreBoundingBox*); //006abe94,RET08
//Actual0089773e triangle registration; this is NOT the sphere-only006abe94.
//The stack begins with radius and the object's actual+18 bounding-box pointer.
//Tabs borrow the original
//serialized vertices/three-DWORD triangles for this synchronous call only.
void __fastcall RegisterGamePortalVisibilityTagGeometry(NativeGamePortalVisibilityTag*,
    const NativeScoreVector* position,float radius,const NativeScoreBoundingBox*,
    const ScoreNativeTable<NativeScoreVector>* vertices,
    const ScoreNativeTable<std::array<std::uint32_t,3>>* triangles,
    std::uint8_t includeSphere); //006ab8f0,ECX/EDX +five stackargs,RET14
void __fastcall UnregisterGamePortalVisibilityTag(NativeGamePortalVisibilityTag*); //006ac024,RET0
//Actual0042EF68..80 passes view009799CC in ECX and position009799C0 in
//EDX, then scaleX/scaleY/nearPlane/source query on the stack. This is the same
//canonical registry's recovered006B1C3C, not a second camera/frustum owner.
void __fastcall SetGamePortalCameraFrustum(const NativeScoreTransform*,
    const NativeScoreVector*,float scaleX,float scaleY,float nearPlane,
    const NativeGamePortalQuery* source); //006b1c3c,RET10
void InitializeGamePortalVisibilityStorage(); //006b6fb8,original nine CRT captures/exits
void RegisterGamePortalVisibilityModule(); //006b5cd0,shared native module registry
void ClearGamePortalVisibility(); //006ab704
NativeGamePortalComplex* __fastcall LoadNativeGamePortalVisibility(NativeCameraInput*); //006b06b4,RET0
NativeGamePortalComplex* LoadGamePortalVisibility(foundation::ByteInput&);
//The level loader keeps this actual framed VFS owner. Its relative seek
//must not require a second World just to reach the same input descriptor.
NativeGamePortalComplex* LoadGamePortalVisibility(foundation::FileInput&);
NativeGamePortalComplex* __fastcall CreateGamePortalVisibilityComplex(NativeGameSectorGeometry*); //006ac0ac
void __fastcall DestroyGamePortalVisibilityComplex(NativeGamePortalComplex*); //006b5d18
void __fastcall DeleteGamePortalVisibilityComplex(NativeGamePortalComplex*,void*,std::uint32_t); //006a8900,RET04
const NativeGamePortalComplexMethods& GamePortalVisibilityComplexMethods();
}
static_assert(sizeof(lrc::game::NativeGamePortalVisibilityTag)==8);
static_assert(sizeof(dagor_native::shaders::ShaderAffineMatrix)==48);
static_assert(offsetof(lrc::game::NativeGamePortalVisibilityTag,visibilityCount)==4);
static_assert(sizeof(lrc::game::NativeGamePortalVisibilityTagMethods)==4);
static_assert(sizeof(lrc::game::NativeGamePortalEdge)==0x1c);
static_assert(sizeof(lrc::game::NativeGamePortalFace)==0x48);
static_assert(sizeof(lrc::game::NativeGamePortalSectorGeometry)==0x24);
static_assert(sizeof(lrc::game::NativeGamePortalSector)==0x4c);
static_assert(offsetof(lrc::game::NativeGamePortalSector,portalIndices)==0x28);
static_assert(offsetof(lrc::game::NativeGamePortalSector,tags)==0x38);
static_assert(offsetof(lrc::game::NativeGamePortalSector,visible)==0x48);
static_assert(sizeof(lrc::game::NativeGamePortal)==0x90);
static_assert(offsetof(lrc::game::NativeGamePortal,bounds)==0x68);
static_assert(sizeof(lrc::game::NativeGamePortalComplex)==0x48);
static_assert(sizeof(lrc::game::NativeGamePortalVisibilityStorage)==0x104);
static_assert(offsetof(lrc::game::NativeGamePortalVisibilityStorage,complexes)==0x60);
static_assert(offsetof(lrc::game::NativeGamePortalVisibilityStorage,renderModule)==0x7c);
static_assert(offsetof(lrc::game::NativeGamePortalVisibilityStorage,traversalScratch)==0x84);
static_assert(offsetof(lrc::game::NativeGamePortalVisibilityStorage,transform)==0xb4);
static_assert(offsetof(lrc::game::NativeGamePortalVisibilityStorage,tagClassifier)==0xf0);
static_assert(offsetof(lrc::game::NativeGamePortalVisibilityStorage,module)==0xf4);
