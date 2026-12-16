#pragma once
#include <cstddef>
#include <cstdint>

// x86 MSVC's absolute FuncInfo/UnwindMap format. The original image uses
// magic19930520; the source supplies zero appended fields for newer runtimes.
// Action funclets execute with EBP pointing at the owning kernel's frame.
struct NativeVehicleUnwindEntry32 {
    std::int32_t nextState;
    void (__cdecl* action)();
};
struct NativeVehicleFunctionInfo32 {
    std::uint32_t magic;
    std::int32_t stateCount;
    const NativeVehicleUnwindEntry32* unwind;
    std::uint32_t tryCount;
    const void* tries;
    std::uint32_t instructionCount;
    const void* instructionStates;
    const void* exceptionSpecification;
    std::uint32_t flags;
};
static_assert(sizeof(NativeVehicleUnwindEntry32) == 8);
static_assert(sizeof(NativeVehicleFunctionInfo32) == 0x24);
static_assert(offsetof(NativeVehicleFunctionInfo32, unwind) == 8);
static_assert(offsetof(NativeVehicleFunctionInfo32, exceptionSpecification) == 0x1c);
