#include "MathCpuDispatch.h"

#if defined(_WIN32) && defined(_M_IX86)
#include <intrin.h>
#endif

namespace lrc::math {

std::uint32_t ClassifyMathCpu(const CpuIdentity& cpu) noexcept
{
    const bool intel = cpu.vendorEbx == 0x756E6547u
        && cpu.vendorEdx == 0x49656E69u
        && cpu.vendorEcx == 0x6C65746Eu;
    if (cpu.maximumLeaf == 0 || !intel) {
        return 1;
    }

    const std::uint32_t family = (cpu.signature >> 8) & 15;
    const std::uint32_t features = cpu.featuresEdx;
    if (family == 5) {
        return (features & 0x00800000u) != 0 ? 8 : 2;
    }
    if (family == 6) {
        std::uint32_t result = (features & 0x00800000u) != 0 ? 16 : 4;
        if ((features & 0x01000000u) == 0) {
            return result;
        }
        result = (features & 0x02000000u) != 0 ? 128 : 32;
        if ((features & 0x04000000u) != 0) {
            result = 1024;
        }
        return result;
    }
    if (family == 15) {
        std::uint32_t result = (features & 0x04000000u) != 0 ? 512 : 1;
        if ((cpu.featuresEcx & 1) != 0) {
            result = 2048;
        }
        return result;
    }
    return 1;
}

MathBackend SelectMathBackend(std::uint32_t classification) noexcept
{
    if ((classification & 0xFFFFFE00u) != 0) {
        return MathBackend::Simd;
    }
    if (classification != 0) {
        return MathBackend::Baseline;
    }
    return MathBackend::Initialize;
}

CpuIdentity QueryMathCpu() noexcept
{
    CpuIdentity result{};
#if defined(_WIN32) && defined(_M_IX86)
    unsigned originalFlags;
    unsigned changedFlags;
    __asm {
        pushfd
        pop eax
        mov originalFlags, eax
        xor eax, 200000h
        push eax
        popfd
        pushfd
        pop eax
        mov changedFlags, eax
        mov eax, originalFlags
        push eax
        popfd
    }
    if (changedFlags == originalFlags) {
        return result;
    }
    int registers[4];
    __cpuid(registers, 0);
    result.maximumLeaf = static_cast<std::uint32_t>(registers[0]);
    result.vendorEbx = static_cast<std::uint32_t>(registers[1]);
    result.vendorEcx = static_cast<std::uint32_t>(registers[2]);
    result.vendorEdx = static_cast<std::uint32_t>(registers[3]);
    // Original queries leaf 1 even if leaf 0 reports zero.
    __cpuid(registers, 1);
    result.signature = static_cast<std::uint32_t>(registers[0]);
    result.featuresEcx = static_cast<std::uint32_t>(registers[2]);
    result.featuresEdx = static_cast<std::uint32_t>(registers[3]);
#endif
    return result;
}

void InitializeMathCpu(std::uint32_t& classification) noexcept
{
    classification = ClassifyMathCpu(QueryMathCpu());
}

const MathTarget& GetMathTarget(MathOperation operation) noexcept
{
    static constexpr MathTarget targets[] = {
        {0x7ABC00, 0x7ABF50, 0x7AC13C},
        {0x7ABC28, 0x7AC338, 0x7AC51C},
        {0x7ABC50, 0x7AC6D8, 0x7AC85C},
        {0x7ABC78, 0x7ACAF4, 0x7ACC70},
        {0x7ABCA0, 0x7ACF58, 0x7AD4C0},
        {0x7ABCC8, 0x7AD858, 0x7ADA50},
        {0x7ABCF0, 0x7ADC40, 0x7AE0BC},
        {0x7ABD18, 0x7AE300, 0x7AE4EC},
        {0x7ABD40, 0x7AE9F4, 0x7AEC7C},
        {0x7ABD68, 0x7AF2E4, 0x7AF784},
        {0x7ABD90, 0x7AF980, 0x7AFB50},
        {0x7ABDB8, 0x7AFFF8, 0x7B053C},
        {0x7ABDE0, 0x7B0964, 0x7B151C},
        {0x7ABE08, 0x7B25E8, 0x7B27B4},
        {0x7ABE30, 0x7B2A10, 0x7B2C68},
        {0x7ABE58, 0x7B309C, 0x7B31B0},
        {0x7ABE80, 0x7B32BC, 0x7B3548},
        {0x7ABEA8, 0x7B3834, 0x7B3B1C},
        {0x7ABED0, 0x7B3EF8, 0x7B3F90},
        {0x7ABEF8, 0x7B4020, 0x7B4180},
        {0x7ABF20, 0x7B4318, 0x7B4A84}
    };
    return targets[static_cast<unsigned>(operation)];
}

static std::uint32_t ResolveTarget(MathDispatchProvider& provider, MathOperation operation)
{
    const auto& target = GetMathTarget(operation);
    for (;;) {
        switch (SelectMathBackend(*provider.classification)) {
        case MathBackend::Simd:
            return target.simd;
        case MathBackend::Baseline:
            return target.baseline;
        case MathBackend::Initialize:
            provider.initialize(provider.context, *provider.classification);
            break;
        }
    }
}

float ExpFloat(MathDispatchProvider& provider, float value)
{
    return provider.unaryFloat(provider.context, ResolveTarget(provider, MathOperation::ExpFloat), value);
}

float LogFloat(MathDispatchProvider& provider, float value)
{
    return provider.unaryFloat(provider.context, ResolveTarget(provider, MathOperation::LogFloat), value);
}

float CosFloat(MathDispatchProvider& provider, float value)
{
    return provider.unaryFloat(provider.context, ResolveTarget(provider, MathOperation::CosFloat), value);
}

float SinFloat(MathDispatchProvider& provider, float value)
{
    return provider.unaryFloat(provider.context, ResolveTarget(provider, MathOperation::SinFloat), value);
}

double AsinDouble(MathDispatchProvider& provider, double value)
{
    return provider.unaryDouble(provider.context, ResolveTarget(provider, MathOperation::AsinDouble), value);
}

float AtanFloat(MathDispatchProvider& provider, float value)
{
    return provider.unaryFloat(provider.context, ResolveTarget(provider, MathOperation::AtanFloat), value);
}

float AsinFloat(MathDispatchProvider& provider, float value)
{
    return provider.unaryFloat(provider.context, ResolveTarget(provider, MathOperation::AsinFloat), value);
}

double SinDouble(MathDispatchProvider& provider, double value)
{
    return provider.unaryDouble(provider.context, ResolveTarget(provider, MathOperation::SinDouble), value);
}

double TanDouble(MathDispatchProvider& provider, double value)
{
    return provider.unaryDouble(provider.context, ResolveTarget(provider, MathOperation::TanDouble), value);
}

float AcosFloat(MathDispatchProvider& provider, float value)
{
    return provider.unaryFloat(provider.context, ResolveTarget(provider, MathOperation::AcosFloat), value);
}

double CosDouble(MathDispatchProvider& provider, double value)
{
    return provider.unaryDouble(provider.context, ResolveTarget(provider, MathOperation::CosDouble), value);
}

double AcosDouble(MathDispatchProvider& provider, double value)
{
    return provider.unaryDouble(provider.context, ResolveTarget(provider, MathOperation::AcosDouble), value);
}

double PowDouble(MathDispatchProvider& provider, double value, double exponent)
{
    return provider.binaryDouble(provider.context, ResolveTarget(provider, MathOperation::PowDouble), value, exponent);
}

float TanFloat(MathDispatchProvider& provider, float value)
{
    return provider.unaryFloat(provider.context, ResolveTarget(provider, MathOperation::TanFloat), value);
}

double AtanDouble(MathDispatchProvider& provider, double value)
{
    return provider.unaryDouble(provider.context, ResolveTarget(provider, MathOperation::AtanDouble), value);
}

double FmodDouble(MathDispatchProvider& provider, double value, double divisor)
{
    return provider.binaryDouble(provider.context, ResolveTarget(provider, MathOperation::FmodDouble), value, divisor);
}

double LogDouble(MathDispatchProvider& provider, double value)
{
    return provider.unaryDouble(provider.context, ResolveTarget(provider, MathOperation::LogDouble), value);
}

double ExpDouble(MathDispatchProvider& provider, double value)
{
    return provider.unaryDouble(provider.context, ResolveTarget(provider, MathOperation::ExpDouble), value);
}

double FrexpDouble(MathDispatchProvider& provider, double value, int* exponent)
{
    return provider.frexpDouble(provider.context, ResolveTarget(provider, MathOperation::FrexpDouble), value, exponent);
}

double LdexpDouble(MathDispatchProvider& provider, double value, int exponent)
{
    return provider.ldexpDouble(provider.context, ResolveTarget(provider, MathOperation::LdexpDouble), value, exponent);
}

float PowFloat(MathDispatchProvider& provider, float value, float exponent)
{
    return provider.binaryFloat(provider.context, ResolveTarget(provider, MathOperation::PowFloat), value, exponent);
}

} // namespace lrc::math
