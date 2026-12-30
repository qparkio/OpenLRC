#include "GamePostFXPass.h"
#include "game/GameTrackStorage.h"
#include <algorithm>
#include <cstring>
#include <new>
#include <stdexcept>

namespace lrc::game {
using namespace postfx;
namespace {
GamePostFXServices* activePostFX;
void __fastcall beginFrame(NativeGameRenderModule*, void*, int) {}
void __fastcall idle(NativeGameRenderModule*) {}
const char* __fastcall moduleName(NativeGameRenderModule*) {
    return "postfx2helper";
}
const NativeGameRenderModuleLifecycleMethods moduleMethods{
    reinterpret_cast<decltype(moduleMethods.beforeFrame)>(&ActGamePostFX),
    reinterpret_cast<decltype(moduleMethods.beginFrame)>(&beginFrame),
    reinterpret_cast<decltype(moduleMethods.beforeDraw)>(&idle),
    reinterpret_cast<decltype(moduleMethods.draw)>(&idle),
    reinterpret_cast<decltype(moduleMethods.beginTick)>(&idle),
    reinterpret_cast<decltype(moduleMethods.act)>(&idle),
    reinterpret_cast<decltype(moduleMethods.name)>(&moduleName)};
const NativeGameRenderPipelineMethods rendererMethods{
    reinterpret_cast<decltype(rendererMethods.draw)>(&RenderGamePostFX)};

void __fastcall destroyRenderer(void* singleton, void*, unsigned flags) {
    auto* r =
        reinterpret_cast<Renderer*>(static_cast<char*>(singleton) - offsetof(Renderer, singletonMethods));
    auto& s = state();
    if (s.owner == r) {
        if (s.initialized) ReleaseGamePostFX();
        s.owner = nullptr;
    }
    if (r->material) ReleaseGameShaderMaterial(r->material);
    r->material = nullptr;
    if (s.instances) --s.instances;
    if (flags & 1) lrc_score_host::releaseAnyMemory(r);
}
const std::uintptr_t singletonMethods[]{reinterpret_cast<std::uintptr_t>(&destroyRenderer)};
template <typename T> void __cdecl releaseTable(void* table) {
    static_cast<ScoreNativeTable<T>*>(table)->release();
}
template <typename T> void capture(ScoreNativeTable<T>& table) {
    auto& h = effect::host();
    table.initialize(h.foundation.RequiredScoreAllocator());
    h.exits.add(h.exits.context, &releaseTable<T>, &table);
}
void releaseKernel(void* kernel) {
    DestroyGameGaussian(static_cast<NativePostFXGaussian*>(kernel));
}
void releaseName(void* name) {
    track_storage::Release(*static_cast<NativeScoreString*>(name));
}
} // namespace
GamePostFXServices::GamePostFXServices(NativeGamePostFXState state, GameFoundationBridge& foundation,
                                       GameIniFiles& files, resources::ManagedTextureManager& textures,
                                       dagor_native::shaders::ShaderNameRegistry& names,
                                       math::MathDispatchProvider& math,
                                       foundation::LifecycleExitRegistration exits) noexcept
    : state(state), foundation(foundation), files(files), textures(textures), names(names), math(math),
      exits(exits) {}
GamePostFXServices::~GamePostFXServices() {
    Deactivate();
}
void GamePostFXServices::Activate() {
    if (activePostFX && activePostFX != this) throw std::logic_error("Different PostFX owners are active");
    activePostFX = this;
}
void GamePostFXServices::Deactivate() noexcept {
    if (activePostFX == this) activePostFX = nullptr;
}
GamePostFXServices& GamePostFXServices::Required() {
    if (!activePostFX) throw std::logic_error("Canonical PostFX owners and rendering adapters are required");
    return *activePostFX;
}
void InitializeGamePostFXStatics() {
    auto& host = effect::host();
    auto& s = host.state;
    s.tags[0] = 0;
    s.tags[1] = 1;
    for (int i = 0; i < 25; ++i)
        s.tags[i + 2] = 100 + i;
    constexpr std::uint32_t tail[]{0xd89b17a4u, 0x37db46e3u, 0x20cb50aeu,
                                   0x7ae6fd70u, 0xc03e9cc2u, 0x44594e50u};
    std::copy_n(tail, 6, s.tags + 27);
    for (int i = 2; i >= 0; --i) {
        auto* kernel = ConstructGameGaussian(&s.gaussian[i]);
        host.exits.add(host.exits.context, &releaseKernel, kernel);
    }
    capture(s.horizontalOffsets);
    capture(s.verticalOffsets);
    capture(s.horizontalWeights);
    capture(s.verticalWeights);
    auto& m = s.module.module;
    m.methods = reinterpret_cast<const NativeGameRenderModuleMethods*>(&moduleMethods);
    const int priority = 300;
    std::memcpy(m.unknown04, &priority, sizeof(priority));
    m.mask = 3;
    m.flags = 3;
    track_storage::Initialize(s.filename, true);
    host.exits.add(host.exits.context, &releaseName, &s.filename);
}

NativeGamePostFXRenderer* RequiredGamePostFXRenderer() {
    auto& s = state();
    if (s.owner) return s.owner;
    if (s.instances) throw std::logic_error("Duplicate PostFX renderer");
    auto* a = effect::host().foundation.RequiredScoreAllocator();
    auto* memory = a->methods->allocate(a, sizeof(Renderer));
    if (!memory) throw std::bad_alloc();
    auto* r = new (memory) Renderer{};
    r->methods = &rendererMethods;
    r->singletonMethods = singletonMethods;
    std::fill_n(r->textureIds, 5, -1);
    ++s.instances;
    return s.owner = r;
}
void __fastcall InitializeGamePostFX(foundation::IniReader& parser) {
    auto& s = state();
    if (s.initialized) release(*s.owner);
    s.initialized = 0;
    lrc_score_host::assignString(&s.filename, parser.Filename().c_str());
    configure(*RequiredGamePostFXRenderer(), parser);
    s.initialized = 1;
}
void ReleaseGamePostFX() {
    auto& s = state();
    if (s.initialized) {
        release(*s.owner);
        s.initialized = 0;
    }
    lrc_score_host::assignString(&s.filename, "");
}
void ResetGamePostFX() {
    auto& s = state();
    if (!s.initialized) return;
    release(*s.owner);
    s.initialized = 0;
    foundation::IniReader settings;
    settings.LoadFileAndSelect(track_storage::Text(s.filename), nullptr, effect::host().files);
    configure(*s.owner, settings);
    s.initialized = 1;
}
} // namespace lrc::game
