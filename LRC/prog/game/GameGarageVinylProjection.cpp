#include "GameGarageRasterizer.h"
#include "ScoreReplayServices.h"
#include "integration/GameFoundationBridge.h"
#include "recovery/managed_textures.h"
#include "integration/LrcLog.h"
#include <cstring>

#include "GameGarageRasterizerConstants.inc"

namespace {
using NativeMatrix = lrc::foundation::Matrix4x4;
struct ProjectionBasis { NativeScoreVector up, origin; };
struct ProjectionVolume { NativeMatrix orthographic, uv; float radius; };
static const char lrcGarageInverseSourceFile[] = "../..\\prog/engine/core\\math3d.cpp"; // 009f7bf8
static const char lrcGarageInverseError[] = "Non-singular matrix, no inverse!"; // 009f7c1c
static const float lrcGarageFloat008fa5ec = 255.0f; //PE word437f0000, same literal008fa5ec

extern "C" {
static void __fastcall lrcGarageInverseSource(const char* source, std::int32_t line) {
    lrc::game::GameFoundationBridge::Required().Diagnostics().SetContext(source, line);
}
static void __cdecl lrcGarageInverseFatal(const char* format) {
    lrc::game::GameFoundationBridge::Required().Diagnostics().FatalWithShutdown(format);
}
__declspec(naked) static float __stdcall lrcGarageDeterminant3(
    float, float, float, float, float, float, float, float, float) {
    __asm {
#include "GameGarageNative00679a50.inc"
    }
}
__declspec(naked) static void __fastcall lrcGarageAdjugate4(const NativeMatrix*, NativeMatrix*) {
    __asm {
#include "GameGarageNative006796f8.inc"
    }
}
__declspec(naked) static float __fastcall lrcGarageDeterminant4(const NativeMatrix*, void*) {
    __asm {
#include "GameGarageNative00679aa0.inc"
    }
}
__declspec(naked) static NativeMatrix* __fastcall inverse4(NativeMatrix*, const NativeMatrix*) {
    __asm {
#include "GameGarageNative00679678.inc"
    }
}
__declspec(naked) static NativeMatrix* __fastcall lookAt(NativeMatrix*, const NativeScoreVector*,
    const NativeScoreVector*, const NativeScoreVector*) {
    __asm {
#include "GameGarageNative00460ddc.inc"
    }
}

// Complete arithmetic slices retain their original native frame offsets.
// Local frames contain only the observed float scratch and explicit inputs.
// They have no copied FS:[0] records or absolute exception handlers.
__declspec(naked) static void __fastcall composeSegment(lrc::game::NativeReplaySegment*, void*) {
    __asm {
        PUSH EBP
        PUSH ESI
        PUSH EDI
        SUB ESP,0x240
        LEA EBP,[ESP + 0x240]
#include "GameGarageNativesegment.inc"
        ADD ESP,0x240
        POP EDI
        POP ESI
        POP EBP
        RET
    }
}
__declspec(naked) static void __fastcall makeBasis(ProjectionBasis*, const NativeScoreVector*,
    const NativeScoreVector*, float) {
    __asm {
        PUSH EBP
        PUSH EBX
        PUSH ESI
        PUSH EDI
        SUB ESP,0x580
        LEA EBP,[ESP + 0x580]
        LEA EBX,[ESP + 0x80]
        MOV dword ptr [ESP],ECX
        MOV dword ptr [EBX + 0x14],EDX
        MOV EAX,dword ptr [ESP + 0x594]
        MOV dword ptr [EBX + 0x10],EAX
        MOV EAX,dword ptr [ESP + 0x598]
        MOV dword ptr [EBX + 0x1c],EAX
#include "GameGarageNativeup.inc"
        MOV EDI,dword ptr [ESP]
        LEA ESI,[EBP - 0x560]
        MOV ECX,3
        REP MOVSD
        LEA ESI,[EBP - 0x524]
        MOV ECX,3
        REP MOVSD
        ADD ESP,0x580
        POP EDI
        POP ESI
        POP EBX
        POP EBP
        RET 8
    }
}
__declspec(naked) static void __fastcall makeVolume(ProjectionVolume*, const float*) {
    __asm {
        PUSH EBP
        PUSH EBX
        PUSH ESI
        PUSH EDI
        SUB ESP,0x580
        LEA EBP,[ESP + 0x580]
        LEA EBX,[ESP + 0x80]
        MOV dword ptr [ESP],ECX
        MOV dword ptr [EBX + 0x18],EDX
#include "GameGarageNativeortho.inc"
        FSTP ST(0) // zero carried into the original inline matrix multiplication
        MOV EDI,dword ptr [ESP]
        LEA ESI,[EBP - 0x438]
        MOV ECX,16
        REP MOVSD
        LEA ESI,[EBP - 0x478]
        MOV ECX,16
        REP MOVSD
        MOV EAX,dword ptr [EBP - 0x50]
        MOV dword ptr [EDI],EAX
        ADD ESP,0x580
        POP EDI
        POP ESI
        POP EBX
        POP EBP
        RET
    }
}
__declspec(naked) static void __fastcall inverseAffine(NativeScoreTransform*, const NativeScoreTransform*) {
    __asm {
        PUSH EBP
        PUSH EBX
        PUSH ESI
        PUSH EDI
        SUB ESP,0x380
        LEA EBP,[ESP + 0x380]
        MOV dword ptr [ESP],ECX
        MOV ESI,EDX
        LEA EDI,[EBP - 0x1f8]
        MOV ECX,12
        REP MOVSD
#include "GameGarageNativeinverse_affine.inc"
        MOV EDI,dword ptr [ESP]
        LEA ESI,[EBP - 0x318]
        MOV ECX,12
        REP MOVSD
        ADD ESP,0x380
        POP EDI
        POP ESI
        POP EBX
        POP EBP
        RET
    }
}
__declspec(naked) static void __fastcall makeBox(NativeGarageBox*, const NativeScoreTransform*,
    const NativeScoreVector*, float) {
    __asm {
        PUSH EBP
        PUSH EBX
        PUSH ESI
        PUSH EDI
        SUB ESP,0x400
        LEA EBP,[ESP + 0x400]
        LEA EBX,[ESP + 0x80]
        MOV dword ptr [ESP],ECX
        MOV ESI,EDX
        LEA EDI,[EBP - 0x318]
        MOV ECX,12
        REP MOVSD
        MOV EAX,dword ptr [ESP + 0x414]
        MOV dword ptr [EBX + 0x10],EAX
        MOV EAX,dword ptr [ESP + 0x418]
        MOV dword ptr [EBP - 0x50],EAX
        XOR ECX,ECX
#include "GameGarageNativebox.inc"
        MOV EDI,dword ptr [ESP]
        LEA ESI,[EBP - 0x3c8]
        MOV ECX,6
        REP MOVSD
        ADD ESP,0x400
        POP EDI
        POP ESI
        POP EBX
        POP EBP
        RET 8
    }
}
__declspec(naked) static void __fastcall multiply4(NativeMatrix*, const NativeMatrix*, const NativeMatrix*) {
    __asm {
        PUSH EBX
        PUSH ESI
        PUSH EDI
        MOV EBX,ECX
        MOV ESI,EDX
        MOV EDX,dword ptr [ESP + 0x10]
        XOR EDI,EDI
        FLD dword ptr [lrcGarageFloat008fa5c4]
    matrix_row:
        FLD dword ptr [ESI + 0xc]
        FLD dword ptr [ESI + 8]
        FLD dword ptr [ESI + 4]
        FLD dword ptr [ESI]
        XOR ECX,ECX
    matrix_column:
        FLD dword ptr [EDX + ECX*4]
        FMUL st(0), ST(1)
        FADD ST(0),ST(5)
        FLD dword ptr [EDX + ECX*4 + 0x10]
        FMUL st(0), ST(3)
        FADDP st(1), st(0)
        FLD dword ptr [EDX + ECX*4 + 0x20]
        FMUL st(0), ST(4)
        FADDP st(1), st(0)
        FLD dword ptr [EDX + ECX*4 + 0x30]
        FMUL st(0), ST(5)
        FADDP st(1), st(0)
        FSTP dword ptr [EBX + ECX*4]
        INC ECX
        CMP ECX,4
        JL matrix_column
        FSTP ST(0)
        FSTP ST(0)
        FSTP ST(0)
        FSTP ST(0)
        ADD ESI,0x10
        ADD EBX,0x10
        INC EDI
        CMP EDI,4
        JL matrix_row
        FSTP ST(0)
        POP EDI
        POP ESI
        POP EBX
        RET 4
    }
}
__declspec(naked) static float __fastcall colorChannel(std::uint32_t) {
    __asm {
        PUSH ECX
        FILD dword ptr [ESP]
        FDIV dword ptr [lrcGarageFloat008fa5ec]
        POP ECX
        RET
    }
}
} // extern C

NativeMatrix matrix4(const NativeScoreTransform& value) {
    NativeMatrix output;
    for (std::int32_t column = 0; column < 4; ++column) {
        std::memcpy(output.m[column], value.columns + column * 3, 3 * sizeof(float));
        output.m[column][3] = column == 3 ? 1.0f : 0.0f;
    }
    return output;
}
NativeScoreTransform affine(const NativeMatrix& value) {
    NativeScoreTransform output;
    for (std::int32_t column = 0; column < 4; ++column)
        std::memcpy(output.columns + column * 3, value.m[column], 3 * sizeof(float));
    return output;
}
template<class T> struct LocalTable {
    ScoreNativeTable<T> value;
    LocalTable() { value.initialize(lrc_score_host::defaultAllocator); }
    ~LocalTable() { if (value.entries) value.allocator->methods->release(value.allocator, value.entries); }
};

} // namespace

