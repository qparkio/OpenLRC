#include "GameShadowPass.h"
#include "GameProjectionMath.h"
#include "game/GameCubemap.h"
#include "game/GamePhysicalVector.h"
#include "game/GameRendererRoutines.h"
#include "game/GameVehiclePhysicalRuntime.h"
#include "include/native_shader_globals.h"
#include <algorithm>
#include <cmath>
#include <cstring>
#include <windows.h>
#include <mmsystem.h>

namespace lrc::game {
namespace shadows {
namespace {
using vehicle_math::Vector;
using Matrix = dx9::MatrixTransform;
struct Light {
    NativeScoreVector direction;
    float intensity;
};

Light lighting(Group& group) {
    NativeScoreVector sum{};
    for (int i = 0; i < group.casters.count; ++i) {
        auto* caster = group.casters.entries[i];
        NativeActorPresentationData data;
        caster->methods->writePresentation(caster, &data);
        // The three directional RGB coefficients are stored in Y, Z, X order.
        auto luminance = [&](int base) {
            NativeScoreVector rgb;
            std::memcpy(&rgb, data.words + base, sizeof(rgb));
            return -(Vector(rgb).dot({0.299f, 0.587f, 0.114}));
        };
        Vector light(luminance(9), luminance(3), luminance(6));
        const auto magnitude = light.length();
        if (magnitude > 0.7f) light = light * (0.7f / magnitude);
        sum = (Vector(sum) + light).store();
    }
    const double length = Vector(sum).length();
    const float intensity = float((std::min)(1.0, length / group.casters.count));
    auto direction = Vector(sum).unit().store();
    auto& sphere = group.bounds;
    if (sphere.radius > 0.7f) {
        // The stored square is rounded once before the subtraction, also on x87.
        constexpr float heightSquared = 0.48999998f;
        const double vertical = -std::sqrt(double(sphere.radiusSquared) - heightSquared) / sphere.radius;
        if (direction.y > vertical) {
            const double factor =
                std::sqrt((1 - vertical * vertical) / (1 - double(direction.y) * direction.y));
            direction = {float(direction.x * factor), float(vertical), float(direction.z * factor)};
        }
    }
    return {direction, intensity};
}

Matrix makeView(Vector position, Vector light) {
    const Vector target = position + light;
    auto reference = position.cross(target);
    reference.x = float(reference.x);
    reference.y = float(reference.y);
    const auto forward = (target - position).unit();
    const auto side = reference.cross(forward);
    const float length = float(side.length());
    Vector right;
    if (length != 0) right = Vector(float(side.x), side.y, side.z) / length;
    right.x = float(right.x);
    const auto up = forward.cross(right);
    const Vector storedRight(right.x, right.y, float(right.z));
    return {{float(right.x), float(up.x), float(forward.x), 0, float(right.y), float(up.y), float(forward.y),
             0, float(right.z), float(up.z), float(forward.z), 0, float(-storedRight.dot(position)),
             float(-up.dot(position)), float(-Vector(forward.store()).dot(position)), 1}};
}

Matrix makeProjection(double radius) {
    const auto scale = float(1 / radius);
    return {{scale, 0, 0, 0, 0, scale, 0, 0, 0, 0, float(1 / (2 * radius)), 0, 0, 0, 0.5f, 1}};
}

Box receiverBounds(const Bounds& sphere, Vector light) {
    const auto center = Vector(sphere.position);
    const auto tip = center + light * 5;
    if (sphere.radius < 0) return {tip.store(), tip.store()};
    const double r = sphere.radius;
    return {{float((std::min)(center.x - r, tip.x)), float((std::min)(center.y - r, tip.y)),
             float((std::min)(center.z - r, tip.z))},
            {float((std::max)(center.x + r, tip.x)), float((std::max)(center.y + r, tip.y)),
             float((std::max)(center.z + r, tip.z))}};
}

Cache* receivers(Scene& scene, const Box& bounds) {
    const auto& table = scene.shadowGeometry;
    auto diagonalSquared = [](const Box& box) { return (Vector(box.maximum) - box.minimum).squared(); };
    const float limit = float(diagonalSquared(bounds) * 4);
    for (int i = 0; i < table.count; ++i) {
        auto* cache = table.entries[i];
        auto& b = cache->bounds;
        if (diagonalSquared(b) <= limit && bounds.minimum.x >= b.minimum.x &&
            bounds.minimum.y >= b.minimum.y && bounds.minimum.z >= b.minimum.z &&
            bounds.maximum.x <= b.maximum.x && bounds.maximum.y <= b.maximum.y &&
            bounds.maximum.z <= b.maximum.z) {
            renew(*cache);
            return cache;
        }
    }
    return buildCache(scene, bounds);
}

void trim(ScoreNativeTable<Cache*>& caches) {
    while (caches.count > 200) {
        int oldest = 0;
        for (int i = 1; i < caches.count; ++i)
            if (caches.entries[i]->expires < caches.entries[oldest]->expires) oldest = i;
        eraseCache(caches, oldest);
    }
    for (int i = 0; i < caches.count;)
        if (std::int32_t(timeGetTime()) > caches.entries[i]->expires)
            eraseCache(caches, i);
        else
            ++i;
}

template <class Fn> void render(Fn submit) {
    EngineBeginRenderCall0064d138();
    try {
        submit();
    } catch (...) {
        EngineEndRenderCall0064d7ec();
        throw;
    }
    EngineEndRenderCall0064d7ec();
}

void renderCasters(Renderer& r, Group& group, const Matrix& view, const Matrix& projection) {
    auto* driver = host().render.declarations.driver;
    auto& m = dx9::Methods(*driver);
    auto& globals = host().materials.globals;
    dx9::SavedRenderTarget saved{};
    m.SaveRenderTarget(driver, &saved);
    m.SetPrimaryTextureRenderTarget(driver, r.target, 0, 0);
    m.EnableDepth(driver, 0);
    m.ClearViewport(driver, 1, 0, 1, 0);
    float x = 0, y = 0, nearPlane = 0, farPlane = 0;
    Matrix original{};
    m.GetPerspective(driver, &x, &y, &nearPlane, &farPlane);
    m.GetMatrixTransform(driver, 2, &original);
    m.SetMatrixTransform(driver, 2, &view);
    m.SetMatrixTransform(driver, 3, &projection);
    auto restoreView = [&] {
        m.SetMatrixTransform(driver, 2, &original);
        m.SetPerspective(driver, x, y, nearPlane, farPlane);
        m.EnableDepth(driver, 1);
    };
    try {
        render([&] {
            sh::SetShaderGlobalInteger(globals, r.shadowNames.renderModel, 1);
            for (int i = 0; i < group.casters.count; ++i) {
                auto* caster = group.casters.entries[i];
                caster->methods->submit(caster, 0x3f800000);
            }
            sh::SetShaderGlobalInteger(globals, r.shadowNames.renderModel, 0);
        });
    } catch (...) {
        sh::SetShaderGlobalInteger(globals, r.shadowNames.renderModel, 0);
        restoreView();
        m.ApplySavedRenderTarget(driver, &saved);
        throw;
    }
    restoreView();

    m.SetPrimaryTextureRenderTarget(driver, r.blurredTarget, 0, 0);
    m.EnableDepth(driver, 0);
    sh::SetShaderGlobalTexture(globals, r.shadowNames.textureToBlur, r.targetId);
    const auto previous = SetGameRenderCacheEnabled(0);
    auto restore = [&] {
        SetGameRenderCacheEnabled(std::uint8_t(previous));
        m.ApplySavedRenderTarget(driver, &saved);
        m.EnableDepth(driver, 1);
    };
    try {
        render([&] { RenderGameDrawCall(&r.blurQuad, nullptr, 1); });
    } catch (...) {
        restore();
        throw;
    }
    restore();
}

void upload(Renderer& renderer, const Group& group, const Light& light, const Matrix& view,
            const Matrix& proj) {
    auto& globals = host().materials.globals;
    const auto& ids = renderer.shadowNames;
    auto set = [&](int id, float x, float y, float z, float w = 0) {
        const float values[4]{x, y, z, w};
        std::uint32_t words[4];
        std::memcpy(words, values, sizeof(words));
        sh::SetShaderGlobalVector(globals, id, words);
    };
    const Matrix toUv{{0.5f, 0, 0, 0, 0, -0.5f, 0, 0, 0, 0, 1, 0, 0.5f, 0.5f, 0, 1}};
    const auto world = projection::multiply(projection::multiply(view, proj), toUv);
    for (int i = 0; i < 3; ++i) {
        const auto* v = world.value + i;
        set(ids.worldToTexture[i], v[0], v[4], v[8], v[12]);
    }

    auto& p = group.bounds.position;
    auto& d = light.direction;
    set(ids.footPoint, p.x, p.y - 0.7f, p.z);
    set(ids.blurOrigin, p.x, p.y, p.z);
    if (group.casters.count > 1)
        set(ids.blurAxis, 0, 0, 0);
    else
        set(ids.blurAxis, 2 * d.x, 0, 2 * d.z);
    sh::SetShaderGlobalReal(globals, ids.intensity, light.intensity);
    sh::SetShaderGlobalReal(globals, ids.blurness, 0.02f);
    const float fade = float((std::abs(double(d.y)) - 0.5) * 0.35f + 0.15f);
    sh::SetShaderGlobalReal(globals, ids.fade, std::clamp(fade, 0.15f, 0.5f));
    sh::SetShaderGlobalTexture(globals, ids.texture, renderer.blurredTargetId);
    sh::SetShaderGlobalTexture(globals, ids.blurredTexture, renderer.blurredTargetId);
    sh::SetShaderGlobalInteger(globals, ids.type, 0);
    sh::SetShaderGlobalReal(globals, ids.backProjectionOffset, 0.3f);
}

void drawGroup(Scene& scene, Group& group) {
    if (!group.casters.count) return;
    const auto light = lighting(group);
    const auto view = makeView(group.bounds.position, light.direction);
    const auto proj = makeProjection(group.bounds.radius);
    auto* cache = receivers(scene, receiverBounds(group.bounds, light.direction));
    if (!cache || !cache->geometry.count) return;
    auto& renderer = *scene.shadowRenderer;
    renderCasters(renderer, group, view, proj);
    render([&] {
        upload(renderer, group, light, view, proj);
        auto* driver = host().render.declarations.driver;
        const auto& m = dx9::Methods(*driver);
        for (int i = 0; i < cache->geometry.count; ++i) {
            const auto& row = cache->geometry.entries[i];
            m.SetIndices(driver, row.indices, 0);
            m.BindVertexDeclaration(driver, row.declaration);
            m.SetVertexSource(driver, 0, row.vertices, row.stride);
            auto* buffer = static_cast<const dx9::VertexBufferMethods*>(row.vertices->vtableIdentity);
            const int count = int(buffer->SizeBytes(row.vertices)) / row.stride;
            RenderNativeGameShaderElement(renderer.element, 0, count, 0, row.faceCount);
        }
    });
}
} // namespace
} // namespace shadows

void __fastcall DrawNativeGameSceneShadows(NativeGameShaderScene* scene) {
    auto& groups = scene->shadowGroups;
    struct Reset {
        decltype(scene->shadowGroups)& groups;
        ~Reset() { shadows::clearGroups(groups); }
    } reset{groups};
    auto& service = shadows::host();
    auto& physical = service.physical;
    if (!physical.state.sceneShadowsEnabled || !scene->shadowRenderer || !scene->shadowTree ||
        (physical.cubemap.state.hdr && physical.cubemap.state.hdr->fieldc5) || !groups.count)
        return;
    shadows::trim(scene->shadowGeometry);
    auto* driver = service.render.declarations.driver;
    shadows::dx9::Methods(*driver).GetDriverCapabilities(driver);
    for (int i = 0; i < groups.count; ++i)
        shadows::drawGroup(*scene, *groups.entries[i]);
}
} // namespace lrc::game
