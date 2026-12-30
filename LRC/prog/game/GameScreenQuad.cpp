#include "GameScreenQuad.h"
#include "GameRendererRoutines.h"
#include "integration/GameShaderStorage.h"
#include <new>
#include <stdexcept>
#include <string>

namespace lrc::game::effect {
namespace {
template <class T> T* allocate() {
    auto* a = lrc_score_host::scoreAllocator;
    auto* p = a->methods->allocate(a, sizeof(T));
    if (!p) throw std::bad_alloc();
    return new (p) T{};
}
struct Source {
    NativeGameMaterialSource* value = allocate<NativeGameMaterialSource>();
    Source() {
        try {
            ConstructGameMaterialSource(value);
        } catch (...) {
            lrc_score_host::releaseAnyMemory(value);
            throw;
        }
    }
    ~Source() { ReleaseGameMaterialSource(value); }
};
struct MeshData {
    NativeGameShaderMeshData value{};
    MeshData() { ConstructGameShaderMeshData(&value); }
    ~MeshData() { DestroyGameShaderMeshData(&value); }
};
} // namespace

NativeGameShaderMaterial* createMaterial(const char* shaderClass) {
    Source source;
    source.value->methods->setShaderClass(source.value, shaderClass);
    auto* material = CreateGameShaderMaterial(source.value, 0);
    if (!material) throw std::runtime_error(std::string("Missing screen shader ") + shaderClass);
    AddGameShaderMaterialReference(material);
    return material;
}
ScreenQuad::ScreenQuad(Layout layout) {
    auto& mesh = geometry;
    ConstructGameMeshPacking(&mesh);
    try {
        ResizeGameShaderTable(mesh.vertices, 4);
        mesh.vertices.entries[0] = {-1, -1, 0};
        mesh.vertices.entries[1] = {1, -1, 0};
        mesh.vertices.entries[2] = {-1, 1, 0};
        mesh.vertices.entries[3] = {1, 1, 0};
        if (!ResizeGameMeshFaces(&mesh, nullptr, 2)) throw std::bad_alloc();
        // The motion blur pass uses the opposite winding for the first triangle.
        if (layout == Layout::MotionBlur)
            mesh.faces.entries[0] = {{2, 1, 0}, 1, 0, 0};
        else
            mesh.faces.entries[0] = {{0, 1, 2}, 1, 0, 0};
        mesh.faces.entries[1] = {{1, 2, 3}, 1, 0, 0};
        if (!BuildGameMeshNormalGroups(&mesh) || !BuildGameMeshNormals(&mesh))
            throw std::runtime_error("Cannot build screen quad normals");
    } catch (...) {
        DestroyGameMeshPacking(&mesh);
        throw;
    }
}
ScreenQuad::~ScreenQuad() {
    DestroyGameMeshPacking(&geometry);
}
NativeGameShaderMesh* ScreenQuad::build(NativeGameShaderMaterial* material, const char* label) {
    MeshData data;
    auto& transform = GameShaderMeshServices::Required().defaultColorTransform;
    BuildGameShaderMeshData(&data.value, nullptr, &geometry, &material, 1, nullptr, &transform, 0);
    auto* mesh = allocate<NativeGameShaderMesh>();
    mesh->first.initialize(lrc_score_host::scoreAllocator);
    mesh->second.initialize(lrc_score_host::scoreAllocator);
    try {
        BuildGameShaderMesh(mesh, nullptr, &data.value, nullptr, label, nullptr);
        return mesh;
    } catch (...) {
        destroyMesh(mesh);
        throw;
    }
}
void destroyMesh(NativeGameShaderMesh* mesh) {
    if (!mesh) return;
    DestroyGameShaderMesh(mesh);
    lrc_score_host::releaseAnyMemory(mesh);
}
void drawMesh(NativeGameShaderMesh* mesh) {
    EngineBeginRenderCall0064d138();
    try {
        SubmitFirstGameShaderMesh(mesh);
        SubmitSecondGameShaderMesh(mesh);
    } catch (...) {
        EngineEndRenderCall0064d7ec();
        throw;
    }
    EngineEndRenderCall0064d7ec();
}
} // namespace lrc::game::effect
