#pragma once

#include "recovery/foundation_datablock.h"
#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

namespace lrc::game {
//0041C7CC's actual 0x74 row. This is numeric POD: it retains no strings,
//DataBlocks, references, or semantic C++ objects in the native array.
struct NativeCarModelRenderParameter {
    std::int32_t nodeIndex, rotateAxis;
    foundation::AffineMatrix baseTransform, currentTransform;
    float currentAngle, minimumAngle, maximumAngle;
};

//0041C360: first renderNodes/car blocks, strict typed values and first name
//match in the actual serialized primary NameMap. Unknown nodes are omitted.
//The canonical 009787C8 identity comes from the shared Foundation math owner.
//This data stage neither registers a model resource nor builds GPU meshes.
std::vector<NativeCarModelRenderParameter> ReadCarModelRenderParameters(
    const foundation::DataBlock&, const std::vector<std::string>& primaryNames,
    const foundation::AffineMatrix& canonicalIdentity);

NativeCarModelRenderParameter ReadCarModelRenderParameter(
    const foundation::DataBlock&, std::int32_t nodeIndex,
    foundation::Vector3 modelOrigin, const foundation::AffineMatrix& canonicalIdentity);

static_assert(sizeof(NativeCarModelRenderParameter) == 0x74);
static_assert(offsetof(NativeCarModelRenderParameter, baseTransform) == 0x08);
static_assert(offsetof(NativeCarModelRenderParameter, currentTransform) == 0x38);
static_assert(offsetof(NativeCarModelRenderParameter, currentAngle) == 0x68);
}
