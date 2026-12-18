#pragma once
#include "RaceModelLevels.h"
#include "RaceFiles.h"
#include "RaceMeshStreams.h"
#include "include/native_dx9_driver_dispatch.h"
#include "integration/GameNativeVertexData.h"
#include "integration/GameProcessSceneMaterialCache.h"

extern "C" int __fastcall lrcRegisterManagedTexture(const char*, int, const char*, const void*);

namespace {
namespace race_models {
namespace shader = dagor_native::shaders;
struct ModelInput final : shader::MaterialInput {
    RaceInput* stream;
    explicit ModelInput(RaceInput* input) : stream(input) {}
    void Read(void* dst, int bytes) override { stream->methods->read(stream, dst, bytes); }
    int Position() override { return stream->methods->tell(stream); }
    template<class T> T read() {
        T value{};
        Read(&value, sizeof(value));
        return value;
    }
    int count() {
        const auto n = read<int>();
        if (n < 0 || n > 0x10000) failRaceRead();
        return n;
    }
};

struct TextureList final : shader::MaterialTextureResolver {
    mesh::Loader loader{};
    TextureList() { initMaterialLoader(&loader); }
    ~TextureList() override { loader.materials.release(); }
    int Resolve(int index) override {
        return static_cast<int>(mesh::materialAt<0xffffffffu>(&loader, nullptr, index));
    }
    void readNames(ModelInput& input, bool placeholders) {
        const auto count = input.count();
        const auto* factory = placeholders ? &raceProjection.get<Word, 0x300>() : nullptr;
        for (int i = 0; i < count; ++i) {
            char name[256]{};
            const auto length = input.read<Byte>();
            if (length) input.Read(name, length);
            const bool local = !placeholders && name[0] == '.' && name[1] == '/';
            std::string path;
            if (local) path = std::string(currentResourcePath()) + name;
            const auto id = lrcRegisterManagedTexture(raceText_prog_engine_Shaders_ShadersRes_cpp,
                placeholders ? 0x12c : local ? 0x12e : 0x130, local ? path.c_str() : name, factory);
            if (loader.materials.append(static_cast<Word>(id)) < 0) throw std::bad_alloc();
        }
    }
};

// The scene takes its own references. Release the loader's copies in the
// reverse order of the tables, including any prefix read before an exception.
struct ModelAssets {
    mesh::Loader loader{};
    ModelAssets() { initVertexLoader(&loader); }
    ~ModelAssets() {
        for (int i = 0; i < loader.vertices.count; ++i) drop(loader.vertices.entries[i]);
        loader.vertices.release();
        for (int i = 0; i < loader.materials.count; ++i) {
            const auto id = loader.materials.entries[i];
            if (id) lrc::game::ReleaseGameShaderMaterial(reinterpret_cast<lrc::game::NativeGameShaderMaterial*>(id));
        }
        loader.materials.release();
    }

