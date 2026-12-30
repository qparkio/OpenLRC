#pragma once
#include "game/ScoreGameplayNative.h"

namespace lrc::game {
struct NativeGameEditorEnvironment;
struct NativeGameEditorRenderCallback {
    const void* methods; //00a01b1c,not published by this borrowed view
    NativeGameEditorEnvironment* environment; //+04,before/after native rendering owner
};

//The genuine0xe8 allocation made by006f8958 and constructed by006f8834.
//This is a borrowed native data view, not a controller owner or a callable
//method table. In particular its inverse/transform are NOT initialized by
//the ctor; only the identityAffine at+80 is written there. The environment
//must come from the sole009a1ed4 owner before scene callbacks are bound.
struct NativeGameEditorEnvironment {
    const void* methods; //+00,original table00a01b24
    NativeScoreTransform inverse; //+04,006f48e0 computes actual inverse
    NativeScoreTransform transform; //+34,translation+58..60
    std::uint32_t words64[2];
    float horizontalAngle; //+6c,006f48c4
    float verticalAngle; //+70,006f48c4
    float zoom; //+74,ctor1.0
    float markerPhase; //+78
    float rollAngle; //+7c
    NativeScoreTransform identityAffine; //+80,ctor writes identity
    NativeScoreVector position; //+b0,same006f48e0 producer
    NativeScoreVector flyVelocity; //+bc,ctorzero
    NativeScoreVector previousPosition; //+c8,ctor copies009a1ec8/cc/d0
    std::uint8_t flyKeys[9]; // turbo, then the eight directions
    std::uint8_t paddingDd[3];
    void* fieldE0; //+e0,ctorzero
    NativeGameEditorRenderCallback* renderCallback; //+e4,owns8 bytes captured from current009b6a38
};
//006f48e0 updates defaultPosition when the actual controller cell is null.
//The references must be the sole environment owner's cells; this view does
//not introduce another nullable controller or another set of coordinates.
struct NativePhysicalSceneEnvironmentState {
    NativeGameEditorEnvironment*& controller; //009a1ed4
    NativeScoreVector& defaultPosition; //009a1ec8/cc/d0
    void SetPositionAndInverse(NativeScoreVector position) const;
};
}
static_assert(sizeof(lrc::game::NativeGameEditorRenderCallback)==8);
static_assert(sizeof(lrc::game::NativeGameEditorEnvironment)==0xe8);
static_assert(offsetof(lrc::game::NativeGameEditorEnvironment,inverse)==0x04);
static_assert(offsetof(lrc::game::NativeGameEditorEnvironment,transform)==0x34);
static_assert(offsetof(lrc::game::NativeGameEditorEnvironment,horizontalAngle)==0x6c);
static_assert(offsetof(lrc::game::NativeGameEditorEnvironment,verticalAngle)==0x70);
static_assert(offsetof(lrc::game::NativeGameEditorEnvironment,identityAffine)==0x80);
static_assert(offsetof(lrc::game::NativeGameEditorEnvironment,position)==0xb0);
static_assert(offsetof(lrc::game::NativeGameEditorEnvironment,previousPosition)==0xc8);
static_assert(offsetof(lrc::game::NativeGameEditorEnvironment,markerPhase)==0x78);
static_assert(offsetof(lrc::game::NativeGameEditorEnvironment,flyVelocity)==0xbc);
static_assert(offsetof(lrc::game::NativeGameEditorEnvironment,flyKeys)==0xd4);
static_assert(offsetof(lrc::game::NativeGameEditorEnvironment,fieldE0)==0xe0);
static_assert(offsetof(lrc::game::NativeGameEditorEnvironment,renderCallback)==0xe4);