namespace lrc::game {

bool GameGarageVisualServices::ProjectVinyl(NativeScoreVehicle& vehicle, NativeGarageVisualSetup& setup,
    NativeGarageSceneResource* selectedScene, NativeGaragePaintableTexture& paint,
    const NativeGarageVinylDefinition& definition, std::uint32_t color, std::int32_t textureId) {
    for (std::int32_t index = 0; index < vehicle.segmentCount; ++index) {
        auto& segment = vehicle.segments[index];
        if (!segment.independentTransform) composeSegment(&segment, nullptr);
        // Reload the native table after composition, as0045fc00 does.
        auto& updated = vehicle.segments[index];
        setup.methods->setNodeTransform(&setup, updated.visualNode, &updated.referenceTransform);
    }
    NativeScoreTransform physicalTransform;
    vehicle.controller.methods->writeTransform(&vehicle.controller, &physicalTransform);
    const auto physical4 = matrix4(physicalTransform);
    NativeMatrix inversePhysical;
    inverse4(&inversePhysical, &physical4);

    LocalTable<NativeGarageSceneNode*> nodes;
    LocalTable<std::int32_t> indices;
    CollectNodes(*selectedScene, nodes.value, indices.value, true);
    if (!nodes.value.count || nodes.value.count != indices.value.count) return false;
    auto* source = reinterpret_cast<NativeGarageTexture*>(resources::AcquireManagedTexture(textures_, textureId, 0));
    if (source) {
        //0045f99c retains this acquisition through the native process lifetime.
        //Keep its runtime refcount, but record the exact lease for host teardown.
        try { projectedVinylTextures_.push_back(textureId); }
        catch (...) { resources::ReleaseManagedTexture(textures_, textureId, 0); throw; }
    }
    if (!paint.working || !source) return false;

    ProjectionBasis basis;
    makeBasis(&basis, &definition.normal, &definition.position, definition.angle);
    NativeMatrix view;
    // 0045FF1F keeps the decal center in EDX; 0045FF58/59 push the up
    // vector and normal-offset point. 00460DDC also uses EDX for translation.
    lookAt(&view, &definition.position, &basis.origin, &basis.up);
    ProjectionVolume volume;
    makeVolume(&volume, definition.size);
    NativeMatrix viewOrthographic, projector;
    multiply4(&viewOrthographic, &view, &volume.orthographic);
    multiply4(&projector, &viewOrthographic, &volume.uv);

    bool failed = false;
    for (std::uint32_t nodeIndex = 0; nodeIndex < static_cast<std::uint32_t>(nodes.value.count); ++nodeIndex) {
        if (!nodes.value.entries[nodeIndex]->mesh) continue;
        const auto node4 = matrix4(*setup.methods->nodeTransform(&setup, indices.value.entries[nodeIndex]));
        NativeMatrix relative4, flipped4;
        multiply4(&relative4, &node4, &inversePhysical);
        NativeMatrix flip{};
        flip.m[0][0] = flip.m[1][1] = flip.m[3][3] = 1.0f;
        flip.m[2][2] = -1.0f;
        multiply4(&flipped4, &relative4, &flip);
        const auto relative = affine(flipped4);
        NativeMatrix projected4;
        multiply4(&projected4, &flipped4, &projector);
        const auto projected = affine(projected4);
        NativeScoreTransform inverseRelative;
        inverseAffine(&inverseRelative, &relative);
        NativeGarageBox box;
        makeBox(&box, &inverseRelative, &definition.position, volume.radius);

        NativeGarageTexture* destination = nullptr;
        NativeGarageImage16* image = nullptr;
        auto* mode = state.mode;
        if (mode->methods->mode(mode) == 1) image = paint.working;
        else destination = paint.texture;
        auto* mesh = nodes.value.entries[nodeIndex]->mesh;
        ScoreNativeTable<NativeGarageMeshPart>* batches[2] = {&mesh->opaque, &mesh->transparent};
        for (auto* batch : batches) {
            for (std::uint32_t partIndex = 0; partIndex < static_cast<std::uint32_t>(batch->count); ++partIndex) {
                auto* part = batch->entries + partIndex;
                if (!part->vertices) continue;
                //00460c01 selects row+00 (ShaderElement), then0066a50c at+2c.
                //Material at row+04 has a RET0 flags getter in the same slot;
                //calling it with this stack argument unbalances every batch.
                auto* element = part->element;
                if (!element->methods->hasTexture(element, paint.textureId)) continue;
                const NativeGarageUvRect rectangle{0.0f, 0.0f, 1.0f, 1.0f};
                const NativeGarageRgb tint{colorChannel((color >> 16) & 255u),
                    colorChannel((color >> 8) & 255u), colorChannel(color & 255u)};
                if (!NativeGarageRasterize(&box, &projected, &rectangle, source, destination, part,
                    3, 0, 0, 0, 1, &tint, 1, 1, 1, 0, 0, nullptr, 0, 3, image, &paint.pixelMask))
                    failed = true;
            }
        }
    }
    // 0045f99c acquires the managed texture without a matching release.
    return !failed;
}

void GameGarageVisualServices::ReleaseProjectedVinylTextures() {
    const auto leases = projectedVinylTextures_.size();
    for (const auto texture : projectedVinylTextures_)
        resources::ReleaseManagedTexture(textures_, texture, 0);
    projectedVinylTextures_.clear();
    LrcLog("[GARAGE_VINYL_TEXTURES] Retired %u process projection leases\n",
        static_cast<unsigned>(leases));
}

} // namespace lrc::game
