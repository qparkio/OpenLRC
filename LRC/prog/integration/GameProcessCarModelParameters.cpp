#include "GameProcessCarModelParameters.h"
#include <algorithm>
#include <cstring>
#include <stdexcept>

namespace lrc::game {
namespace {
foundation::AffineMatrix flipCoordinates(const foundation::AffineMatrix& input,
    const foundation::AffineMatrix& canonicalIdentity) {
    auto flip = canonicalIdentity;
    flip.m[8] = -1.0f; //0041C947: the actual third basis component
    foundation::AffineMatrix result;
    //Preserve the original x87 extended intermediates and single-precision
    //FSTP at the end of each component. A negation-only shortcut changes
    //signed zeros and ignores the borrowed canonical matrix's other values.
    for (int column = 0; column < 4; ++column) {
        for (int row = 0; row < 3; ++row) {
            const auto* left = flip.m + row;
            const auto* right = input.m + column * 3;
            float component;
            if (column == 3) {
                __asm {
                    mov eax, left
                    mov edx, right
                    fld dword ptr [eax]
                    fmul dword ptr [edx]
                    fadd dword ptr [eax+36]
                    fld dword ptr [eax+12]
                    fmul dword ptr [edx+4]
                    faddp st(1), st(0)
                    fld dword ptr [eax+24]
                    fmul dword ptr [edx+8]
                    faddp st(1), st(0)
                    fstp component
                }
            } else {
                __asm {
                    mov eax, left
                    mov edx, right
                    fld dword ptr [eax]
                    fmul dword ptr [edx]
                    fld dword ptr [eax+12]
                    fmul dword ptr [edx+4]
                    faddp st(1), st(0)
                    fld dword ptr [eax+24]
                    fmul dword ptr [edx+8]
                    faddp st(1), st(0)
                    fstp component
                }
            }
            result.m[column * 3 + row] = component;
        }
    }
    return result;
}
}

NativeCarModelRenderParameter ReadCarModelRenderParameter(const foundation::DataBlock& block,
    std::int32_t nodeIndex, foundation::Vector3 origin,
    const foundation::AffineMatrix& canonicalIdentity) {
    NativeCarModelRenderParameter value;
    value.nodeIndex = nodeIndex;
    value.rotateAxis = block.GetInt("rotateAxis", 0);
    auto transform = block.GetMatrix("tm", canonicalIdentity);
    value.minimumAngle = block.GetReal("minAngle", 0.0f);
    value.maximumAngle = block.GetReal("maxAngle", 360.0f);
    transform.m[9] -= origin.x;
    transform.m[10] -= origin.y;
    transform.m[11] -= origin.z;
    value.baseTransform = flipCoordinates(transform, canonicalIdentity);
    value.currentTransform = value.baseTransform;
    value.currentAngle = value.minimumAngle;
    return value;
}

std::vector<NativeCarModelRenderParameter> ReadCarModelRenderParameters(
    const foundation::DataBlock& properties, const std::vector<std::string>& names,
    const foundation::AffineMatrix& canonicalIdentity) {
    std::vector<NativeCarModelRenderParameter> result;
    const auto* nodes = properties.GetBlockByName("renderNodes");
    if (!nodes) return result; //native EmptyBlock fallback has zero children
    const auto* car = nodes->GetBlockByName("car");
    const auto reference = car ? car->GetMatrix("tm", canonicalIdentity) : canonicalIdentity;
    const foundation::Vector3 origin{reference.m[9], reference.m[10], reference.m[11]};
    for (std::int32_t index = 0; index < nodes->BlockCount(); ++index) {
        const auto* block = nodes->GetBlock(index);
        if (!block) throw std::logic_error("Native renderNodes contains a missing child");
        const char* name = block->GetStr("name", "");
        const auto found = std::find(names.begin(), names.end(), name ? name : "");
        if (found == names.end()) continue;
        result.push_back(ReadCarModelRenderParameter(*block,
            static_cast<std::int32_t>(found - names.begin()), origin, canonicalIdentity));
    }
    return result;
}
}
