#include "GameGarageRasterizer.h"
#include "GamePhysicalVector.h"
#include "ScoreAffineTransform.h"
#include "ScoreReplayServices.h"
#include "integration/LrcLog.h"
#include "recovery/managed_textures.h"
#include <cmath>
#include <cstring>

namespace {
using NativeMatrix = lrc::foundation::Matrix4x4;
using lrc::game::vehicle_math::Vector;
struct ProjectionBasis { NativeScoreVector up, origin; };
struct ProjectionVolume { NativeMatrix orthographic, uv; float radius; };

double minorDeterminant(const NativeMatrix& matrix, int row, int column) {
    double v[9];
    int at = 0;
    for (int c = 0; c < 4; ++c) {
        if (c == column) continue;
        for (int r = 0; r < 4; ++r)
            if (r != row) v[at++] = matrix.m[r][c];
    }
    return (v[4]*v[8] - v[5]*v[7])*v[0] - (v[8]*v[1] - v[7]*v[2])*v[3]
         + (v[1]*v[5] - v[2]*v[4])*v[6];
}

bool inverse4(NativeMatrix& inverse, const NativeMatrix& matrix) {
    double last = 0;
    for (int r = 0; r < 4; ++r) {
        for (int c = 0; c < 4; ++c) {
            double cofactor = minorDeterminant(matrix, r, c);
            if ((r + c) & 1) cofactor = -cofactor;
            inverse.m[c][r] = float(cofactor);
            if (!r && c == 3) last = cofactor;
        }
    }
    // The first three minors are stored as floats before expansion. The
    // fourth keeps its precision through the last product.
    const auto* row = matrix.m[0];
    const float det = float(double(row[0])*inverse.m[0][0] + double(row[1])*inverse.m[1][0]
        + double(row[2])*inverse.m[2][0] + row[3]*last);
    if (!std::isfinite(det) || det == 0) return false;
    for (auto& values : inverse.m)
        for (float& x : values) x /= det;
    return true;
}

NativeMatrix multiply4(const NativeMatrix& a, const NativeMatrix& b) {
    NativeMatrix product;
    for (int row = 0; row < 4; ++row) {
        for (int col = 0; col < 4; ++col) {
            double sum = 0;
            for (int k = 0; k < 4; ++k)
                sum += double(a.m[row][k]) * b.m[k][col];
            product.m[row][col] = float(sum);
        }
    }
    return product;
}

ProjectionBasis makeBasis(Vector normal, Vector center, double angle) {
    const auto sine = std::sin(angle), cosine = std::cos(angle);
    const auto up = std::abs(normal.y) < .7f
        ? Vector{-normal.z*sine, cosine, normal.x*sine}
        : Vector{sine, 0, cosine};
    return {up.store(), (center - normal).store()};
}

NativeMatrix lookAt(Vector center, Vector target, Vector up) {
    const Vector forward = (target - center).unit();
    const Vector right = up.cross(forward).unit();
    const Vector vertical = forward.cross(right);
    NativeMatrix result{};
    const Vector axes[] = {right, vertical, forward};
    for (int i = 0; i < 3; ++i) {
        auto axis = axes[i];
        if (i == 0) axis.z = float(axis.z);
        if (i == 2) { axis.y = float(axis.y); axis.z = float(axis.z); }
        result.m[0][i] = float(axis.x);
        result.m[1][i] = float(axis.y);
        result.m[2][i] = float(axis.z);
        result.m[3][i] = float(-axis.dot(center));
    }
    result.m[3][3] = 1;
    return result;
}

ProjectionVolume makeVolume(const float* size) {
    const double w = size[0], h = size[1];
    const double radius = std::sqrt(w*w + h*h) * .5;
    const double nearPlane = -.2f * radius, farPlane = .2f * radius;
    ProjectionVolume volume{};
    auto& ortho = volume.orthographic.m;
    ortho[0][0] = float(2 / w);
    ortho[1][1] = float(2 / h);
    ortho[2][2] = float(1 / (farPlane - nearPlane));
    ortho[3][2] = float(nearPlane / (nearPlane - farPlane));
    ortho[3][3] = 1;
    auto& uv = volume.uv.m;
    uv[0][0] = uv[3][0] = uv[3][1] = .5f;
    uv[1][1] = -.5f;
    uv[2][2] = uv[3][3] = 1;
    volume.radius = float(radius);
    return volume;
}

NativeScoreTransform inverseAffine(const NativeScoreTransform& matrix) {
    const auto axes = lrc::game::inverseAxes(matrix);
    NativeScoreTransform result;
    for (int i = 0; i < 9; ++i) result.columns[i] = float(axes[i]);
    const auto* t = matrix.columns + 9;
    for (int i = 0; i < 3; ++i) {
        const double a = result.columns[i];
        const double b = i == 0 ? result.columns[3] : axes[i + 3];
        result.columns[9 + i] = float(-a*t[0] - b*t[1] - axes[i + 6]*t[2]);
    }
    return result;
}

NativeGarageBox makeBox(const NativeScoreTransform& inverse, NativeScoreVector position, float radius) {
    const Vector center = lrc::game::TransformLocalPoint(inverse, position);
    const double span = double(2.84f) * radius * .5;
    const Vector half{span, span, span};
    return {(center - half).store(), (center + half).store()};
}

float colorChannel(std::uint32_t channel) { return float(channel) / 255.f; }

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
        if (!segment.independentTransform)
            segment.referenceTransform = ComposeLocalTransform(
                segment.transformOwner->transform, segment.localTransform);
        setup.methods->setNodeTransform(&setup, segment.visualNode, &segment.referenceTransform);
    }
    NativeScoreTransform physicalTransform;
    vehicle.controller.methods->writeTransform(&vehicle.controller, &physicalTransform);
    const auto physical4 = matrix4(physicalTransform);
    NativeMatrix inversePhysical;
    if (!inverse4(inversePhysical, physical4) || definition.size[0] == 0 || definition.size[1] == 0)
        return false;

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

    const auto basis = makeBasis(definition.normal, definition.position, definition.angle);
    const auto view = lookAt(definition.position, basis.origin, basis.up);
    const auto volume = makeVolume(definition.size);
    const auto projector = multiply4(multiply4(view, volume.orthographic), volume.uv);
    const NativeGarageRgb tint{colorChannel((color >> 16) & 255u),
        colorChannel((color >> 8) & 255u), colorChannel(color & 255u)};

    bool failed = false;
    for (std::uint32_t nodeIndex = 0; nodeIndex < static_cast<std::uint32_t>(nodes.value.count); ++nodeIndex) {
        if (!nodes.value.entries[nodeIndex]->mesh) continue;
        const auto node4 = matrix4(*setup.methods->nodeTransform(&setup, indices.value.entries[nodeIndex]));
        auto flipped = multiply4(node4, inversePhysical);
        for (auto& row : flipped.m) row[2] = -row[2];
        const auto projected = affine(multiply4(flipped, projector));
        const auto inverseRelative = inverseAffine(affine(flipped));
        const auto box = makeBox(inverseRelative, definition.position, volume.radius);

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
