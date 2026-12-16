#pragma once

#include <cstdint>

namespace lrc::math {

// CPUID leaves consumed by the original 007D00F0 initializer.
struct CpuIdentity {
    std::uint32_t maximumLeaf;
    std::uint32_t vendorEbx;
    std::uint32_t vendorEcx;
    std::uint32_t vendorEdx;
    std::uint32_t signature;
    std::uint32_t featuresEcx;
    std::uint32_t featuresEdx;
};

std::uint32_t ClassifyMathCpu(const CpuIdentity& cpu) noexcept;

enum class MathBackend {
    Initialize,
    Baseline,
    Simd
};

// The 21 lazy entries use this exact mask, rather than an SSE feature test.
MathBackend SelectMathBackend(std::uint32_t classification) noexcept;

CpuIdentity QueryMathCpu() noexcept;
void InitializeMathCpu(std::uint32_t& classification) noexcept;

enum class MathOperation : unsigned {
    ExpFloat, LogFloat, CosFloat, SinFloat, AsinDouble, AtanFloat,
    AsinFloat, SinDouble, TanDouble, AcosFloat, CosDouble, AcosDouble,
    PowDouble, TanFloat, AtanDouble, FmodDouble, LogDouble, ExpDouble,
    FrexpDouble, LdexpDouble, PowFloat
};

struct MathTarget {
    std::uint32_t entry;
    std::uint32_t simd;
    std::uint32_t baseline;
};

const MathTarget& GetMathTarget(MathOperation operation) noexcept;

// Backends implement the actual libm algorithms. These callbacks deliberately
// expose that unresolved dependency instead of substituting host CRT behavior.
struct MathDispatchProvider {
    void* context;
    std::uint32_t* classification;
    void (*initialize)(void*, std::uint32_t&);
    float (*unaryFloat)(void*, std::uint32_t, float);
    double (*unaryDouble)(void*, std::uint32_t, double);
    float (*binaryFloat)(void*, std::uint32_t, float, float);
    double (*binaryDouble)(void*, std::uint32_t, double, double);
    double (*frexpDouble)(void*, std::uint32_t, double, int*);
    double (*ldexpDouble)(void*, std::uint32_t, double, int);
};

float ExpFloat(MathDispatchProvider&, float);
float LogFloat(MathDispatchProvider&, float);
float CosFloat(MathDispatchProvider&, float);
float SinFloat(MathDispatchProvider&, float);
double AsinDouble(MathDispatchProvider&, double);
float AtanFloat(MathDispatchProvider&, float);
float AsinFloat(MathDispatchProvider&, float);
double SinDouble(MathDispatchProvider&, double);
double TanDouble(MathDispatchProvider&, double);
float AcosFloat(MathDispatchProvider&, float);
double CosDouble(MathDispatchProvider&, double);
double AcosDouble(MathDispatchProvider&, double);
double PowDouble(MathDispatchProvider&, double, double);
float TanFloat(MathDispatchProvider&, float);
double AtanDouble(MathDispatchProvider&, double);
double FmodDouble(MathDispatchProvider&, double, double);
double LogDouble(MathDispatchProvider&, double);
double ExpDouble(MathDispatchProvider&, double);
double FrexpDouble(MathDispatchProvider&, double, int*);
double LdexpDouble(MathDispatchProvider&, double, int);
float PowFloat(MathDispatchProvider&, float, float);

} // namespace lrc::math
