#pragma once

#include "CameraPoseMath.h"
#include "../recovery/foundation_containers.h"
#include "../recovery/foundation_string_format.h"

namespace lrc::core {

// Borrowed state used by virtual +04 at native vtable 00A01790. Storage and
// count are reread after allocator/diagnostic actions where the original does.
struct CameraPoseController {
    const CameraPoseKey* keys;       // native +08, 52-byte records
    std::uint32_t count;             // native +0C
    std::uint32_t flags;             // native +10, bit0 selects evaluation
    std::uint8_t nearestSegment;     // native +14; zero selects weighted keys
};

struct CameraPoseControllerOutput {
    std::array<float, 3>& position;
    std::array<float, 4>& orientation;
    float& lens;
};

struct CameraPoseControllerEnvironment {
    lrc::foundation::RawStorage& diagnostic; // original global String 009A1E30
    lrc::foundation::ContainerAllocator& diagnosticAllocator;
    lrc::foundation::ContainerAllocator& scoreAllocator; // original 009B6A28
    lrc::foundation::FormatWorkspace& formatWorkspace;
    std::uint8_t diagnosticContextByte; // original nonnull address 009BC520
};

// Concrete adapter to the already recovered native formatter and Tab insertion
// algorithm. Also used by the physical fixture at original dependency 00795B3C.
void FormatCameraControllerDiagnostic(CameraPoseControllerEnvironment&,
    std::int32_t segment, double fraction, double distance);

// 006E8DBC plus its FP island 008DA241. The unused first stack argument is
// intentionally absent from this semantic API; the native method returns ret20.
// Caller supplies valid nonempty key storage; this object does not own it.
void EvaluateCameraPoseController(const CameraPoseController&,
    const std::array<float, 3>& target, CameraPoseControllerOutput,
    CameraPoseControllerEnvironment&);

} // namespace lrc::core
