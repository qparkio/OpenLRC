#include "GameNativeVertexData.h"
#include "GameShaderMaterialBridge.h"
#include "GameNativeVertexStreams.h"
#include <cstring>
#include <new>
#include <stdexcept>

namespace lrc::game {
namespace {
namespace shaders = dagor_native::shaders;
GameNativeVertexDataServices* activeVertexData;

const char* __fastcall vertexSourceName(NativeActorReferenceObject*, void*) {
    return "GlobalVertexDataSrc";
}
const char* __fastcall vertexDataName(NativeActorReferenceObject*, void*) {
    return "GlobalVertexData";
}
std::uint32_t __fastcall vertexQuery18(NativeActorReferenceObject*, void*, std::uint32_t) {
    return 0;
}

struct Progress final : shaders::ShaderMeshProgress {
    NativeGameMaterialElementProgress* callback;
    void Step(const char* source, std::int32_t line) override {
        callback->methods->step(callback, source, line);
    }
};
NativeGameVertexDataMethods makeVertexMethods(bool source) {
    NativeGameVertexDataMethods methods{
        ActorReferenceMethods(),
        reinterpret_cast<decltype(NativeGameVertexDataMethods::query18)>(&vertexQuery18)};
    methods.reference.destroy =
        source
            ? reinterpret_cast<decltype(NativeActorReferenceMethods::destroy)>(
                  &DestroyGameGlobalVertexDataSource)
            : reinterpret_cast<decltype(NativeActorReferenceMethods::destroy)>(&DestroyGameGlobalVertexData);
    methods.reference.className =
        source ? reinterpret_cast<decltype(NativeActorReferenceMethods::className)>(&vertexSourceName)
               : reinterpret_cast<decltype(NativeActorReferenceMethods::className)>(&vertexDataName);
    return methods;
}
struct VertexInput final : foundation::ByteInput {
    NativeGameVertexDataInput* input;
    void Read(void* destination, std::int32_t bytes) override {
        input->methods->read(input, destination, bytes);
    }
};
} // namespace

GameNativeVertexDataServices::GameNativeVertexDataServices(
    NativeGameVertexDataState nativeState, GameFoundationBridge& foundation, GameActorEngineServices& actors,
    dagor_native::shaders::ShaderMeshDeclarationRuntime& declarations) noexcept
    : state(nativeState), foundation(foundation), actors(actors), declarations(declarations) {}
GameNativeVertexDataServices::~GameNativeVertexDataServices() {
    Deactivate();
}
void GameNativeVertexDataServices::Activate() {
    if (activeVertexData && activeVertexData != this)
        throw std::logic_error("Native vertex data owner already active");
    activeVertexData = this;
    NativeGameGlobalVertexDataSourceMethods();
    NativeGameGlobalVertexDataMethods();
}
void GameNativeVertexDataServices::Deactivate() noexcept {
    if (activeVertexData == this) activeVertexData = nullptr;
}
GameNativeVertexDataServices& GameNativeVertexDataServices::Required() {
    if (!activeVertexData) throw std::logic_error("Native vertex data owner is not active");
    return *activeVertexData;
}
const NativeGameVertexDataMethods& NativeGameGlobalVertexDataSourceMethods() {
    static const NativeGameVertexDataMethods methods = makeVertexMethods(true);
    return methods;
}
const NativeGameVertexDataMethods& NativeGameGlobalVertexDataMethods() {
    static const NativeGameVertexDataMethods methods = makeVertexMethods(false);
    return methods;
}
NativeGameGlobalVertexData* __fastcall ConstructGameGlobalVertexData(NativeGameGlobalVertexData* data) {
    ConstructActorReference(data->reference);
    data->reference.methods = &NativeGameGlobalVertexDataMethods().reference;
    data->vertices = nullptr;
    data->indices = nullptr;
    data->declaration = -1;
    return data;
}

void __fastcall ReleaseGameGlobalVertexData(NativeGameGlobalVertexData* data) {
    data->reference.methods = &NativeGameGlobalVertexDataMethods().reference;
    if (data->vertices) dagor_native::dx9::ReleaseBufferResource(data->vertices);
    data->vertices = nullptr;
    if (data->indices) dagor_native::dx9::ReleaseBufferResource(data->indices);
    data->indices = nullptr;
    DestroyActorReference(data->reference);
}

void __fastcall DestroyGameGlobalVertexData(NativeGameGlobalVertexData* data, void*, std::uint32_t flags) {
    ReleaseGameGlobalVertexData(data);
    if (flags & 1) lrc_score_host::releaseAnyMemory(data);
}

void __fastcall UploadGameGlobalVertexData(NativeGameGlobalVertexData* data, void*,
                                           NativeGameGlobalVertexDataSource* source,
                                           NativeGameMaterialElementProgress* callback) {
    auto& owner = GameNativeVertexDataServices::Required();
    Progress progress;
    progress.callback = callback;
    GameNativeVertexStreams(*source).view().Upload(owner.declarations, data->vertices, data->indices,
                                                   data->declaration, callback ? &progress : nullptr);
}

NativeGameGlobalVertexDataSource* __fastcall ConstructGameGlobalVertexDataSourceAt(
    NativeGameGlobalVertexDataSource* data) {
    ConstructActorReference(data->reference);
    data->reference.methods = &NativeGameGlobalVertexDataSourceMethods().reference;
    auto* allocator = lrc_score_host::defaultAllocator;
    data->vertices.initialize(allocator);
    data->indices16.initialize(allocator);
    data->indices32.initialize(allocator);
    data->channels.initialize(allocator);
    data->vertexCount = data->property40 = data->property44 = data->stride = 0;
    return data;
}

NativeGameGlobalVertexDataSource* __fastcall ConstructGameGlobalVertexDataSourceWithChannels(
    NativeGameGlobalVertexDataSource* data, void*, const shaders::ShaderVertexChannel* source,
    std::int32_t count) {
    if (count < 0 || count > INT32_MAX / int(sizeof(*source)) || (count && !source))
        throw std::invalid_argument("Invalid vertex channel array");
    ConstructGameGlobalVertexDataSourceAt(data);
    try {
        auto& table = data->channels;
        auto* allocator = table.allocator;
        const auto bytes = count * sizeof(*source);
        table.entries =
            static_cast<shaders::ShaderVertexChannel*>(allocator->methods->allocate(allocator, bytes));
        if (table.entries) {
            table.capacity = allocator->methods->blockSize(allocator, table.entries) / sizeof(*source);
            table.count = count;
            if (count) std::memmove(table.entries, source, bytes);
            data->stride = shaders::ShaderMeshChannelStride(table.entries, count);
        } else if (count) {
            throw std::bad_alloc();
        }
    } catch (...) {
        ReleaseGameGlobalVertexDataSource(data);
        throw;
    }
    return data;
}

void __fastcall ReleaseGameGlobalVertexDataSource(NativeGameGlobalVertexDataSource* data) {
    data->reference.methods = &NativeGameGlobalVertexDataSourceMethods().reference;
    data->channels.release();
    data->indices32.release();
    data->indices16.release();
    data->vertices.release();
    DestroyActorReference(data->reference);
}

void __fastcall DestroyGameGlobalVertexDataSource(NativeGameGlobalVertexDataSource* data, void*,
                                                  std::uint32_t flags) {
    ReleaseGameGlobalVertexDataSource(data);
    if (flags & 1) lrc_score_host::releaseAnyMemory(data);
}

void __fastcall LoadNativeGameGlobalVertexDataSource(NativeGameGlobalVertexDataSource* data, void*,
                                                     NativeGameVertexDataInput* source) {
    VertexInput adapter;
    adapter.input = source;
    LoadGameGlobalVertexDataSource(*data, adapter);
}

void LoadGameGlobalVertexDataSource(NativeGameGlobalVertexDataSource& source, foundation::ByteInput& input) {
    GameNativeVertexStreams(source).view().Load(
        input, GameNativeVertexDataServices::Required().state.serializedCount);
}
} // namespace lrc::game
