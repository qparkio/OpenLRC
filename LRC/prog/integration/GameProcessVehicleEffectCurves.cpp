#include "GameProcessVehicleEffectCurves.h"
#include "GameProcessFoundation.h"
#include "game/ScoreNativeString.h"
#include "memory/MathCpuDispatch.h"
#include "memory/MathArctangent.h"
#include "memory/MathTangent.h"
#include "NumericConversion.h"
#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <cstring>
#include <new>
#include <stdexcept>
#include <vector>

namespace lrc::game {
namespace {
GameProcessVehicleEffectCurves* activeCurves=nullptr;
NativeScoreAllocator* CurrentStrings() {
    return lrc_score_host::stringAllocator?lrc_score_host::stringAllocator:
        lrc_score_host::requiredStringAllocator();
}
template<class T> void CheckTab(const ScoreNativeTable<T>& tab) {
    if(!tab.allocator||tab.count<0||tab.capacity<tab.count||
        (!tab.entries&&(tab.count||tab.capacity))||
        (tab.entries&&tab.capacity!=static_cast<std::int32_t>(
            tab.allocator->methods->blockSize(tab.allocator,tab.entries)/sizeof(T))))
        throw std::logic_error("Invalid captured native FunctionTemplate Tab");
}
float NativeMath(float input,bool tangent) {
    auto& classification=GameProcessVehicleEffectCurves::Required().Foundation().MathCpuClassification();
    if(lrc::math::SelectMathBackend(classification)==lrc::math::MathBackend::Initialize)
        lrc::math::InitializeMathCpu(classification);
    std::uint32_t words;std::memcpy(&words,&input,4);
    const auto simd=lrc::math::SelectMathBackend(classification)==lrc::math::MathBackend::Simd;
    words=tangent?(simd?lrc::math::TanFloatSimd(words):lrc::math::TanFloatBaseline(words)):
        (simd?lrc::math::AtanFloatSimd(words):lrc::math::AtanFloatBaseline(words));
    std::memcpy(&input,&words,4);return input;
}
float __cdecl curveAtan(float input){return NativeMath(input,false);}
float __cdecl curveTan(float input){return NativeMath(input,true);}
using Curve = NativeVehicleEffectCurve;
using Point = NativeVehicleEffectCurvePoint;
constexpr unsigned splineDirty = 0x10000, periodDirty = 0x20000;
constexpr unsigned pointsChanged = splineDirty | periodDirty;
constexpr unsigned lockX = 1, lockY = 2, lockScale = 8, lockMethod = 0x20;
constexpr unsigned lockNodes = 0x40, lockCubic = 0x80;
constexpr int clampX = 0, extrapolate = 1, periodic = 2, mirror = 3;
constexpr float minimumPeriod = 1.e-5f;

void __fastcall setLocks(Curve* curve, void*, unsigned bits) {
    curve->flags = (curve->flags & 0xffff0000u) | (bits & 0xffffu);
}
unsigned __fastcall getFlags(Curve* curve, void*) { return curve->flags; }

void trimPoints(Curve& curve, float left, float right) {
    auto& points = curve.points;
    int kept = 0;
    for (int i = 0; i < points.count; ++i) {
        const auto p = points.entries[i];
        if (p.x >= left && p.x <= right) points.entries[kept++] = p;
    }
    points.count = kept;
}

void __fastcall setBounds(Curve* curve, void*, float x0, float x1, float y0, float y1) {
    const auto flags = curve->flags;
    if ((flags & (lockX | lockY)) == (lockX | lockY)) return;
    if (!(x1 >= x0)) x1 = x0;
    if (y0 > y1) y1 = y0;
    if (!(flags & lockX)) {
        curve->minimumX = x0;
        curve->maximumX = x1;
    }
    if (!(flags & lockY)) {
        curve->minimumY = y0;
        curve->maximumY = y1;
    }
    if (curve->xMethod != extrapolate) trimPoints(*curve, x0, x1);
    curve->flags |= pointsChanged;
}

void __fastcall getBounds(Curve* curve, void*, float* x0, float* x1, float* y0, float* y1) {
    *x0 = curve->minimumX;
    *x1 = curve->maximumX;
    *y0 = curve->minimumY;
    *y1 = curve->maximumY;
}
void __fastcall setScale(Curve* curve, void*, float x, float y) {
    if (curve->flags & lockScale) return;
    curve->scaleX = x > 0 ? x : 0;
    curve->scaleY = y > 0 ? y : 0;
}
void __fastcall getScale(Curve* curve, void*, float* x, float* y) {
    *x = curve->scaleX;
    *y = curve->scaleY;
}
void __fastcall setTranslation(Curve* curve, void*, float x, float y) {
    curve->translateX = x;
    curve->translateY = y;
}
Point* __fastcall getTranslation(Curve* curve, void*, Point* result) {
    *result = {curve->translateX, curve->translateY};
    return result;
}
void __fastcall setCubic(Curve* curve, void*, int value) {
    const bool enabled = (value & 0xff) != 0;
    if ((curve->flags & lockCubic) || (curve->cubic != 0) == enabled) return;
    curve->cubic = enabled;
    curve->flags |= splineDirty;
}
int __fastcall isCubic(Curve* curve, void*) { return curve->cubic; }
void __fastcall setMethod(Curve* curve, void*, int method) {
    if ((curve->flags & lockMethod) || curve->xMethod == method) return;
    curve->xMethod = method;
    if (method == extrapolate) return;
    trimPoints(*curve, curve->minimumX, curve->maximumX);
    curve->flags |= pointsChanged;
}
int __fastcall getMethod(Curve* curve, void*) { return curve->xMethod; }
void __fastcall setOffset(Curve* curve, void*, int value) {
    if ((curve->flags & lockMethod) || curve->yOffset == value) return;
    curve->yOffset = value;
    curve->flags |= pointsChanged;
}
int __fastcall getOffset(Curve* curve, void*) { return curve->yOffset; }
int __fastcall size(Curve* curve, void*) { return curve->points.count; }
Point* __fastcall getPoint(Curve* curve, void*, Point* point, int index) {
    *point = unsigned(index) < unsigned(curve->points.count) ? curve->points.entries[index] : Point{};
    return point;
}
void __fastcall erasePoint(Curve* curve, void*, int index) {
    if ((curve->flags & lockNodes) || unsigned(index) >= unsigned(curve->points.count)) return;
    curve->points.erase(index);
    curve->flags |= pointsChanged;
}
void __fastcall clearPoints(Curve* curve, void*) {
    if (curve->flags & lockNodes) return;
    curve->points.release();
    curve->flags |= splineDirty;
}
bool inside(const Curve& curve, float x) {
    return curve.xMethod == extrapolate || (x >= curve.minimumX && x <= curve.maximumX);
}
bool ordered(const Curve& curve, int i, float x) {
    const auto& points = curve.points;
    return (i == 0 || x > points.entries[i - 1].x)
        && (i + 1 == points.count || x < points.entries[i + 1].x);
}

int __fastcall movePoint(Curve* curve, void*, int index, float x, float y) {
    if ((curve->flags & lockNodes) || unsigned(index) >= unsigned(curve->points.count)) return -1;
    if (!inside(*curve, x)) return index;
    // Dragging a node past a neighbour removes it in the curve editor.
    if (!ordered(*curve, index, x)) {
        erasePoint(curve, nullptr, index);
        return -1;
    }
    curve->points.entries[index] = {x, y};
    curve->flags |= pointsChanged;
    return index;
}

int __fastcall insertPoint(Curve* curve, void*, int index, float x, float y) {
    if ((curve->flags & lockNodes) || !inside(*curve, x)) return -1;
    auto& points = curve->points;
    const Point value{x, y};
    if (index >= points.count) {
        index = points.append(value);
    } else {
        index = lrc_score_host::insertArray(reinterpret_cast<void**>(&points.entries),
            &points.capacity, &points.count, points.allocator, (std::max)(index, 0), 1, sizeof(Point), &value, 8);
    }
    if (index < 0) throw std::bad_alloc();
    if (!ordered(*curve, index, x)) {
        erasePoint(curve, nullptr, index);
        return -1;
    }
    curve->flags |= pointsChanged;
    return index;
}
int __fastcall appendPoint(Curve* curve, void*, float x, float y) {
    return insertPoint(curve, nullptr, curve->points.count, x, y);
}
int __fastcall addPoint(Curve* curve, void*, float x, float y) {
    return appendPoint(curve, nullptr, x, y);
}

void __fastcall setView(Curve* curve, void*, float scale, const Point* origin) {
    curve->viewScale = (std::max)(.01f, scale);
    curve->viewX = std::abs(origin->x) < .001f ? 0 : origin->x;
    curve->viewY = std::abs(origin->y) < .001f ? 0 : origin->y;
}
void __fastcall getView(Curve* curve, void*, float* scale, Point* origin) {
    *scale = curve->viewScale;
    *origin = {curve->viewX, curve->viewY};
}
void __fastcall fitView(Curve* curve, void*, float padding) {
    double left = curve->minimumX, right = curve->maximumX;
    double bottom = curve->minimumY, top = curve->maximumY;
    if (curve->points.count > 1) {
        const auto* points = curve->points.entries;
        left = right = points[0].x;
        bottom = top = points[0].y;
        for (int i = 1; i < curve->points.count; ++i) {
            left = (std::min)(left, double(points[i].x));
            right = (std::max)(right, double(points[i].x));
            bottom = (std::min)(bottom, double(points[i].y));
            top = (std::max)(top, double(points[i].y));
        }
        // Include a nearby bound without zooming out for distant limits.
        const float width = float(right - left);
        const double height = top - bottom;
        if (left > curve->minimumX && left - curve->minimumX < width) left = curve->minimumX;
        if (right < curve->maximumX && curve->maximumX - right < width) right = curve->maximumX;
        if (bottom > curve->minimumY && bottom - curve->minimumY < height) bottom = curve->minimumY;
        if (top < curve->maximumY && curve->maximumY - top < height) top = curve->maximumY;
    }
    const double extent = (std::max)(right - left, top - bottom);
    double margin = (std::max)(padding, 0.f);
    if (extent + margin < minimumPeriod) margin += minimumPeriod;
    const double scale = 1 / (extent + margin);
    const Point origin{float(-left * scale), float(-bottom * scale)};
    setView(curve, nullptr, float(scale), &origin);
}

// Periodic evaluation uses the subset of nodes inside the horizontal
// bounds. Mirror mode reflects X, while the optional Y shift keeps its sign.
void selectPeriod(Curve& curve) {
    const auto* points = curve.points.entries;
    int first = 0, last = curve.points.count - 1;
    if (double(curve.maximumX) - curve.minimumX < minimumPeriod) last = -1;
    while (first < last && curve.minimumX > points[first].x) ++first;
    while (last > 0 && curve.maximumX < points[last].x) --last;
    curve.periodFirstPoint = first;
    curve.periodPointCount = (std::max)(last - first + 1, 0);
    curve.periodYOffset = curve.yOffset && curve.periodPointCount
        ? points[last].y - points[first].y : 0;
}

// A cubic interval needs two neighbours outside its endpoints. Continue the
// end slope in extrapolation mode or repeat nodes from the adjacent period.
Point sampleNode(const Curve& curve, int i) {
    const int count = curve.points.count;
    const auto* points = curve.points.entries;
    if (!count) return {};
    if (count == 1) return points[0];
    if (curve.xMethod == periodic && curve.periodPointCount > 0) {
        const int n = curve.periodPointCount;
        int periods = i / n;
        int local = i % n;
        if (local < 0) {
            local += n;
            --periods;
        }
        const auto node = points[curve.periodFirstPoint + local];
        const double span = double(curve.maximumX) - curve.minimumX;
        return {float(node.x + span * periods), float(node.y - double(curve.periodYOffset) * periods)};
    }
    if (i >= 0 && i < count) return points[i];
    const bool left = i < 0;
    const Point end = left ? points[0] : points[count - 1];
    const int steps = (i == -1 || i == count) ? 1 : 2;
    if (curve.xMethod == extrapolate) {
        const Point prev = left ? points[1] : points[count - 2];
        return {float((steps + 1.) * end.x - double(steps) * prev.x),
                float((steps + 1.) * end.y - double(steps) * prev.y)};
    }
    return {left ? curve.minimumX - steps : curve.maximumX + steps, end.y};
}

float bisector(float a, float b) {
    return curveTan(float(.5 * curveAtan(a) + .5 * curveAtan(b)));
}

void buildSpline(Curve& curve) {
    const int count = curve.points.count;
    if (count >= int(INT32_MAX / (4 * sizeof(float)))) throw std::bad_alloc();
    auto& coefficients = curve.cubicCoefficients;
    const int required = 4 * (count + 1);
    if (coefficients.capacity < required) {
        auto* heap = coefficients.allocator;
        auto* storage = static_cast<float*>(heap->methods->reallocate(
            heap, coefficients.entries, required * sizeof(float)));
        if (!storage) throw std::bad_alloc();
        coefficients.entries = storage;
        coefficients.capacity = int(heap->methods->blockSize(heap, storage) / sizeof(float));
    }
    coefficients.count = required;
    for (int i = 0; i <= count; ++i) {
        const auto a = sampleNode(curve, i - 2);
        const auto b = sampleNode(curve, i - 1);
        const auto c = sampleNode(curve, i);
        const auto d = sampleNode(curve, i + 1);
        const double x = double(c.x) - b.x, y = double(c.y) - b.y;
        const double dx = (double(d.x) - b.x) - x, dy = (double(d.y) - b.y) - y;
        const float left = float((double(b.y) - a.y) / (double(b.x) - a.x));
        const float middle = float(y / x);
        const float right = float(dy / dx);
        const double start = bisector(left, middle);
        const double end = bisector(middle, right);
        // Interval lengths are rounded to storage precision before fitting.
        const double width = float(x);
        const double slope = double(float(y)) / width;
        auto* polynomial = coefficients.entries + 4 * i;
        polynomial[0] = float(((start + end - (slope + slope)) / width) / width);
        polynomial[1] = float((3 * slope - ((start + start) + end)) / width);
        polynomial[2] = float(start);
        polynomial[3] = b.y;
    }
}

void prepareCurve(Curve& curve) {
    if ((curve.flags & periodDirty) && (curve.xMethod == periodic || curve.xMethod == mirror))
        selectPeriod(curve);
    if (!(curve.flags & splineDirty)) return;
    if (curve.cubic) buildSpline(curve);
    else curve.cubicCoefficients.release();
    curve.flags &= ~splineDirty;
}

double sampleCurve(Curve& curve, float x) {
    const int count = curve.points.count;
    if (!count) return 0;
    if (count == 1) return curve.points.entries[0].y;
    prepareCurve(curve);
    float offset = 0;
    const double lo = curve.minimumX, hi = curve.maximumX;
    if (curve.xMethod == clampX) {
        x = (std::min)((std::max)(x, curve.minimumX), curve.maximumX);
    } else if (curve.xMethod == periodic || curve.xMethod == mirror) {
        const double width = hi - lo;
        if (width < minimumPeriod) {
            x = curve.minimumX;
        } else {
            double periods = 0;
            if (x < lo) periods = std::floor((hi - x) / width);
            else if (x > hi) periods = -std::floor((x - lo) / width);
            x = float(x + periods * width);
            offset = float(periods * curve.periodYOffset);
            x = (std::min)((std::max)(x, curve.minimumX), curve.maximumX);
            if (curve.xMethod == mirror && (TruncateToInt(periods) & 1))
                x = float((lo + hi) - x);
        }
    }

    int left = -1, right = count;
    while (left + 1 < right) {
        const int mid = (left + right) / 2;
        if (x > sampleNode(curve, mid).x) left = mid;
        else right = mid;
    }
    const auto a = sampleNode(curve, left);
    const double t = double(x) - a.x;
    if (curve.cubic) {
        const auto* p = curve.cubicCoefficients.entries + 4 * right;
        return (((p[0] * t + p[1]) * t + p[2]) * t + offset) + p[3];
    }
    const auto b = sampleNode(curve, right);
    return a.y + t * (double(b.y) - a.y) / (double(b.x) - a.x) + offset;
}

float __fastcall evaluate(Curve* curve, void*, float input) {
    const float x = float(double(input) / curve->scaleX - curve->translateX);
    const auto value = sampleCurve(*curve, x);
    // Coincident periodic endpoints can produce an unordered sample.
    // The original upper bound comparison selects maximumY in that case.
    const double bounded = value < curve->minimumY ? curve->minimumY : value;
    const double limited = bounded <= curve->maximumY ? bounded : curve->maximumY;
    return float((limited + curve->translateY) * curve->scaleY);
}


std::int32_t __fastcall ParseCurve(NativeVehicleEffectCurve* self,void*,const NativeScoreString* input) {
    return GameProcessVehicleEffectCurves::Required().Parse(*self,*input)?1:0;
}
std::int32_t __fastcall PresetCurve(NativeVehicleEffectCurve* self,void*,std::int32_t preset) {
    return GameProcessVehicleEffectCurves::Required().SetPreset(*self,preset)?1:0;
}
NativeScoreString* __fastcall SerializeCurve(NativeVehicleEffectCurve* self,void*,NativeScoreString* output) {
    return GameProcessVehicleEffectCurves::Required().Serialize(*self,*output);
}
void __fastcall DestroyCurve(NativeVehicleEffectCurve* self,void*,std::uint32_t flags) {
    GameProcessVehicleEffectCurves::Required().Destroy(self,flags);
}
template<class Result, class... Args>
auto curveMethod(Result (__fastcall* function)(Curve*, void*, Args...)) {
    return reinterpret_cast<Result (__thiscall*)(Curve*, Args...)>(function);
}

const NativeVehicleEffectCurveMethods methods{
    curveMethod(&evaluate),
    curveMethod(&setBounds),
    curveMethod(&getBounds),
    curveMethod(&setScale),
    curveMethod(&getScale),
    curveMethod(&setTranslation),
    curveMethod(&getTranslation),
    curveMethod(&setCubic),
    curveMethod(&isCubic),
    curveMethod(&setMethod),
    curveMethod(&getMethod),
    curveMethod(&setOffset),
    curveMethod(&getOffset),
    curveMethod(&size),
    curveMethod(&getPoint),
    curveMethod(&movePoint),
    curveMethod(&insertPoint),
    curveMethod(&addPoint),
    curveMethod(&appendPoint),
    curveMethod(&erasePoint),
    curveMethod(&clearPoints),
    curveMethod(&PresetCurve),
    curveMethod(&ParseCurve),
    curveMethod(&SerializeCurve),
    curveMethod(&setLocks),
    curveMethod(&getFlags),
    curveMethod(&setView),
    curveMethod(&getView),
    curveMethod(&fitView),
    curveMethod(&DestroyCurve),
};

struct TemporaryPoints {
    ScoreNativeTable<NativeVehicleEffectCurvePoint> points;
    TemporaryPoints(){points.initialize(lrc_score_host::defaultAllocator);
        if(!points.allocator)throw std::logic_error("Native parser default allocator009B6A28 missing");}
    ~TemporaryPoints(){points.release();}
};
struct DuplicatedText {
    NativeScoreAllocator* allocator;char* text;
    explicit DuplicatedText(const char* value):allocator(CurrentStrings()),text(nullptr) {
        const auto bytes=std::strlen(value)+1;
        text=static_cast<char*>(allocator->methods->allocate(allocator,static_cast<std::uint32_t>(bytes)));
        if(!text)throw std::bad_alloc();
        std::memcpy(text,value,bytes);
    }
    void Release(){if(text){allocator->methods->release(allocator,text);text=nullptr;}}
    ~DuplicatedText(){Release();}
};
bool Is(const char* left,const char* right){return _stricmp(left,right)==0;} //007CE5CD
void Format(NativeScoreString& destination,const char* format,const std::vector<double>& values,
    bool append) {
    std::vector<std::int32_t> arguments(values.size()*2);
    if(!values.empty())std::memcpy(arguments.data(),values.data(),values.size()*sizeof(double));
    if(!append)lrc_score_host::formatString(&destination,0x100,format,arguments.data());
    else {
        ScoreLocalString part(destination.allocator);part.format(0x100,format,arguments.data());
        lrc_score_host::appendString(&destination,part.text());
    }
}
}
struct GameProcessVehicleEffectCurves::State {
    GameProcessFoundation& foundation;
    struct Reservation{NativeVehicleEffectCurve* curve;bool live;};
    std::vector<Reservation> curves;
    bool active=false;
    explicit State(GameProcessFoundation& value):foundation(value){}
    void Require()const {
        if(!active||!activeCurves||&GameFoundationBridge::Required()!=&foundation.Bridge())
            throw std::logic_error("Canonical effect curve owner is not active");
    }
    auto Find(NativeVehicleEffectCurve* curve) {
        return std::find_if(curves.begin(),curves.end(),[curve](const auto& item){return item.curve==curve;});
    }
    void RequireLive(const NativeVehicleEffectCurve& curve) {
        Require();auto at=Find(const_cast<NativeVehicleEffectCurve*>(&curve));
        if(at==curves.end()||!at->live||curve.methods!=&methods)
            throw std::logic_error("Curve is not a live canonical FunctionTemplate value");
        CheckTab(curve.points);CheckTab(curve.cubicCoefficients);
    }
};
GameProcessVehicleEffectCurves::GameProcessVehicleEffectCurves(GameProcessFoundation& foundation)
    :state_(std::make_unique<State>(foundation)){}
GameProcessVehicleEffectCurves::~GameProcessVehicleEffectCurves(){Shutdown();}
void GameProcessVehicleEffectCurves::Activate(){
    if(activeCurves&&activeCurves!=this)throw std::logic_error("Another curve owner is active");
    if(&GameFoundationBridge::Required()!=&state_->foundation.Bridge())
        throw std::logic_error("Curve owner must borrow the same Foundation");
    activeCurves=this;state_->active=true;
}
bool GameProcessVehicleEffectCurves::Active()const noexcept{return state_->active;}
GameProcessVehicleEffectCurves& GameProcessVehicleEffectCurves::Required(){
    if(!activeCurves)throw std::logic_error("Native effect curves are not active");return *activeCurves;
}
GameProcessFoundation& GameProcessVehicleEffectCurves::Foundation()noexcept{return state_->foundation;}
const NativeVehicleEffectCurveMethods& GameProcessVehicleEffectCurves::Methods()const noexcept{return methods;}
std::uint32_t GameProcessVehicleEffectCurves::LiveCurves()const noexcept{
    return static_cast<std::uint32_t>(std::count_if(state_->curves.begin(),state_->curves.end(),
        [](const auto& item){return item.live;}));
}
NativeVehicleEffectCurve* GameProcessVehicleEffectCurves::Create(){
    state_->Require();auto* allocator=lrc_score_host::scoreAllocator;
    if(!allocator)throw std::logic_error("Native curve raw score allocator009B6A30 missing");
    auto* curve=static_cast<NativeVehicleEffectCurve*>(allocator->methods->allocate(allocator,0x6c));
    if(!curve)return nullptr;
    curve->methods=&methods;
    curve->minimumX=curve->minimumY=curve->translateX=curve->translateY=0;
    curve->maximumX=curve->maximumY=curve->scaleX=curve->scaleY=1;
    curve->xMethod=curve->yOffset=0;
    curve->points.initialize(lrc_score_host::scoreAllocator);
    curve->cubicCoefficients.initialize(lrc_score_host::scoreAllocator);
    curve->cubic=0;curve->flags=0;curve->periodYOffset=0;
    curve->periodPointCount=curve->periodFirstPoint=0;
    curve->viewScale=1;curve->viewX=curve->viewY=0;
    try{state_->curves.push_back({curve,true});return curve;}
    catch(...){state_->foundation.Bridge().ReleaseAnyMemory(curve);throw;}
}
void GameProcessVehicleEffectCurves::Destroy(NativeVehicleEffectCurve* curve,std::uint32_t flags){
    if(!curve)return;state_->Require();auto at=state_->Find(curve);
    if(at==state_->curves.end())throw std::logic_error("Curve reservation belongs to another owner");
    if(at->live){state_->RequireLive(*curve);
        if(curve->cubicCoefficients.entries)curve->cubicCoefficients.allocator->methods->release(
            curve->cubicCoefficients.allocator,curve->cubicCoefficients.entries);
        if(curve->points.entries)curve->points.allocator->methods->release(curve->points.allocator,curve->points.entries);
        //This is the destroyed base identity, not a live callable interface.
        curve->methods=reinterpret_cast<const NativeVehicleEffectCurveMethods*>(0x00a0be80);
        at->live=false;
    }
    if(flags&1){state_->foundation.Bridge().ReleaseAnyMemory(curve);state_->curves.erase(at);}
}
void GameProcessVehicleEffectCurves::Shutdown(){
    if(!state_||!state_->active)return;
    while(!state_->curves.empty())Destroy(state_->curves.back().curve);
    state_->active=false;if(activeCurves==this)activeCurves=nullptr;
}
NativeVehicleEffectCurve* GameProcessVehicleEffectCurves::CreateType10Default(){
    auto* curve=Create();if(!curve)return nullptr;
    try{if(!SetPreset(*curve,'S'))throw std::logic_error("Original default curve parser failed");
        curve->methods->setCubic(curve,1);return curve;}
    catch(...){Destroy(curve);throw;}
}
bool GameProcessVehicleEffectCurves::SetPreset(NativeVehicleEffectCurve& curve,std::int32_t value){
    state_->RequireLive(curve);const char* literal=nullptr;
    switch(value){
    case 'W':literal="{ n 0 1 n .25 0 n .5 1 n .75 0 n 1 1 }";break;
    case 'A':literal="{ n 0 0 n .5 1 n 1 0 }";break;
    case 'Z':literal="{ n .33 1 n .67 0 }";break;
    case 'S':literal="{ n 0 0 n 1 1 }";break;
    case 'V':literal="{ n 0 1 n .5 0 n 1 1 }";break;
    case 'N':literal="{ n 0 0 n .33 1 n .67 0 n 1 1 }";break;
    case 'M':literal="{ n 0 0 n .25 1 n .5 0 n .75 1 n 1 0 }";break;
    default:return false;
    }
    ScoreLocalString text;text.assign(literal);return Parse(curve,text.value);
}
bool GameProcessVehicleEffectCurves::Parse(NativeVehicleEffectCurve& curve,const NativeScoreString& input){
    state_->RequireLive(curve);
    if(!input.characters||input.count<=0)return false; //empty duplicate has no outer closing token
    DuplicatedText text(input.characters);TemporaryPoints temporary;
    constexpr auto delimiters=" ;\n\r\t";
    char* token=std::strtok(text.text,delimiters);
    if(!token||!Is(token,"{")){text.Release();return false;}
    double minimumX=0,minimumY=0,maximumX=1,maximumY=1,scaleX=1,scaleY=1,view=1;
    NativeVehicleEffectCurvePoint translation{0,0},viewPosition{0,0};
    std::int32_t xMethod=0,yOffset=0;std::uint32_t locks=0;bool cubic=false,complete=false;
    auto Number=[&](double& out){auto* word=std::strtok(nullptr,delimiters);
        if(!word)return false;out=std::atof(word);return true;};
    while((token=std::strtok(nullptr,delimiters))!=nullptr){
        if(Is(token,"}")){complete=true;break;}
        if(Is(token,"cubic")){cubic=true;continue;}
        if(Is(token,"clump")){xMethod=0;continue;}
        if(Is(token,"xpole")){xMethod=1;continue;}
        if(Is(token,"periodic")){xMethod=2;continue;}
        if(Is(token,"mirror")){xMethod=3;continue;}
        // Older serializers joined YOffset to the preceding method.
        if(Is(token,"periodicyoffset")){xMethod=2;yOffset=1;continue;}
        if(Is(token,"mirroryoffset")){xMethod=3;yOffset=1;continue;}
        if(Is(token,"yoffset")){yOffset=1;continue;}
        if(Is(token,"min")){if(!Number(minimumX)||!Number(minimumY))break;continue;}
        if(Is(token,"max")){if(!Number(maximumX)||!Number(maximumY))break;continue;}
        if(Is(token,"scale")){if(!Number(scaleX)||!Number(scaleY))break;continue;}
        if(Is(token,"translate")){double a,b;if(!Number(a)||!Number(b))break;
            translation={static_cast<float>(a),static_cast<float>(b)};continue;}
        if(Is(token,"viewparam")){double a,b;if(!Number(view)||!Number(a)||!Number(b))break;
            viewPosition={static_cast<float>(a),static_cast<float>(b)};continue;}
        if(Is(token,"n")){double a,b;if(!Number(a)||!Number(b))break;
            if(temporary.points.append({static_cast<float>(a),static_cast<float>(b)})<0)throw std::bad_alloc();
            continue;}
        if(!Is(token,"lock"))break;
        token=std::strtok(nullptr,delimiters);if(!token||!Is(token,"{"))break;
        bool valid=true;
        while((token=std::strtok(nullptr,delimiters))!=nullptr&&!Is(token,"}")){
            if(Is(token,"boundx"))locks|=1;else if(Is(token,"boundy"))locks|=2;
            else if(Is(token,"bound"))locks|=3;else if(Is(token,"scale"))locks|=8;
            else if(Is(token,"translate"))locks|=0x10;else if(Is(token,"xvalmethod"))locks|=0x20;
            else if(Is(token,"nodes"))locks|=0x40;else if(Is(token,"cubic"))locks|=0x80;
            else if(Is(token,"all"))locks|=0xffff;else{valid=false;break;}
        }
        if(!valid||!token)break;
    }
    text.Release(); //native current String release precedes curve mutation
    if(!complete)return false;
    //Keep native normal mutation/allocator order. Private backup contains only
    //old values, so a failed native reserve does not leave a partially changed
    //curve. No alternate allocator/native cell or successful null table is used.
    const auto snapshot=curve;
    std::vector<NativeVehicleEffectCurvePoint> oldPoints;
    if(curve.points.count)oldPoints.assign(curve.points.entries,curve.points.entries+curve.points.count);
    void* pending=nullptr;
    try{
        curve.methods->setLocks(&curve,std::uint32_t{0});curve.methods->setCubic(&curve,std::int32_t{0});
        curve.methods->setTranslation(&curve,translation.x,translation.y);
        curve.methods->setScale(&curve,static_cast<float>(scaleX),static_cast<float>(scaleY));
        curve.methods->setMethod(&curve,xMethod);curve.methods->setOffset(&curve,yOffset);
        curve.methods->setBounds(&curve,static_cast<float>(minimumX),static_cast<float>(maximumX),
            static_cast<float>(minimumY),static_cast<float>(maximumY));
        auto& points=curve.points;const auto count=temporary.points.count;
        if(points.capacity<count){
            const auto bytes=static_cast<std::uint32_t>(count)*8;
            if(!points.allocator->methods->hasCapacity(points.allocator,points.entries,bytes)){
                pending=points.allocator->methods->allocate(points.allocator,bytes);
                if(!pending)throw std::bad_alloc();
                const auto size=points.allocator->methods->blockSize(points.allocator,pending);
                points.allocator->methods->release(points.allocator,points.entries);
                points.entries=static_cast<NativeVehicleEffectCurvePoint*>(pending);pending=nullptr;
                points.capacity=static_cast<std::int32_t>(size/8);
            }else points.capacity=static_cast<std::int32_t>(points.allocator->methods->blockSize(
                points.allocator,points.entries)/8);
        }
        points.count=count;
        if(count)std::memcpy(points.entries,temporary.points.entries,static_cast<std::size_t>(count)*8);
        curve.methods->setCubic(&curve,static_cast<std::int32_t>(cubic));curve.methods->setLocks(&curve,locks);
        curve.flags|=0x20000;curve.methods->setView(&curve,static_cast<float>(view),&viewPosition);
        return true;
    }catch(...){
        if(pending)snapshot.points.allocator->methods->release(snapshot.points.allocator,pending);
        //All throwing work precedes publication/release of a replacement.
        curve=snapshot;
        if(!oldPoints.empty())std::memcpy(curve.points.entries,oldPoints.data(),oldPoints.size()*8);
        throw;
    }
}
float GameProcessVehicleEffectCurves::Evaluate(NativeVehicleEffectCurve& curve,float position){
    state_->RequireLive(curve);return curve.methods->evaluate(&curve,position);
}
NativeScoreString* GameProcessVehicleEffectCurves::Serialize(const NativeVehicleEffectCurve& input,
    NativeScoreString& output){
    state_->RequireLive(input);
    //0077D85C..D878 constructs String in fresh, possibly uninitialized output
    //storage. Never inspect its previous bytes: native PBlock00774638/00776488
    //passes an unconstructed stack reservation. Caller must not pass a live
    //owned String; original construction does not release such prior storage.
    output={0,0,nullptr,CurrentStrings()};
    try{
        Format(output,"{ min %g %g max %g %g scale %g %g translate %g %g",
            {input.minimumX,input.minimumY,input.maximumX,input.maximumY,input.scaleX,input.scaleY,
                input.translateX,input.translateY},false);
        const auto Append=[&](const char* text){lrc_score_host::appendString(&output,text);};
        switch(input.xMethod){case 1:Append(" Xpole");break;case 2:Append(" Periodic");break;
            case 3:Append(" Mirror");break;default:break;}
        //Literal00A0D530 has no leading space, even after Periodic/Mirror.
        if((input.xMethod==2||input.xMethod==3)&&input.yOffset==1)Append("YOffset");
        for(std::int32_t at=0;at<input.points.count;++at){const auto point=input.points.entries[at];
            if(input.xMethod==1||(point.x>=input.minimumX&&point.x<=input.maximumX))
                Format(output," n %g %g",{point.x,point.y},true);
        }
        if(input.cubic)Append(" cubic");
        const auto locks=input.flags&0xffff;
        if(locks){Append(" lock {");
            if(locks==0xffff)Append(" all");else{
                if((locks&3)==3)Append(" bound");else{
                    if(locks&1)Append(" boundX");if(locks&2)Append(" boundY");}
                if(locks&8)Append(" scale");if(locks&0x10)Append(" translate");
                if(locks&0x20)Append(" XvalMethod");if(locks&0x40)Append(" nodes");
                if(locks&0x80)Append(" cubic");
            }Append(" }");
        }
        if(input.viewScale!=1||input.viewX!=0||input.viewY!=0)
            Format(output," viewparam %g %g %g",{input.viewScale,input.viewX,input.viewY},true);
        Append(" }");return &output;
    }catch(...){if(output.characters)output.allocator->methods->release(output.allocator,output.characters);
        output.characters=nullptr;output.capacity=output.count=0;throw;}
}
}
