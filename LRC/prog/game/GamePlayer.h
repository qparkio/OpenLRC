#pragma once

#include "scoreholder_native.h"
#include "integration/GameLocalizationBridge.h"
#include "recovery/foundation_global_names.h"

struct NativeScoreTransform;
struct NativeScoreVector;
struct NativeActorAnimationGraph;
struct NativeActorAnimationDirector;
struct NativeActorAnimationState;
struct NativeActorPresentationData;
struct NativeActorBoundsResult;
struct NativeActorGeometryNode;
struct NativeActorGeometryTree;
struct NativeActorSceneResource;
struct NativeActorGeometryController;
struct NativeActorDestructionObserver;
struct NativeActorBeforeBlend;
struct NativeActorEngineChannelMethods;

// Observed character slots. Its concrete resource owner supplies the methods.
struct NativeGamePlayerActorMethods {
    NativeActorBoundsResult* (__thiscall* bounds)(NativeGamePlayerActor*, NativeActorBoundsResult*); //+00
    std::uint32_t (__thiscall* cullingStatus)(NativeGamePlayerActor*); //+04,0059da3c RET0
    void (__thiscall* getPresentation)(NativeGamePlayerActor*, NativeActorPresentationData*); //+08
    void (__thiscall* submit)(NativeGamePlayerActor*, std::uint32_t); //+0c
    std::uint32_t (__thiscall* hasReferences)(NativeGamePlayerActor*); //+10,00424e30 RET0
    std::int32_t (__thiscall* setReferences)(NativeGamePlayerActor*, std::int32_t); //+14,00772858 RET4
    void (__thiscall* release)(NativeGamePlayerActor*); //+18,00424e40 RET0
    void (__thiscall* setBasis)(NativeGamePlayerActor*, const NativeScoreVector*, const NativeScoreVector*, const NativeScoreVector*); //+1c
    void (__thiscall* setTransform)(NativeGamePlayerActor*, const NativeScoreTransform*); // +20
    void (__thiscall* setPosition)(NativeGamePlayerActor*, const NativeScoreVector*); // +24
    void (__thiscall* setAngles)(NativeGamePlayerActor*, float, float, float); // +28
    void (__thiscall* getTransform)(NativeGamePlayerActor*, NativeScoreTransform*); //+2c
    NativeScoreVector* (__thiscall* evaluatePosition)(NativeGamePlayerActor*, NativeScoreVector*, std::uint8_t); //+30
    void (__thiscall* getPosition)(NativeGamePlayerActor*, NativeScoreVector*); //+34, RET4
    void (__thiscall* setVisible)(NativeGamePlayerActor*, std::uint8_t); // +38
    void (__thiscall* setPresentation)(NativeGamePlayerActor*, const NativeActorPresentationData*); // +3c, 00424fc0/0059d8e4 RET4
    std::uint32_t (__thiscall* setAnimation)(NativeGamePlayerActor*, const char*); // +40
    NativeActorGeometryNode* (__thiscall* findGeometryNode)(NativeGamePlayerActor*, const char*, std::uint8_t); //+44
    NativeActorGeometryTree* (__thiscall* geometryTree)(NativeGamePlayerActor*); //+48
    NativeActorAnimationGraph* (__thiscall* animationGraph)(NativeGamePlayerActor*); // +4c
    NativeActorAnimationState* (__thiscall* animationState)(NativeGamePlayerActor*); // +50
    NativeActorAnimationDirector* (__thiscall* animationDirector)(NativeGamePlayerActor*); // +54
    void (__thiscall* advance)(NativeGamePlayerActor*, float); //+58
    void (__thiscall* invalidate)(NativeGamePlayerActor*); //+5c
    void (__thiscall* synchronize)(NativeGamePlayerActor*); //+60
    void (__thiscall* cull)(NativeGamePlayerActor*, std::uint8_t); //+64
    void (__thiscall* prepare)(NativeGamePlayerActor*, std::uint32_t); //+68,0059df60/0042529c RET4
    void (__thiscall* render)(NativeGamePlayerActor*, std::uint32_t); //+6c
    void (__thiscall* secondaryRender)(NativeGamePlayerActor*, std::uint32_t); //+70
    std::uint32_t (__thiscall* buildCharacter)(NativeGamePlayerActor*, float, float, float,
        NativeActorSceneResource*, const NativeActorGeometryTree*, NativeActorAnimationGraph*, std::uint8_t); //+74 RET1c
    std::uint32_t (__thiscall* load)(NativeGamePlayerActor*, const char*, std::uint32_t, std::uint8_t); // +78
    std::uint32_t (__thiscall* loadAnimations)(NativeGamePlayerActor*, const char*); // +7c
    void (__thiscall* addEventHandler)(NativeGamePlayerActor*, std::int32_t, const NativeActorEngineChannelMethods**); //+80
    void (__thiscall* removeEventHandler)(NativeGamePlayerActor*, std::int32_t, const NativeActorEngineChannelMethods**); //+84
    void (__thiscall* setBeforeBlend)(NativeGamePlayerActor*, NativeActorBeforeBlend*, void*); //+88
    void (__thiscall* originTargets)(NativeGamePlayerActor*, NativeScoreVector*, NativeScoreVector*); //+8c
    NativeGamePlayerActor* (__thiscall* clone)(NativeGamePlayerActor*, std::uint8_t); //+90,005a2134 RET4
    void (__thiscall* resetAnimation)(NativeGamePlayerActor*); //+94
    void (__thiscall* distances)(NativeGamePlayerActor*, float, float); //+98
    NativeActorSceneResource* (__thiscall* sceneResource)(NativeGamePlayerActor*); //+9c,00595d90 RET0
    std::uint32_t (__thiscall* setSceneResource)(NativeGamePlayerActor*, NativeActorSceneResource*, std::uint8_t); //+a0
    NativeActorGeometryController* (__thiscall* geometryController)(NativeGamePlayerActor*); //+a4
    void (__thiscall* setGeometryController)(NativeGamePlayerActor*, NativeActorGeometryController*); //+a8
    NativeActorDestructionObserver* (__thiscall* observer)(NativeGamePlayerActor*); //+ac
    void (__thiscall* setObserver)(NativeGamePlayerActor*, NativeActorDestructionObserver*); //+b0
    void (__thiscall* destroy)(NativeGamePlayerActor*, std::uint32_t); // +b4
};
struct NativeGamePlayerActor { const NativeGamePlayerActorMethods* methods; };
static_assert(offsetof(NativeGamePlayerActorMethods, release) == 0x18);
static_assert(offsetof(NativeGamePlayerActorMethods, setVisible) == 0x38);
static_assert(offsetof(NativeGamePlayerActorMethods, getPosition) == 0x34);
static_assert(offsetof(NativeGamePlayerActorMethods, animationGraph) == 0x4c);
static_assert(offsetof(NativeGamePlayerActorMethods, animationState) == 0x50);
static_assert(offsetof(NativeGamePlayerActorMethods, load) == 0x78);
static_assert(offsetof(NativeGamePlayerActorMethods, loadAnimations) == 0x7c);
static_assert(offsetof(NativeGamePlayerActorMethods, destroy) == 0xb4);
static_assert(sizeof(NativeGamePlayerActorMethods) == 0xb8);

namespace lrc::game {

extern const char* playerModeNames[11];   // 008fbf84
extern const char* playerStatusNames[7]; // 0092aae0
const char* __fastcall PlayerModeName(std::int32_t); // 004fd020

// Required lifetime services of the actual player. The global-name owner is
// borrowed by reference because native destruction reloads009322e4 per handle.
class GamePlayerServices {
public:
    GamePlayerServices(foundation::GlobalNameMap*& names, GameLocalizationBridge& localization) noexcept
        : names(names), localization(localization) {}
    ~GamePlayerServices();
    void Activate();
    void Deactivate() noexcept;
    static GamePlayerServices& Required();

    foundation::GlobalNameMap*& names;
    GameLocalizationBridge& localization;
};

}