    void read(ModelInput& input, TextureList& textures) {
        const int materialCount = input.count();
        for (int i = 0; i < materialCount; ++i) {
            const auto index = loader.materials.append(0);
            if (index < 0) throw std::bad_alloc();
            auto* material = lrc::game::GameProcessSceneMaterialCache::Required().LoadUncached(input, textures);
            if (material) lrc::game::AddGameShaderMaterialReference(material);
            loader.materials.entries[index] = reinterpret_cast<Word>(material);
        }
        using Source = lrc::game::NativeGameGlobalVertexDataSource;
        const int vertexCount = input.count();
        auto* heap = mesh::temporary();
        for (int i = 0; i < vertexCount; ++i) {
            const auto index = loader.vertices.append(nullptr);
            if (index < 0) throw std::bad_alloc();
            auto* memory = static_cast<Source*>(heap->methods->allocate(heap, sizeof(Source)));
            if (!memory) throw std::bad_alloc();
            Source* source;
            try {
                source = lrc::game::ConstructGameGlobalVertexDataSourceAt(memory);
            } catch (...) {
                heap->methods->release(heap, memory);
                throw;
            }
            retainObject(source);
            loader.vertices.entries[index] = source;
            lrc::game::LoadGameGlobalVertexDataSource(*source, input);
        }
    }
};

struct ModelNames {
    SceneNames* tables[3]{};
    ~ModelNames() {
        for (int i = 2; i >= 0; --i) drop(tables[i]);
    }
    void read(RaceInput* stream, bool legacy) {
        auto* heap = mesh::temporary();
        auto* storage = lrc::game::GameFoundationBridge::Required().RequiredDefaultAllocator();
        for (int i = 0; i < 3; ++i) {
            auto* memory = heap->methods->allocate(heap, sizeof(SceneNames));
            if (!memory) throw std::bad_alloc();
            try {
                tables[i] = initSceneNames(new(memory) SceneNames{}, nullptr, storage);
            } catch (...) {
                heap->methods->release(heap, memory);
                throw;
            }
            auto* table = tables[i];
            writeMember(table, 0, i == 2 ? lrcVt_009f95e8 : lrcVt_009e2d90);
            retainObject(table);
            // Pre-Lod0 streams contain no third (bone) name table.
            if (i != 2 || !legacy) loadSceneNames(table, nullptr, stream);
        }
    }
};

struct ModelResolver {
    void** methods = lrcVt_009beccc;
    ScoreNativeTable<Word> entries{};
    ModelResolver() { entries.initialize(mesh::temporary()); }
    ~ModelResolver() { entries.release(); }
};

template<bool WithLevels>
Word __fastcall readModel(void* self, void*, RaceInput* stream, Word flags) {
    ModelInput input(stream);
    bool legacy = false;
    if constexpr (WithLevels) {
        legacy = input.read<Word>() != 0x30646f4c; // Lod0
        if (legacy) guiMethod<void (__thiscall*)(RaceInput*, int)>(stream, 0x14)(stream, -4);
    }
    TextureList textures;
    ModelAssets assets;
    textures.readNames(input, (flags & 2) != 0);
    assets.read(input, textures);
    ModelNames names;
    names.read(stream, legacy);
    ModelResolver resolver;
    if constexpr (WithLevels) {
        using Load = void (__thiscall*)(void*, RaceInput*, mesh::Loader*, SceneNames*, SceneNames*,
                                        SceneNames*, Word, ModelResolver*);
        guiMethod<Load>(self, 0x24)(self, stream, &assets.loader, names.tables[0], names.tables[1],
                                    names.tables[2], flags, &resolver);
    } else {
        using Load = void (__thiscall*)(void*, RaceInput*, mesh::Loader*, SceneNames*, SceneNames*,
                                        SceneNames*, Word, ModelResolver*, ScoreNativeTable<int>*);
        guiMethod<Load>(self, 0x20)(self, stream, &assets.loader, names.tables[0], names.tables[1],
                                    names.tables[2], flags, &resolver, nullptr);
    }
    return 1;
}
Word __fastcall loadActor(void* self, void*, RaceInput* input, Word flags) {
    Word outerTag;
    input->methods->read(input, &outerTag, sizeof(outerTag));
    if (raceVideo.get<Byte, 0x20>() || raceVideo.get<Byte, 0x24>()) flags |= 0x40000000;
    return readModel<true>(self, nullptr, input, flags);
}
} // namespace race_models

namespace mesh {
void __fastcall readSkinVariant(Resource* owner, void*, RaceInput* stream, void* materials,
                                 Word flags, void* progress) {
    namespace dx = dagor_native::dx9;
    Reader input{stream, materials};
    const int count = input.number();
    if (count < 0 || count > 0x1000) failRaceRead();
    auto* driver = raceEditor.get<dx::InitializingDriver*, 0x300c>();
    const auto* caps = dx::Methods(*driver).GetDriverCapabilities(driver);
    const int limit = static_cast<int>(caps->maxVertexShaderConstants);
    // Each entry describes one block. The driver accepts the last member
    // of the supported prefix, even if a smaller limit appears later.
    int selected = -1;
    for (int i = 0; i < count; ++i) {
        int required;
        input.field(required);
        if (selected == i - 1 && required <= limit) selected = i;
    }
    if (selected < 0) {
        auto& diagnostics = lrc::game::GameFoundationBridge::Required().Diagnostics();
        diagnostics.SetContext(raceText_prog_engine_Shaders_ShadersRes_cpp, 0x1aa);
        diagnostics.FatalWithShutdown(raceText_cannot_find_skin_variant);
        return;
    }
    using Begin = int (__thiscall*)(RaceInput*);
    using End = void (__thiscall*)(RaceInput*);
    using Read = Word (__thiscall*)(SkinSource*, RaceInput*, void*);
    using Build = void (__thiscall*)(Resource*, SkinSource*, void*);
    for (int i = 0; i < count; ++i) {
        guiMethod<Begin>(stream, 0x18)(stream);
        if (i == selected) {
            auto destroy = [](SkinSource* data) { destroySkinSource(data, nullptr, 1); };
            std::unique_ptr<SkinSource, decltype(destroy)> data(createSkinSource(), destroy);
            if (!data) throw std::bad_alloc();
            guiMethod<Read>(data.get(), 0x10)(data.get(), stream, materials);
            if (flags & 1) {
                dispose(owner->source);
                owner->source = data.release();
            } else {
                guiMethod<Build>(owner, 0x24)(owner, data.get(), progress);
            }
        }
        guiMethod<End>(stream, 0x20)(stream);
    }
}
} // namespace mesh
} // namespace
