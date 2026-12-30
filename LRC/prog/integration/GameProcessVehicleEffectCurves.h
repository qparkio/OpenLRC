#pragma once
#include "game/ScoreNativeStorage.h"
#include <memory>

namespace lrc::game {
class GameProcessFoundation;
struct NativeVehicleEffectCurvePoint { float x,y; };
struct NativeVehicleEffectCurve;
// Keep the 30 original thiscall entries in order. Effects borrow this
// interface from their parameter block and do not own the curve.
struct NativeVehicleEffectCurveMethods {
    using Curve = NativeVehicleEffectCurve;
    using Point = NativeVehicleEffectCurvePoint;
    float (__thiscall* evaluate)(Curve*, float);
    void (__thiscall* setBounds)(Curve*, float, float, float, float);
    void (__thiscall* getBounds)(Curve*, float*, float*, float*, float*);
    void (__thiscall* setScale)(Curve*, float, float);
    void (__thiscall* getScale)(Curve*, float*, float*);
    void (__thiscall* setTranslation)(Curve*, float, float);
    Point* (__thiscall* getTranslation)(Curve*, Point*);
    void (__thiscall* setCubic)(Curve*, int);
    int (__thiscall* isCubic)(Curve*);
    void (__thiscall* setMethod)(Curve*, int);
    int (__thiscall* getMethod)(Curve*);
    void (__thiscall* setOffset)(Curve*, int);
    int (__thiscall* getOffset)(Curve*);
    int (__thiscall* size)(Curve*);
    Point* (__thiscall* getPoint)(Curve*, Point*, int);
    int (__thiscall* movePoint)(Curve*, int, float, float);
    int (__thiscall* insertPoint)(Curve*, int, float, float);
    int (__thiscall* addPoint)(Curve*, float, float);
    int (__thiscall* appendPoint)(Curve*, float, float);
    void (__thiscall* erasePoint)(Curve*, int);
    void (__thiscall* clearPoints)(Curve*);
    int (__thiscall* presetCurve)(Curve*, int);
    int (__thiscall* parseCurve)(Curve*, const NativeScoreString*);
    NativeScoreString* (__thiscall* serializeCurve)(Curve*, NativeScoreString*);
    void (__thiscall* setLocks)(Curve*, unsigned);
    unsigned (__thiscall* getFlags)(Curve*);
    void (__thiscall* setView)(Curve*, float, const Point*);
    void (__thiscall* getView)(Curve*, float*, Point*);
    void (__thiscall* fitView)(Curve*, float);
    void (__thiscall* destroyCurve)(Curve*, unsigned);
};
struct NativeVehicleEffectCurve {
    const NativeVehicleEffectCurveMethods* methods;
    float minimumX,maximumX,minimumY,maximumY;
    float scaleX,scaleY,translateX,translateY;
    std::int32_t xMethod,yOffset;
    ScoreNativeTable<NativeVehicleEffectCurvePoint> points;
    ScoreNativeTable<float> cubicCoefficients;
    std::uint8_t cubic;
    std::uint8_t untouched4d[3];
    std::uint32_t flags;
    float periodYOffset;
    std::int32_t periodPointCount,periodFirstPoint;
    float viewScale,viewX,viewY;
};

// Genuine FunctionTemplate0077C300/0077CEC8 required by PBlock type10.
// No GUI/World/effect interface is published by this independent value owner.
// Returned handles have the entire original30-slot curve interface, including
// real cubic interpolation, grammar, serialization and scalar destruction.
class GameProcessVehicleEffectCurves final {
public:
    explicit GameProcessVehicleEffectCurves(GameProcessFoundation&);
    ~GameProcessVehicleEffectCurves();
    GameProcessVehicleEffectCurves(const GameProcessVehicleEffectCurves&)=delete;
    GameProcessVehicleEffectCurves& operator=(const GameProcessVehicleEffectCurves&)=delete;
    void Activate();
    void Shutdown(); //before Foundation; no deferred GUI collection is required
    bool Active() const noexcept;
    static GameProcessVehicleEffectCurves& Required();
    NativeVehicleEffectCurve* Create(); //null original raw0x6C allocation return
    NativeVehicleEffectCurve* CreateType10Default(); //+54('S'),+1C(1)
    void Destroy(NativeVehicleEffectCurve*,std::uint32_t flags=1); //+74/0077C1E4
    bool Parse(NativeVehicleEffectCurve&,const NativeScoreString&); //+58/0077CEC8
    bool SetPreset(NativeVehicleEffectCurve&,std::int32_t); //+54/0077DCA0
    float Evaluate(NativeVehicleEffectCurve&,float); //+00/0077C364
    //0077D824 constructs in fresh/uninitialized output storage. It must not
    //contain a live owned String: original construction overwrites the header.
    //The caller releases the result through its captured allocator.
    NativeScoreString* Serialize(const NativeVehicleEffectCurve&,NativeScoreString&);
    const NativeVehicleEffectCurveMethods& Methods() const noexcept;
    std::uint32_t LiveCurves() const noexcept;
    GameProcessFoundation& Foundation() noexcept; //same mathCPU/allocator cells
private:
    struct State;
    std::unique_ptr<State> state_;
};
static_assert(sizeof(NativeVehicleEffectCurveMethods)==0x78);
static_assert(sizeof(NativeVehicleEffectCurve)==0x6c);
static_assert(offsetof(NativeVehicleEffectCurve,points)==0x2c);
static_assert(offsetof(NativeVehicleEffectCurve,cubicCoefficients)==0x3c);
static_assert(offsetof(NativeVehicleEffectCurve,cubic)==0x4c);
static_assert(offsetof(NativeVehicleEffectCurve,flags)==0x50);
static_assert(offsetof(NativeVehicleEffectCurve,periodPointCount)==0x58);
static_assert(offsetof(NativeVehicleEffectCurve,viewScale)==0x60);
}
