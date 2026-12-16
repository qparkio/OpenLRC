#include "../include/native_shader_functions.h"
#include <cmath>
#include <cstring>
#include <limits>

namespace dagor_native::shaders {
namespace {
float FloatWord(std::uint32_t bits) {float v;std::memcpy(&v,&bits,4);return v;}
std::int32_t IntWord(std::uint32_t bits) {std::int32_t v;std::memcpy(&v,&bits,4);return v;}
std::int32_t IntegerResult(double value) {
    if(!(value>=-2147483648.0 && value<2147483648.0))return std::numeric_limits<std::int32_t>::min();
    return static_cast<std::int32_t>(value);
}
std::int32_t Microseconds(float seconds) {
    //6783xx/6784xx/6787xx: FST32 before FISTP, using the current rounding mode.
    volatile float scaled=static_cast<float>(static_cast<double>(seconds)*1000000.0);
    return IntegerResult(std::nearbyint(static_cast<double>(scaled)));
}
void Report(ShaderFunctionRuntime& r,ShaderFunctionFailure failure,std::int32_t id,
    const float* values=nullptr,const std::int32_t* integers=nullptr) {
    if(r.diagnostics.report)r.diagnostics.report(r.diagnostics.context,failure,id,values,integers);
}
}

void SetShaderTime(ShaderFunctionRuntime& r,std::uint64_t time) {r.timeMicroseconds=time;}
void AdvanceShaderTime(ShaderFunctionRuntime& r,std::int32_t increment) {
    r.timeMicroseconds+=static_cast<std::uint64_t>(static_cast<std::int64_t>(increment));
}
double ShaderTimePhase(const ShaderFunctionRuntime& r,std::int32_t period,std::int32_t offset) {
    if(period==0)return 0.0;
    const std::uint64_t bits=r.timeMicroseconds+static_cast<std::uint64_t>(static_cast<std::int64_t>(offset));
    std::int64_t time;std::memcpy(&time,&bits,8);
    // Native signed64 remainder helper also accepts INT64_MIN / -1.
    const std::int64_t remainder=period==-1?0:time%period;
    return static_cast<double>(remainder)/period;
}
std::uint32_t ShaderParameterStorageSize(std::uint32_t type) {
    switch(type) {
    case 0:case 0x40000:case 0x50000:case 0x60000:return 4;
    case 0x10000:case 0x70000:return 8;
    case 0x20000:return 12;
    case 0x30000:return 16;
    default:return 0;
    }
}
std::int32_t ShaderFunctionArgumentCount(std::int32_t id) {
    static constexpr std::int32_t counts[]={2,1,1,2,2,1,1,1,4,2,4};
    return static_cast<std::uint32_t>(id)<11?counts[id]:0;
}
ShaderValueKind ShaderFunctionResultKind(std::int32_t id) {
    if(static_cast<std::uint32_t>(id)>10)return ShaderValueKind::Invalid;
    return id==8||id==9?ShaderValueKind::Vector:ShaderValueKind::Scalar;
}
const char* ShaderFunctionName(std::int32_t id) {
    static constexpr const char* names[]={"BF_TIME_PHASE","BF_SIN","BF_COS","BF_POW","BF_ROOT",
        "BF_SQRT","BF_RAD","BF_DEG","BF_ANIM_FRAME","BF_WIND_COEFF","BF_FADE_VAL"};
    return static_cast<std::uint32_t>(id)<11?names[id]:"<?}";
}
void PrepareShaderFunctionArguments(std::int32_t id,ShaderFunctionArguments& args) {
    const std::int32_t count=ShaderFunctionArgumentCount(id);
    if(count>args.capacity) {
        const auto allocator=args.allocator;
        auto* memory=static_cast<ShaderFunctionArgument*>(allocator.reallocate(allocator.context,args.entries,count*20u));
        // GetSize is called even for a null reallocation result. There is no
        // allocate-and-copy fallback in this original routine.
        const auto size=allocator.getSize(allocator.context,memory);
        if(memory) {args.count=count;args.capacity=static_cast<std::int32_t>(size/20);args.entries=memory;}
    } else args.count=count;
    // BF_ANIM_FRAME declares four arguments but initializes just three kinds.
    // Preserve the original fourth record (including an old Vector kind).
    const auto initialized=id==8?3:count;
    for(std::int32_t i=0;i<initialized;++i)args.entries[i].kind=ShaderValueKind::Scalar;
}
std::int32_t FindShaderOverrideOffset(const ShaderOverrideMap& map,std::int32_t id) {
    for(std::int32_t i=0;i<map.count;++i)if(map.entries[i].id==id)return map.entries[i].byteOffset;
    return 0;
}
bool EvaluateShaderFunction(ShaderFunctionRuntime& r,std::int32_t id,float* out,const ShaderFunctionArguments& args) {
    switch(id) {
    case 0:out[0]=static_cast<float>(ShaderTimePhase(r,Microseconds(args.entries[0].value[0]),Microseconds(args.entries[1].value[0])));break;
    case 1:out[0]=r.math.sin(r.math.context,args.entries[0].value[0]);break;
    case 2:out[0]=r.math.cos(r.math.context,args.entries[0].value[0]);break;
    case 3:out[0]=r.math.pow(r.math.context,args.entries[0].value[0],args.entries[1].value[0]);break;
    case 4: {
        const float base=args.entries[0].value[0],root=args.entries[1].value[0];
        if(!(base>=0.0f)||root==0.0f||std::isnan(root)) {
            const float values[]={base,root};Report(r,ShaderFunctionFailure::InvalidRoot,id,values);
        }
        // FST32 stores the reciprocal before calling the float CRT power.
        const float exponent=static_cast<float>(1.0/static_cast<double>(root));
        out[0]=r.math.pow(r.math.context,base,exponent);break;
    }
    case 5: {
        const float value=args.entries[0].value[0];
        if(!(value>=0.0f))Report(r,ShaderFunctionFailure::InvalidSquareRoot,id,&value);
        out[0]=static_cast<float>(std::sqrt(static_cast<double>(value)));break;
    }
    case 6:out[0]=static_cast<float>(static_cast<double>(FloatWord(0x3c8efa35))*args.entries[0].value[0]);break;
    case 7:out[0]=static_cast<float>(static_cast<double>(FloatWord(0x42652ee0))*args.entries[0].value[0]);break;
    case 8: {
        const std::int32_t columns=IntegerResult(args.entries[1].value[0]);
        const std::int32_t rows=IntegerResult(args.entries[2].value[0]);
        const std::int32_t frames=IntegerResult(args.entries[3].value[0]);
        if(!columns||!rows||!frames) {
            const float value=args.entries[0].value[0];const std::int32_t integers[]={columns,rows,frames};
            Report(r,ShaderFunctionFailure::InvalidAnimationGrid,id,&value,integers);
        }
        const auto last=IntWord(static_cast<std::uint32_t>(frames)-1);
        const auto frame=IntegerResult(static_cast<double>(last)*args.entries[0].value[0]);
        out[0]=static_cast<float>(static_cast<double>(frame%columns)/columns);
        // The original divides by rows twice here, including the integer step.
        out[1]=static_cast<float>(static_cast<double>(frame/rows)/rows);
        out[3]=0.0f;out[2]=0.0f;break;
    }
    case 9: {
        const double phase=ShaderTimePhase(r,Microseconds(args.entries[0].value[0]),Microseconds(args.entries[1].value[0]));
        static constexpr std::uint32_t thresholds[]={0x3dda563e,0x3e353839,0x3e8646f6,0x3ebcdc86,
            0x3ee0e313,0x3f0646f6,0x3f2191be,0x3f339504,0x3f496a71,0x3f64b539,0x3f800000};
        static constexpr float first[]={1,1,1.5f,1.25f,1,1.5f,1.25f,1,1.5f,1.25f,1};
        static constexpr float second[]={1,1.5f,1.25f,1,1.5f,1.25f,1,1.5f,1.25f,1,1};
        std::int32_t segment=0;
        for(std::int32_t i=0;i<11;++i)if(phase<=FloatWord(thresholds[i])){segment=i;break;}
        const double blend=segment==0?phase/FloatWord(thresholds[0]):
            (phase-FloatWord(thresholds[segment-1]))/(static_cast<double>(FloatWord(thresholds[segment]))-FloatWord(thresholds[segment-1]));
        out[0]=static_cast<float>(blend);
        out[1]=static_cast<float>((1.0-blend)*first[segment]+second[segment]*blend);break;
    }
    case 10: {
        const double phase=ShaderTimePhase(r,Microseconds(args.entries[0].value[0]),Microseconds(args.entries[1].value[0]));
        const double x=phase<=0.5?2.0*phase:(phase-0.5)*-2.0+1.0;
        const double value=1.0-x*x;
        out[0]=static_cast<float>(value); // Native FST (not FSTP): aliasing matters.
        const double minimum=args.entries[2].value[0];
        out[0]=static_cast<float>((1.0-minimum)*value+minimum);break;
    }
    default:Report(r,ShaderFunctionFailure::UnknownFunction,id);break;
    }
    return true;
}
} // namespace dagor_native::shaders
