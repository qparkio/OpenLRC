#include "GameRenderCache.h"
#include "GameActorStorage.h"
#include "GameNativeVertexData.h"
#include "GameProcessVideo.h"
#include "Shaders/RenderQueue.h"
#include "include/native_dx9_buffer_dispatch.h"
#include "LrcLog.h"
#include <cstring>
#include <stdexcept>
#include <utility>

namespace lrc::game {
namespace {
namespace shaders = dagor_native::shaders;
namespace dx9 = dagor_native::dx9;
GameRenderCacheServices* activeCache;
using Item = NativeGameRenderCacheItem;
using Rows = ScoreNativeTable<NativeGameShaderGeometry>;

void checkDriver(GameRenderCacheServices& owner, bool ok, const char* file, int line) {
    if (ok) return;
    auto& diagnostics = owner.foundation.Diagnostics();
    diagnostics.SetContext(file, line);
    auto* driver = owner.declarations.driver;
    diagnostics.FatalWithShutdown("Driver3d error:\n%s", dx9::Methods(*driver).GetDriverDiagnostic(driver));
}

void bindVertices(GameRenderCacheServices& owner, NativeGameGlobalVertexData& data) {
    constexpr auto file = "../..\\prog/engine/Shaders\\ShaderMesh.cpp";
    auto*& driver = owner.declarations.driver;
    checkDriver(owner, dx9::Methods(*driver).SetIndices(driver, data.indices, 0) != 0, file, 0x4d8);
    const auto& declaration = owner.declarations.declarations[data.declaration];
    checkDriver(owner, dx9::Methods(*driver).BindVertexDeclaration(driver, declaration.driverHandle) != 0,
                file, 0x4d9);
    checkDriver(owner,
                dx9::Methods(*driver).SetVertexSource(driver, 0, data.vertices, declaration.stride) != 0,
                file, 0x4da);
}

template <class Function, class Object> Function shaderMethod(Object* object, int index) {
    const auto* table = reinterpret_cast<const std::uintptr_t*>(object->reference.methods);
    return reinterpret_cast<Function>(table[index]);
}

struct GameDraws {
    using Item = NativeGameRenderCacheItem;
    GameRenderCacheServices& owner;
    NativeGameGlobalVertexData*& boundVertices = owner.state.boundVertices;
    shaders::ShaderTextureResolver*& dynamicTexture = owner.script.textureResolver;

