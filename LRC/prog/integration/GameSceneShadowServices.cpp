#include "GameSceneShadowServices.h"
#include "GameProcessCityShadowRenderer.h"
#include "GameProcessCityShadowTree.h"
#include "GameShadowPass.h"
#include "GameApplicationWorld.h"
#include <cstring>
#include "game/GameScreenQuad.h"
#include "include/native_shader_globals.h"
#include "include/native_dx9_texture_dispatch.h"
#include <new>
#include <stdexcept>
#include <utility>

namespace lrc::game {
namespace {
GameSceneShadowServices* activeShadows;
GameProcessCityShadowRenderer* activeRendererLeaf;

GameProcessFoundation& rendererProcess() {
    return activeRendererLeaf ? activeRendererLeaf->Foundation()
                              : GameSceneShadowServices::Required().process;
}
GameShaderMaterialServices& rendererMaterials() {
    return activeRendererLeaf ? activeRendererLeaf->Materials()
                              : GameSceneShadowServices::Required().materials;
}
GameRenderCacheServices& rendererCache() {
    return activeRendererLeaf ? activeRendererLeaf->RenderCache()
                              : GameSceneShadowServices::Required().render;
}
bool sameRendererOwners(GameSceneShadowServices& full, GameProcessCityShadowRenderer& leaf) {
    return &full.state.renderer == &leaf.RendererCell() && &full.process == &leaf.Foundation() &&
           &full.materials == &leaf.Materials() && &full.render == &leaf.RenderCache();
}
NativeGameSceneShadowRenderer*& rendererCell() {
    return activeRendererLeaf ? activeRendererLeaf->RendererCell()
                              : GameSceneShadowServices::Required().state.renderer;
}
} // namespace

void BindNativeCityShadowRendererLeaf(GameProcessCityShadowRenderer& owner) {
    if (activeRendererLeaf && activeRendererLeaf != &owner)
        throw std::logic_error("A different canonical native shadow renderer leaf is already active");
    if (activeShadows && !sameRendererOwners(*activeShadows, owner))
        throw std::logic_error(
            "Full scene shadows must borrow the same native renderer leaf cell and owners");
    activeRendererLeaf = &owner;
}
void UnbindNativeCityShadowRendererLeaf(GameProcessCityShadowRenderer& owner) {
    if (activeRendererLeaf != &owner) return;
    if (activeShadows)
        throw std::logic_error("Detach full scene shadow services before shutting down their renderer leaf");
    activeRendererLeaf = nullptr;
}
GameSceneShadowServices::GameSceneShadowServices(NativeGameSceneShadowState nativeState,
                                                 GameProcessFoundation& process,
                                                 GameApplicationWorldServices& world,
                                                 GameVehiclePhysicalRuntime& physical,
                                                 GameRenderCacheServices& render,
                                                 GameShaderMaterialServices& materials) noexcept
    : state(nativeState), process(process), world(world), physical(physical), render(render),
      materials(materials) {}
GameSceneShadowServices::~GameSceneShadowServices() {
    Deactivate();
}
void GameSceneShadowServices::Activate() {
    if (activeShadows && activeShadows != this) throw std::logic_error("Scene shadow owner already active");
    if (activeRendererLeaf && !sameRendererOwners(*this, *activeRendererLeaf))
        throw std::logic_error(
            "Full scene shadows must borrow the canonical native renderer leaf cell and owners");
    activeShadows = this;
}

void GameSceneShadowServices::Deactivate() noexcept {
    if (activeShadows == this) activeShadows = nullptr;
}
GameSceneShadowServices& GameSceneShadowServices::Required() {
    if (!activeShadows) throw std::logic_error("Canonical native scene shadow owner required");
    return *activeShadows;
}
void __fastcall QueueGameSceneShadow(streaming::StreamingScene* scene, void*,
                                     NativePhysicalSecondaryController* caster) {
    auto& nativeScene = GameSceneShadowServices::Required().world.engine.ShaderScene(*scene);
    QueueNativeGameSceneShadow(&nativeScene, nullptr, caster);
}
void __fastcall DrawGameSceneShadows(streaming::StreamingScene* scene) {
    auto& nativeScene = GameSceneShadowServices::Required().world.engine.ShaderScene(*scene);
    DrawNativeGameSceneShadows(&nativeScene);
}

namespace shadows {
void checkDriver(bool success, int line) {
    if (success) return;
    auto* driver = rendererCache().declarations.driver;
    auto& d = rendererProcess().Diagnostics();
    d.SetContext(sourcePath, line);
    d.FatalWithShutdown("Driver3d error:\n%s", dx9::Methods(*driver).GetDriverDiagnostic(driver));
    throw std::runtime_error("Shadow rendering failed");
}

namespace {
using Texture = dx9::Texture2DRecord;
constexpr sh::ShaderVertexChannel channels[] = {{{0x20000, 0, 0}}, {{0x10000, 3, 0}}};
int shaderName(const char* name) {
    return sh::FindMaterialShaderName(rendererMaterials().names, name);
}

void makeTarget(Texture*& texture, int& id, const char* name, int line) {
    auto* driver = rendererCache().declarations.driver;
    texture = dx9::Methods(*driver).CreateTextureImage(driver, nullptr, 512, 512, 0xc6, 1);
    checkDriver(texture != nullptr, line);
    const auto* sampler = static_cast<const dx9::TextureCommonMethods*>(texture->methods);
    sampler->SetFilter(texture, 2);
    sampler->SetAddress(texture, 4);
    sampler->SetBorderColor(texture, 0);
    rendererProcess().Diagnostics().SetContext(sourcePath, line);
    id = resources::RegisterManagedTexture(rendererMaterials().textures, name,
                                           reinterpret_cast<resources::RawTexture>(texture));
}
void releaseTarget(Texture*& texture, int& id, int line) {
    if (id >= 0) {
        rendererProcess().Diagnostics().SetContext(sourcePath, line);
        resources::UnregisterManagedTexture(rendererMaterials().textures, std::exchange(id, -1));
    }
    if (texture) {
        texture->methods->Release(texture);
        texture = nullptr;
    }
}

NativeGameShaderElement* makeElement(NativeGameShaderMaterial* material, int count, int line) {
    if (!(MatchGameShaderMaterialChannels(material, nullptr, nullptr, channels, count) & 0xff)) {
        auto& d = rendererProcess().Diagnostics();
        d.SetContext(sourcePath, line);
        d.FatalWithShutdown("invalid channels for this material!");
        throw std::runtime_error("Incompatible shadow shader channels");
    }
    auto* element = AcquireGameShaderMaterialElement(material, nullptr, nullptr, nullptr, nullptr);
    if (!element) throw std::runtime_error("Missing shadow shader element");
    AddGameShaderElementReference(element);
    return element;
}
int declaration(int count) {
    auto& registry = rendererCache().declarations;
    const auto stride = sh::ShaderMeshChannelStride(channels, count);
    const auto index = sh::FindOrCreateShaderMeshDeclaration(registry, channels, count, stride);
    if (index < 0 || index >= registry.declarations.storage.count)
        throw std::runtime_error("Missing shadow vertex declaration");
    return registry.declarations[index].driverHandle;
}

void makeQuad(NativeGameDrawCall& quad) {
    static constexpr float vertices[][5] = {
        {-1, -1, 0, 0, 1}, {1, -1, 0, 1, 1}, {-1, 1, 0, 0, 0}, {1, 1, 0, 1, 0}};
    static constexpr std::uint16_t indices[] = {2, 1, 0, 1, 2, 3};
    auto* driver = rendererCache().declarations.driver;
    const auto& m = dx9::Methods(*driver);
    quad.declaration = declaration(2);
    quad.stride = sh::ShaderMeshChannelStride(channels, 2);
    auto* vb = quad.vertices = m.CreateVertexBuffer(driver, 0, sizeof(vertices), 0);
    checkDriver(vb != nullptr, 0xf2);
    const auto* vm = static_cast<const dx9::VertexBufferMethods*>(vb->vtableIdentity);
    void* data = nullptr;
    checkDriver(vm->Lock(vb, 0, 0, &data, 4) && data, 0xf2);
    std::memcpy(data, vertices, sizeof(vertices));
    checkDriver(vm->Unlock(vb) != 0, 0xfb);
    auto* ib = quad.indices = m.CreateIndexBuffer(driver, sizeof(indices), 0);
    checkDriver(ib != nullptr, 0x100);
    const auto* im = static_cast<const dx9::IndexBufferMethods*>(ib->vtableIdentity);
    data = nullptr;
    checkDriver(im->Lock16(ib, 0, 0, &data, 4) && data, 0x100);
    std::memcpy(data, indices, sizeof(indices));
    checkDriver(im->Unlock(ib) != 0, 0x107);
    quad.vertexCount = 4;
    quad.faceCount = 2;
}

void initialize(Renderer& r) {
    r.references = 1;
    r.targetId = r.blurredTargetId = -1;
    foundation::DataBlock params;
    LoadGameDataBlockFile(params, "GameParams.blk");
    const auto& config = params.GetOrAddBlock("shadows");
    r.jointEnabled = config.GetBool("jointEnabled", false);
    r.jointCasterRadius = config.GetReal("jointCasterRadius", 10);
    makeTarget(r.target, r.targetId, "ShadowRenderTarget", 0x69);
    makeTarget(r.blurredTarget, r.blurredTargetId, "ShadowBlurredRenderTarget", 0x79);

    r.material = effect::createMaterial("shadow");
    r.element = makeElement(r.material, 1, 0x8e);
    r.declaration = declaration(1);
    auto& ids = r.shadowNames;
    ids.worldToTexture[0] = shaderName("WorldToTexture0");
    ids.worldToTexture[1] = shaderName("WorldToTexture1");
    ids.worldToTexture[2] = shaderName("WorldToTexture2");
    ids.blurOrigin = shaderName("BlurOrigin");
    ids.blurAxis = shaderName("BlurAxis");
    ids.texture = shaderName("ShadowTexture");
    ids.blurredTexture = shaderName("BlurredShadowTexture");
    ids.textureToBlur = shaderName("ShadowTextureToBlur");
    ids.footPoint = shaderName("ShadowFootPoint");
    ids.intensity = shaderName("ShadowIntensity");
    ids.blurness = shaderName("ShadowBlurness");
    ids.fade = shaderName("ShadowFade");
    ids.type = shaderName("ShadowType");
    ids.renderModel = shaderName("renderModelForShadow");
    ids.backProjectionOffset = shaderName("ShadowBackProjectionOffset");

    r.dynamicLightMaterial = effect::createMaterial("scene_dynamic_light");
    r.dynamicLightElement = makeElement(r.dynamicLightMaterial, 1, 0xbb);
    constexpr const char* lightNames[] = {"lightCenter", "lightColor", "lightAttenuation",
                                          "lightMinMultiplier", "lightRadiusHalfRcp"};
    for (int i = 0; i < 5; ++i)
        r.dynamicLightNames[i] = shaderName(lightNames[i]);
    r.blurMaterial = effect::createMaterial("shadow_blur");
    r.blurQuad.element = makeElement(r.blurMaterial, 2, 0xde);
    makeQuad(r.blurQuad);
}

void releaseRenderer(Renderer& r) {
    releaseTarget(r.target, r.targetId, 0x132);
    ReleaseGameShaderMaterial(r.material);
    ReleaseGameShaderElement(r.element);
    ReleaseGameShaderMaterial(r.dynamicLightMaterial);
    ReleaseGameShaderElement(r.dynamicLightElement);
    releaseTarget(r.blurredTarget, r.blurredTargetId, 0x13a);
    ReleaseGameShaderMaterial(r.blurMaterial);
    auto& quad = r.blurQuad;
    if (quad.vertices) dx9::ReleaseBufferResource(std::exchange(quad.vertices, nullptr));
    if (quad.indices) dx9::ReleaseBufferResource(std::exchange(quad.indices, nullptr));
    DestroyGameDrawCall(&quad);
}
} // namespace
} // namespace shadows

NativeGameSceneShadowRenderer* AcquireGameSceneShadowRenderer() {
    auto*& current = rendererCell();
    if (current) {
        ++current->references;
        return current;
    }
    auto* heap = lrc_score_host::temporaryAllocator;
    auto* storage = heap->methods->allocate(heap, sizeof(NativeGameSceneShadowRenderer));
    if (!storage) return nullptr;
    auto* renderer = new (storage) NativeGameSceneShadowRenderer{};
    try {
        shadows::initialize(*renderer);
    } catch (...) {
        shadows::releaseRenderer(*renderer);
        lrc_score_host::releaseAnyMemory(renderer);
        throw;
    }
    current = renderer;
    return current;
}

void __fastcall DestroyGameSceneShadowRenderer(NativeGameSceneShadowRenderer* renderer, void*,
                                               std::uint32_t flags) {
    rendererCell() = nullptr;
    auto& globals = rendererMaterials().globals;
    const auto& ids = renderer->shadowNames;
    shadows::sh::SetShaderGlobalTexture(globals, ids.textureToBlur, -1);
    shadows::sh::SetShaderGlobalTexture(globals, ids.texture, -1);
    shadows::sh::SetShaderGlobalTexture(globals, ids.blurredTexture, -1);
    shadows::releaseRenderer(*renderer);
    if (flags & 1) lrc_score_host::releaseAnyMemory(renderer);
}
} // namespace lrc::game
