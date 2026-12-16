#include "GameProcessHostMath.h"
#include "memory/MathPowerDouble.h"
#include <cmath>
#include <stdexcept>
#include <string>

namespace lrc::game {
namespace {
using math::MathOperation;
bool Is(std::uint32_t target,MathOperation operation) {
    const auto& value=math::GetMathTarget(operation);
    return target==value.entry||target==value.simd||target==value.baseline;
}
[[noreturn]] void Unknown(const char* kind,std::uint32_t target) {
    throw std::logic_error(std::string("Unknown libm ")+kind+" dispatch target "+std::to_string(target));
}
float UnaryFloat(void*,std::uint32_t target,float x) {
    if(Is(target,MathOperation::ExpFloat)) return std::exp(x);
    if(Is(target,MathOperation::LogFloat)) return std::log(x);
    if(Is(target,MathOperation::CosFloat)) return std::cos(x);
    if(Is(target,MathOperation::SinFloat)) return std::sin(x);
    if(Is(target,MathOperation::AtanFloat)) return std::atan(x);
    if(Is(target,MathOperation::AsinFloat)) return std::asin(x);
    if(Is(target,MathOperation::AcosFloat)) return std::acos(x);
    if(Is(target,MathOperation::TanFloat)) return std::tan(x);
    Unknown("float",target);
}
double UnaryDouble(void*,std::uint32_t target,double x) {
    if(Is(target,MathOperation::AsinDouble)) return std::asin(x);
    if(Is(target,MathOperation::SinDouble)) return std::sin(x);
    if(Is(target,MathOperation::TanDouble)) return std::tan(x);
    if(Is(target,MathOperation::AcosDouble)) return std::acos(x);
    if(Is(target,MathOperation::CosDouble)) return std::cos(x);
    if(Is(target,MathOperation::AtanDouble)) return std::atan(x);
    if(Is(target,MathOperation::LogDouble)) return std::log(x);
    if(Is(target,MathOperation::ExpDouble)) return std::exp(x);
    Unknown("double",target);
}
float BinaryFloat(void*,std::uint32_t target,float x,float y) {
    if(Is(target,MathOperation::PowFloat)) return std::pow(x,y);
    Unknown("binary float",target);
}
double BinaryDouble(void* context,std::uint32_t target,double x,double y) {
    if(Is(target,MathOperation::FmodDouble)) return std::fmod(x,y);
    return math::PowDoubleDispatch(context,target,x,y); //restored original algorithm
}
double FrexpDouble(void*,std::uint32_t,double x,int* exponent) {return std::frexp(x,exponent);}
double LdexpDouble(void*,std::uint32_t,double x,int exponent) {return std::ldexp(x,exponent);}
}

math::MathDispatchProvider& ComposeHostMathProvider(std::uint32_t& classification) {
    static math::MathDispatchProvider provider{};
    provider.classification=&classification;
    provider.initialize=[](void*,std::uint32_t& value) {math::InitializeMathCpu(value);};
    provider.unaryFloat=&UnaryFloat;
    provider.unaryDouble=&UnaryDouble;
    provider.binaryFloat=&BinaryFloat;
    provider.binaryDouble=&BinaryDouble;
    provider.frexpDouble=&FrexpDouble;
    provider.ldexpDouble=&LdexpDouble;
    return provider;
}
}