    Item& item(int index) const { return owner.state.items.entries[index]; }
    std::uint32_t groupKey(const Item& item) const { return item.captured.groupIndex; }
    bool sameGroup(const Item& a, const Item& b) const {
        return a.captured.groupIndex == b.captured.groupIndex;
    }
    const NativeGameShaderCapture& capture(const Item& item) const { return item.captured; }
    shaders::detail::CapturedBytes bytes(const Item& item) const {
        return {item.captured.values.entries, item.captured.values.count};
    }
    std::uint32_t addressOf(const void* object) const { return reinterpret_cast<std::uintptr_t>(object); }
    bool applyTransform(const Item& item) const {
        owner.script.driver = reinterpret_cast<shaders::ShaderScriptDriver*>(owner.declarations.driver);
        return shaders::SetCachedShaderWorldTransform(owner.matrices, item.transformVersion, &item.transform);
    }
    void resetTransform() const {
        owner.script.driver = reinterpret_cast<shaders::ShaderScriptDriver*>(owner.declarations.driver);
        shaders::ClearShaderBindings(owner.matrices);
    }
    void bindVertices(NativeGameGlobalVertexData& data) const { game::bindVertices(owner, data); }
    void applyStencil(std::uint8_t mode) const {
        auto*& driver = owner.declarations.driver;
        dx9::Methods(*driver).SetStencilOperations(driver, 1, 1, mode ? 3 : 1);
        if (mode) dx9::Methods(*driver).SetStencilTestMask(driver, 8, 1, 0);
    }
    void render(Item& item, bool dynamicChanged) const {
        using Draw = void(__thiscall*)(NativeGameShaderElement*, int, int, int, int, std::uint8_t,
                                       std::uint32_t, NativeGameShaderCapture*);
        auto& cache = owner.state.scalar;
        auto& row = *item.geometry;
        shaderMethod<Draw>(row.element, 8)(row.element, cache.firstVertex, cache.vertexCount, row.firstFace,
                                           cache.faceCount, cache.stateChanged, dynamicChanged,
                                           &item.captured);
    }
    std::int32_t* indices(int count) const {
        auto& sorted = owner.state.sorted;
        if (count > owner.state.items.count) throw shaders::RenderElementCacheStorageBoundary();
        if (count > sorted.capacity) {
            auto* memory = sorted.allocator;
            auto* data = memory->methods->reallocate(memory, sorted.entries, count * sizeof(int));
            if (!data) throw std::bad_alloc();
            sorted.entries = static_cast<std::int32_t*>(data);
            sorted.capacity = memory->methods->blockSize(memory, data) / sizeof(int);
            if (sorted.capacity < count) throw std::bad_alloc();
        }
        sorted.count = count;
        return sorted.entries;
    }
};

Item* reserveItem(GameRenderCacheServices& owner) {
    if (!owner.script.cachedRenderingMode) {
        auto& diagnostics = owner.foundation.Diagnostics();
        diagnostics.SetContext("../..\\prog/engine/Shaders\\RElemCache.cpp", 0x10a);
        diagnostics.FatalWithShutdown("cannot addItem - cache disabled!");
    }
    auto& table = owner.state.items;
    auto& used = owner.state.scalar.used;
    if (used < 0 || used > table.count) throw shaders::RenderElementCacheStorageBoundary();
    if (used == table.count) {
        const int at = AppendActorSlot(table, 128);
        auto& item = table.entries[at];
        item = {};
        item.order = -1;
        item.captured.values.initialize(lrc_score_host::defaultAllocator);
    }
    return &table.entries[used++];
}

bool captureItem(const shaders::RenderElementCache& cache, Item& item) {
    auto* element = item.geometry->element;
    using Capture = std::uint8_t(__thiscall*)(NativeGameShaderElement*, NativeGameShaderCapture*);
    if (!shaderMethod<Capture>(element, 7)(element, &item.captured)) return false;
    item.stencilMode = cache.stencilMode;
    item.transformVersion = cache.transformVersion;
    if (item.transformVersion) std::memcpy(&item.transform, cache.transform.data(), sizeof(item.transform));
    item.order = cache.order;
    return true;
}

void enqueue(GameRenderCacheServices& owner, NativeGameShaderGeometry& row) {
    // The probes are virtual calls even though no bounds are retained.
    auto& buffers = *row.vertexData;
    const auto* indexMethods = static_cast<const dx9::IndexBufferMethods*>(buffers.indices->vtableIdentity);
    indexMethods->Flags(buffers.indices);
    indexMethods->SizeBytes(buffers.indices);
    static_cast<const dx9::VertexBufferMethods*>(buffers.vertices->vtableIdentity)
        ->SizeBytes(buffers.vertices);

    auto& item = *reserveItem(owner);
    item.geometry = &row;
    try {
        using Texture = int(__thiscall*)(NativeGameShaderMaterial*);
        if (shaderMethod<Texture>(row.material, 11)(row.material) != -1)
            item.dynamicTexture = owner.script.textureResolver;
        if (captureItem(owner.state.scalar, item)) return;
    } catch (...) {
        shaders::CancelRenderElementCacheItem(owner.state.scalar);
        throw;
    }
    shaders::CancelRenderElementCacheItem(owner.state.scalar);
}
} // namespace
GameRenderCacheServices::~GameRenderCacheServices() {
    Deactivate();
}
void GameRenderCacheServices::Activate() {
    if (activeCache && activeCache != this) throw std::logic_error("Another native render cache is active");
    activeCache = this;
}
void GameRenderCacheServices::Deactivate() noexcept {
    if (activeCache == this) {
        activeCache = nullptr;
    }
}
GameRenderCacheServices& GameRenderCacheServices::Required() {
    if (!activeCache) {
        LrcLog("[RENDER_CACHE] GameRenderCacheServices::Required() fallback lazy initialization\n");
        static std::int32_t s_dynamicTexture = -1;
        static dagor_native::shaders::RenderElementCache s_scalar(s_dynamicTexture);
        static ScoreNativeTable<NativeGameRenderCacheItem> s_cacheItems{};
        static ScoreNativeTable<std::int32_t> s_cacheSorted{};
        s_cacheItems.initialize(GameFoundationBridge::Required().ScoreAllocator());
        s_cacheSorted.initialize(GameFoundationBridge::Required().ScoreAllocator());
        static NativeGameGlobalVertexData* s_boundVertices = nullptr;
        static std::uint32_t s_words934918[3] = {0, 0, 0};

        static NativeGameRenderCacheState s_renderCacheState{s_scalar, s_cacheItems, s_cacheSorted,
                                                             s_boundVertices, s_words934918};

        static dagor_native::shaders::ShaderValueTable<dagor_native::shaders::ShaderMeshDeclaration>
            s_meshDecls{};
        static lrc::foundation::ContainerAllocator* s_tempArrays = nullptr;
        static lrc::foundation::ContainerAllocator* s_scoreArrays = nullptr;
        if (!s_tempArrays)
            s_tempArrays = &GameFoundationBridge::Required().CapturedAllocator(
                GameFoundationBridge::Required().DefaultAllocator());
        if (!s_scoreArrays)
            s_scoreArrays = &GameFoundationBridge::Required().CapturedAllocator(
                GameFoundationBridge::Required().ScoreAllocator());

        static dagor_native::shaders::ShaderMeshDeclarationRuntime s_meshDeclRuntime{
            s_meshDecls,
            s_tempArrays,
            s_scoreArrays,
            GameProcessVideo::Required().Driver().current,
            GameFoundationBridge::Required().Diagnostics(),
            nullptr,
            nullptr};

        static dagor_native::shaders::ShaderMatrixRuntime s_shaderMatrices{};
        static dagor_native::shaders::ShaderScriptRuntime s_shaderScript{};
        s_shaderScript.colorWriteMask = 0x0F; // 0092B7D4 PE initial value

        static foundation::LifecycleExitRegistration s_dummyExits{nullptr,
                                                                  [](void*, void (*)(void*), void*) {}};

        static GameRenderCacheServices s_fallback(s_renderCacheState, GameFoundationBridge::Required(),
                                                  s_meshDeclRuntime, s_shaderMatrices, s_shaderScript,
                                                  s_dummyExits);
        s_fallback.Activate();
    }
    return *activeCache;
}

void InitializeGameRenderCacheClassState() {
    auto& owner = GameRenderCacheServices::Required();
    auto& state = owner.state;
    auto& words = state.words934918;
    words[0] = words[2] = 0;
    words[1] = 1;
    state.items.initialize(owner.foundation.RequiredDefaultAllocator());
    owner.exits.add(
        owner.exits.context,
        [](void* context) {
            auto& table = *static_cast<ScoreNativeTable<Item>*>(context);
            for (int i = 0; i < table.count; ++i)
                table.entries[i].captured.values.release();
            table.release();
        },
        &state.items);
    state.scalar.transformVersion = 0;
    state.sorted.initialize(lrc_score_host::defaultAllocator);
    owner.exits.add(
        owner.exits.context,
        [](void* context) { static_cast<ScoreNativeTable<std::int32_t>*>(context)->release(); },
        &state.sorted);
}
void FlushGameRenderCache() {
    auto& owner = GameRenderCacheServices::Required();
    GameDraws draws{owner};
    shaders::detail::RenderQueue<GameDraws>(draws, owner.state.scalar)
        .flush(owner.script.cachedRenderingMode != 0);
}
void ResetGameRenderCacheCounters() {
    shaders::ResetRenderElementCacheCounters(GameRenderCacheServices::Required().state.scalar);
}
void __fastcall RenderGameDrawCall(NativeGameDrawCall* draw, void*, std::uint8_t indexed) {
    constexpr auto file = "../..\\prog/engine/Shaders\\shaders.cpp";
    auto& owner = GameRenderCacheServices::Required();
    auto*& driver = owner.declarations.driver;
    const bool useIndices = indexed && draw->indices;
    if (useIndices)
        checkDriver(owner, dx9::Methods(*driver).SetIndices(driver, draw->indices, 0) != 0, file, 0x10a);
    checkDriver(owner, dx9::Methods(*driver).BindVertexDeclaration(driver, draw->declaration) != 0, file,
                0x10c);
    checkDriver(owner, dx9::Methods(*driver).SetVertexSource(driver, 0, draw->vertices, draw->stride) != 0,
                file, 0x10d);
    RenderNativeGameShaderElement(draw->element, draw->firstVertex, useIndices ? draw->vertexCount : 0,
                                  useIndices ? draw->firstFace : -1, draw->faceCount);
}
void __fastcall DestroyGameDrawCall(NativeGameDrawCall* draw) {
    if (auto* element = std::exchange(draw->element, nullptr)) ReleaseActorReference(&element->reference);
}

std::uint32_t __fastcall SetGameRenderCacheEnabled(std::uint8_t enabled) {
    auto& owner = GameRenderCacheServices::Required();
    auto& mode = owner.script.cachedRenderingMode;
    if (mode == enabled) return mode;
    mode = enabled;
    if (enabled) shaders::ResetRenderElementCache(owner.state.scalar);
    return !enabled;
}
std::uint32_t GameRenderCacheEnabled() {
    return GameRenderCacheServices::Required().script.cachedRenderingMode;
}
NativeGameRenderCacheItem* ReserveGameRenderCacheItem() {
    return reserveItem(GameRenderCacheServices::Required());
}
std::uint32_t __fastcall CaptureGameRenderCacheItem(NativeGameRenderCacheItem* item) {
    return captureItem(GameRenderCacheServices::Required().state.scalar, *item);
}
void __fastcall BindGameShaderMeshVertices(NativeGameGlobalVertexData* data) {
    bindVertices(GameRenderCacheServices::Required(), *data);
}
void __stdcall SubmitGameShaderGeometryRows(Rows* rows) {
    auto& owner = GameRenderCacheServices::Required();
    const bool cached = owner.script.cachedRenderingMode != 0;
    NativeGameGlobalVertexData* bound = nullptr;
    for (int i = 0; i < rows->count; ++i) {
        auto& row = rows->entries[i];
        if (!row.element) continue;
        if (cached) {
            enqueue(owner, row);
        } else {
            if (bound != row.vertexData) {
                bound = row.vertexData;
                bindVertices(owner, *bound);
            }
            RenderNativeGameShaderElement(row.element, row.firstVertex, row.vertexCount, row.firstFace,
                                          row.faceCount);
        }
    }
}
} // namespace lrc::game
