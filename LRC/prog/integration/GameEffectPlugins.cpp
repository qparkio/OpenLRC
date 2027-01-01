#include "GameEffectPlugins.h"
#include "GameProcessSceneLoadingEngine.h"
#include "GameActorEngine.h"
#include "GameDebugDrawing.h"
#include "GameFoundationBridge.h"
#include "GameNativeShaderBuffer.h"
#include "GameRenderBatch.h"
#include "GameRenderCache.h"
#include "GameState.h"
#include "game/GameCubemap.h"
#include "game/GameRendererRoutines.h"
#include "ScriptSys/NativeModuleLoader.h"
#include "recovery/foundation_datablock.h"
#include <algorithm>
#include <cmath>
#include <cstring>
#include <string>
#include <utility>
#include <vector>

namespace lrc::game {
namespace {
namespace dx = dagor_native::dx9;
using Object = NativeGameSceneDiagnosticObject;
using Environment = NativeGameSceneDiagnosticEnvironment;
using Matrix = NativeScoreTransform;
using Vector = NativeScoreVector;
constexpr std::uint32_t effectClass = 0x1867a06bu;
constexpr std::uint32_t resourceClass = 0x88b7a117u;
constexpr Matrix identity{{1,0,0, 0,1,0, 0,0,1, 0,0,0}};

void dispose(Object* object) {
    if (object) object->methods->destroy(object, 1);
}
using Instance = std::unique_ptr<Object, decltype(&dispose)>;

void __fastcall destroyEnvironment(Environment* environment, void*, std::uint32_t flags) {
    for (int i = 0; i < environment->objects.count; ++i) dispose(environment->objects.entries[i]);
    environment->objects.release();
    environment->~Environment();
    if (flags & 1) lrc_score_host::temporaryAllocator->methods->release(
        lrc_score_host::temporaryAllocator, environment);
}
void setTransform(Object* effect, Matrix transform, bool editEmitter) {
    constexpr auto world = 0xf2642399u, emitter = 0x767a7d3du;
    if (!editEmitter) {
        effect->methods->setParameter(effect, world, &transform);
        return;
    }
    // Editing separates the translated scale from the emitter's local axes.
    Matrix scale = identity;
    for (int i = 0; i < 3; ++i) {
        float* v = transform.columns + 3*i;
        const float length = std::sqrt(v[0]*v[0] + v[1]*v[1] + v[2]*v[2]);
        scale.columns[i*4] = length;
        if (length > 0) for (int j = 0; j < 3; ++j) v[j] /= length;
        scale.columns[9+i] = std::exchange(transform.columns[9+i], 0.0f);
    }
    effect->methods->setParameter(effect, world, &scale);
    effect->methods->setParameter(effect, emitter, &transform);
}

// Only the native PDL protocol crosses this boundary. In particular neither
// the C++ resource factory nor the collision host has the layout of a PDL.
class Resolver {
    resources::EffectReferenceResolver& refs_;
public:
    explicit Resolver(resources::EffectReferenceResolver& refs) : refs_(refs) {}
    virtual resources::ResourceHandle resolve(int index) { return refs_.Resolve(index); }
};
class CachedEffect final : public resources::ResourceEffect {
    Instance effect_;
public:
    explicit CachedEffect(Instance effect) : effect_(std::move(effect)) {}
    void Destroy() override { delete this; }
    void LoadParameters(const void* data, int length, resources::EffectReferenceResolver& refs) override {
        Resolver resolver(refs);
        auto* p = effect_.get();
        p->methods->load(p, data, length, &resolver);
    }
    Instance clone() {
        auto* p = effect_.get();
        return Instance(p->methods->clone(p), dispose);
    }
};

struct Particle {
    Vector center, x, y;
    std::uint32_t color;
    float du, dv, eu, ev, u, v, depth;
};
static_assert(sizeof(Particle) == 0x44);

class FxInterface {
    GameSceneEffectResources& owner_;
    int selected_ = 0;
    static dx::InitializingDriver* driver() { return GameRenderBatchServices::Required().state.driver; }
public:
    explicit FxInterface(GameSceneEffectResources& owner) : owner_(owner) {}
    virtual void setWorld(const dx::AffineTransform& matrix) {
        auto* d = driver();
        dx::Methods(*d).SetAffineTransform(d, 0x100, &matrix);
    }
    virtual Matrix inverseView() { return raceCamera.get<NativeGameCamera, 0>().inverse; }
    virtual void projection(dx::MatrixTransform& matrix) {
        auto* d = driver();
        float extents[4]{};
        dx::Methods(*d).GetWorldViewProjection(d, &matrix, extents);
    }
    virtual void sphere(const Vector& center, float radius, int, std::uint32_t color) {
        EngineDrawDebugSphere0067eb70(center.x, center.y, center.z, radius, color);
    }
    virtual void select(int shader) {
        if (shader < 0 || shader >= 3) return;
        owner_.SelectShader(selected_ = shader);
    }
    virtual void texture(int id) { owner_.SetTexture(selected_, id); }
    virtual void particles(const Particle* data, int count, int* order) {
        auto* buffer = reinterpret_cast<NativeGameShaderBuffer*>(owner_.CollisionEffects().Buffer());
        if (!buffer || !data || count <= 0) return;
        if (order) {
            for (int i = 0; i < count; ++i)
                if (order[i] < 0 || order[i] >= count) throw std::out_of_range("FX particle index");
            std::sort(order, order + count, [data](int a, int b) { return data[a].depth > data[b].depth; });
        }
        const auto cache = SetGameRenderCacheEnabled(0);
        struct RestoreCache {
            std::uint32_t previous;
            ~RestoreCache() { SetGameRenderCacheEnabled(static_cast<std::uint8_t>(previous)); }
        } restore{cache};
        EngineBeginRenderCall0064d138();
        try {
            const dagor_native::shaders::ShaderAffineMatrix world{{1,0,0, 0,1,0, 0,0,1, 0,0,0}};
            SetGameShaderWorldTransform(&world);
            for (int i = 0; i < count; ++i) {
                const auto& p = data[order ? order[i] : i];
                if (!(p.depth > 0)) continue;
                NativeDebugBillboardVertex quad[4];
                for (int j = 0; j < 4; ++j) {
                    const float u = float(j & 1), v = float(j >> 1);
                    const auto component = [&](float Vector::*field) {
                        return p.center.*field + (2*u-1) * (p.x.*field) + (2*v-1) * (p.y.*field);
                    };
                    quad[j] = {{component(&Vector::x),component(&Vector::y),component(&Vector::z)}, p.color,
                        p.u + u*p.du + v*p.eu, p.v + u*p.dv + v*p.ev};
                }
                constexpr int indices[]{0,1,2,1,3,2};
                AppendNativeShaderBufferGeometry(buffer, quad, 4, indices, 2);
            }
            FlushNativeShaderBuffer(buffer);
        } catch (...) {
            EngineEndRenderCall0064d7ec();
            throw;
        }
        EngineEndRenderCall0064d7ec();
    }
};

struct Factory {
    virtual Object* create() = 0;
    virtual void release() = 0;
    virtual const char* name() = 0;
    virtual bool isClass(std::uint32_t) = 0;
    virtual void bind(FxInterface*) = 0;
};

class Prototype final : public resources::EffectPrototype {
    dagor::script::NativeModuleRegistry& modules_;
    int module_;
    Factory* factory_ = nullptr;
    bool bound_ = false;
public:
    explicit Prototype(dagor::script::NativeModuleRegistry& modules, int module)
        : modules_(modules), module_(module) {}
    ~Prototype() override {
        if (factory_) {
            if (bound_) factory_->bind(nullptr);
            factory_->release();
        }
        modules_.unloadIfPresent(module_);
    }
    bool open() {
        const auto address = modules_.findExport(module_, "get_factory");
        if (!address) return false;
        using GetFactory = Factory* (__cdecl*)();
        factory_ = reinterpret_cast<GetFactory>(static_cast<std::uintptr_t>(address))();
        return factory_ && IsClass(effectClass) && ClassName() && *ClassName();
    }
    bool IsClass(std::uint32_t id) override { return factory_->isClass(id); }
    const char* ClassName() override { return factory_->name(); }
    void bind(FxInterface* fx) {
        factory_->bind(fx);
        bound_ = fx != nullptr;
    }
    resources::ResourceEffect* Create() override {
        Instance value(factory_->create(), dispose);
        return value ? new CachedEffect(std::move(value)) : nullptr;
    }
};

std::vector<std::string> modulesMatching(const char* mask, foundation::FileSystemRegistry& files) {
    std::vector<std::string> paths;
    if (!mask || !*mask) return paths;
    std::string directory(mask);
    directory.resize(directory.find_last_of("/\\") + 1);
    foundation::FileSearch query{};
    if (!files.FindFirst(mask, 0x10, &query)) return paths;
    struct CloseSearch {
        foundation::FileSystemRegistry& files;
        foundation::FileSearch& query;
        ~CloseSearch() { files.FindClose(query); }
    } guard{files,query};
    do {
        if (query.backendData[92] & 0x10) continue;
        const auto* name = reinterpret_cast<const char*>(query.backendData.data() + 4);
        const auto* end = static_cast<const char*>(std::memchr(name, 0, 88));
        if (!end || end - name <= 4 || _stricmp(end - 4, ".pdl") || std::strpbrk(name, "/\\:")) continue;
        // The engine loader appends the extension itself.
        paths.emplace_back(directory + std::string(name, end - 4));
    } while (files.FindNext(query));
    return paths;
}
}

void ReleaseSceneDiagnosticEffects(void*& owner) {
    auto* environment = static_cast<Environment*>(std::exchange(owner, nullptr));
    if (environment) (*environment->methods)(environment, 1);
}

void ConstructSceneDiagnosticEffects(void* storage, const foundation::DataBlock& definitions,
    resources::GameResources& resources, void*& owner) {
    if (!storage) throw std::invalid_argument("No diagnostic FX storage");
    static auto destroy = reinterpret_cast<Environment::Destroy>(&destroyEnvironment);
    auto* environment = new (storage) Environment{&destroy, {}};
    environment->objects.initialize(lrc_score_host::scoreAllocator);
    try {
        for (int i = 0; i < definitions.BlockCount(); ++i) {
            const auto& block = *definitions.GetBlock(i);
            const auto* name = block.GetStr("name", "");
            if (!*name || resources.ClassId(name) != resourceClass) continue;
            const auto id = resources.ResourceId(name);
            const auto handle = resources.Acquire(id);
            struct Ref {
                resources::GameResources& manager;
                int id;
                ~Ref() { manager.ReleaseId(id); }
            } reference{resources, id};
            auto* cached = dynamic_cast<CachedEffect*>(reinterpret_cast<resources::ResourceEffect*>(handle));
            if (!cached) continue;
            auto effect = cached->clone();
            if (!effect) continue;
            foundation::AffineMatrix fallback;
            static_assert(sizeof(fallback) == sizeof(identity));
            std::memcpy(&fallback, &identity, sizeof(identity));
            const auto value = block.GetMatrix("matrix", fallback);
            Matrix transform;
            std::memcpy(&transform, &value, sizeof(transform));
            setTransform(effect.get(), transform, block.GetBool("emmiterEditing") != 0);
            environment->objects.append(effect.get());
            effect.release();
        }
    } catch (...) {
        destroyEnvironment(environment, nullptr, 0);
        throw;
    }
    ReleaseSceneDiagnosticEffects(owner);
    owner = environment;
}

struct GameEffectPlugins::State {
    GameSceneEffectResources& owner;
    FxInterface renderer;
    resources::EffectPrototypeRegistry* registry = nullptr;
    std::vector<std::unique_ptr<Prototype>> modules;
    explicit State(GameSceneEffectResources& effects) : owner(effects), renderer(effects) {}
};

GameEffectPlugins::GameEffectPlugins(GameSceneEffectResources& owner)
    : state_(std::make_unique<State>(owner)) {}
GameEffectPlugins::~GameEffectPlugins() = default;
void GameEffectPlugins::Clear() {
    auto& s = *state_;
    if (!s.registry) return;
    // Cached effects and references into module code must go before the PDL.
    s.owner.Factories().ClearEffects();
    auto& prototypes = s.registry->Prototypes();
    for (const auto& module : s.modules)
        prototypes.erase(std::remove(prototypes.begin(), prototypes.end(), module.get()), prototypes.end());
    s.modules.clear();
    s.registry = nullptr;
}
void GameEffectPlugins::Load(resources::EffectPrototypeRegistry& registry, const char* mask) {
    Clear();
    auto& s = *state_;
    const auto paths = modulesMatching(mask, GameFoundationBridge::Required().Files());
    s.registry = &registry;
    if (paths.empty()) return; // installations without the optional scripts/fx directory
    auto& host = GameActorEngineServices::Required();
    try {
        for (const auto& path : paths) {
            const int handle = host.moduleLoader.load(path.c_str());
            if (handle < 0) continue;
            std::unique_ptr<Prototype> prototype;
            try { prototype = std::make_unique<Prototype>(host.modules, handle); }
            catch (...) { host.modules.unloadIfPresent(handle); throw; }
            if (!prototype->open() || registry.Find(prototype->ClassName())) continue;
            s.modules.push_back(std::move(prototype));
            registry.Prototypes().push_back(s.modules.back().get());
        }
    } catch (...) {
        Clear();
        throw;
    }
}
void GameEffectPlugins::Bind(resources::EffectPrototypeRegistry& registry, physics::CollisionFxInterface& fx) {
    auto& s = *state_;
    if (&fx != &s.owner.CollisionEffects() || s.registry != &registry)
        throw std::logic_error("FX registry or collision host belongs to another scene");
    try {
        for (auto* prototype : registry.Prototypes()) {
            auto* plugin = dynamic_cast<Prototype*>(prototype);
            if (plugin && plugin->IsClass(effectClass)) plugin->bind(&s.renderer);
        }
    } catch (...) {
        Clear();
        throw;
    }
}
}
