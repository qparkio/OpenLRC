#include "GameShaderElement.h"
#include "GameShaderStorage.h"
#include "game/ScoreReplayServices.h"
#include <algorithm>
#include <cstdarg>
#include <cstring>
#include <stdexcept>
#include <utility>

namespace lrc::game {
namespace shaders = dagor_native::shaders;
namespace {
using namespace material;
using lrc_score_host::scoreAllocator;
using lrc_score_host::stringAllocator;
using Overrides = NativeGameMaterialOverrides;
using Description = shaders::MaterialDescription;
GameShaderMaterialServices* activeMaterials;

void releaseSlots(Material& mat) {
    deleteVariantState(mat.variantState);
    auto& slots = mat.elements;
    for (int i = 0; i < slots.count; ++i)
        if (auto* element = std::exchange(slots.entries[i], nullptr)) ReleaseGameShaderElement(element);
    slots.release();
    if (mat.description.staticValues)
        scoreAllocator->methods->release(scoreAllocator, mat.description.staticValues);
    mat.description.staticValues = nullptr;
    mat.description.staticValueCount = 0;
    DestroyActorReference(mat.reference);
}
void __fastcall destroyMaterial(Material* mat, void*, std::uint32_t flags) {
    releaseSlots(*mat);
    if (flags & 1u) services().foundation.ReleaseAnyMemory(mat);
}

Material* __fastcall cloneMaterial(Material* original, void*) {
    auto* storage = scoreAllocator->methods->allocate(scoreAllocator, sizeof(Material));
    if (!storage) return nullptr;
    try {
        return ConstructGameShaderMaterialAt(storage, nullptr, &original->description);
    } catch (...) {
        services().foundation.ReleaseAnyMemory(storage);
        throw;
    }
}

using OverrideTable = shaders::ShaderValueTable<shaders::MaterialVariantOverride>;
OverrideTable viewOverrides(const Overrides* table) {
    if (!table) return {};
    return {{table->capacity, table->count, reinterpret_cast<unsigned char*>(table->entries)}, nullptr};
}
shaders::MaterialVariantView viewMaterial(const Material& material) {
    return {material.description, material.variantState};
}

struct Channels final : shaders::MaterialMeshChannelConsumer {
    ChannelReceiver* target;
    explicit Channels(ChannelReceiver* target) : target(target) {}
    void Add(int source, int index, int type, int usage, int usageIndex, int modifier) override {
        target->methods->add(target, source, index, type, usage, usageIndex, modifier);
    }
};
std::uint32_t __fastcall enumerateChannels(Material* mat, void*, ChannelReceiver* output,
                                           const Overrides* options, std::uint32_t* flags) {
    auto& owner = services();
    Channels receiver(output);
    const auto table = viewOverrides(options);
    return shaders::EnumerateMaterialMeshChannels(owner.variants, owner.names, viewMaterial(*mat), receiver,
                                                  &table, *flags);
}

const char* __fastcall materialName(Material*) {
    return "ShaderMaterial";
}
std::uint32_t __fastcall materialFlags(Material* mat) {
    return mat->description.property90;
}
void __fastcall setFlags(Material* mat, void*, std::uint32_t value, std::uint32_t mask) {
    auto& flags = mat->description.property90;
    mask &= ~3u; // Low two bits record the lighting mode.
    flags = (flags & ~mask) | (value & mask);
}
void __fastcall setLightmap(Material* mat, void*, int value) {
    mat->description.descriptorFlags = std::uint16_t(value);
}
int __fastcall lightmap(Material* mat) {
    return std::int16_t(mat->description.descriptorFlags);
}
void __fastcall lightmapChannel(Material* mat, void*, int usage, int index) {
    mat->description.option8a = std::uint8_t(usage);
    mat->description.option8b = std::uint8_t(index);
}
int __fastcall parameterCount(Material* mat) {
    return mat->vertexParameters ? mat->vertexParameters->count : 0;
}
int __fastcall maxConstantIndex(Material* mat) {
    int highest = -1;
    if (auto* shader = mat->description.shader) {
        const auto& codes = shader->elementCodes;
        for (int i = 0; i < codes.storage.count; ++i)
            if (auto* code = codes[i]) highest = (std::max)(highest, int(code->unattributed88));
    }
    return highest;
}
std::uint32_t __fastcall bindVertexParameters(Material* mat, void*, ScoreNativeTable<float>* values) {
    mat->vertexParameters = values;
    for (int i = 0; i < mat->elements.count; ++i)
        if (auto* element = mat->elements.entries[i]) element->vertexParameters = values;
    return 1;
}

int __fastcall getTexture(Material* mat, void*, int index) {
    return unsigned(index) < mat->description.textures.size() ? mat->description.textures[index] : -1;
}
void __fastcall setTexture(Material* mat, void*, int index, int texture) {
    if (unsigned(index) < mat->description.textures.size()) mat->description.textures[index] = texture;
}
std::uint32_t __fastcall replaceTexture(Material* mat, void*, int previous, int replacement) {
    bool changed = false;
    using Replace = std::uint8_t(__thiscall*)(Element*, int, int);
    for (int i = 0; i < mat->elements.count; ++i) {
        auto* e = mat->elements.entries[i];
        if (e && dispatch<Replace>(e, 10)(e, previous, replacement)) changed = true;
    }
    auto& desc = mat->description;
    for (int i = 0; i < desc.staticValueCount; ++i) {
        auto& id = desc.staticValues[i].words[0];
        if (desc.shader->staticVariables[i].type == Type::Texture && int(id) == previous) id = replacement;
    }
    // Updating only a named static variable does not change the return flag.
    for (auto& id : desc.textures)
        if (id == previous) {
            id = replacement;
            changed = true;
        }
    return changed;
}

int variableIndex(const Material& mat, int name) {
    return shaders::FindMaterialStaticVariable(*mat.description.shader, name);
}
std::uint32_t __fastcall hasVariable(Material* mat, void*, int name) {
    return variableIndex(*mat, name) >= 0;
}

template <class T> std::uint32_t __fastcall readVariable(Material* mat, void*, int name, T* out) {
    const int index = variableIndex(*mat, name);
    if (index < 0 || index >= mat->description.staticValueCount) return 0;
    std::memcpy(out, mat->description.staticValues[index].words.data(), sizeof(T));
    return 1;
}
template <class T> std::uint32_t setVariable(Material& mat, int name, Type type, const T& input) {
    if (name == -1) return 0;
    const int index = variableIndex(mat, name);
    auto& desc = mat.description;
    if (index < 0 || index >= desc.staticValueCount || desc.shader->staticVariables[index].type != type)
        return 0;
    std::memmove(desc.staticValues[index].words.data(), &input, sizeof(T));
    for (int i = 0; i < mat.elements.count; ++i)
        if (auto* e = mat.elements.entries[i]) updateStaticValue(*e, mat, index);
    return 1;
}

struct TextureMapping {
    struct Methods {
        int(__thiscall* map)(TextureMapping*, int);
    };
    const Methods* methods;
};
void __fastcall writeMaterial(Material* mat, void*, NativeReplayWriter* stream, TextureMapping* mappings) {
    const auto& desc = mat->description;
    const auto& name = desc.shader->name;
    const int length = (std::max)(0, name.storage.count - 1);
    const auto write = [&](const void* data, int bytes) { stream->methods->write(stream, data, bytes); };
    const auto size = std::uint8_t(length);
    write(&size, 1);
    write(text(name), length);
    write(desc.parameterWords.data(), sizeof(desc.parameterWords));
    for (auto texture : desc.textures) {
        const int mapped = mappings->methods->map(mappings, texture);
        write(&mapped, sizeof(mapped));
    }
    write(desc.textureOptions.data(), sizeof(desc.textureOptions));
    write(&desc.descriptorFlags, 2);
    write(&desc.option8a, 1);
    write(&desc.option8b, 1);
    write(&desc.option8c, 1);
    write(&desc.property90, 4);
    write(&desc.staticValueCount, 4);
    write(desc.staticValues, desc.staticValueCount * sizeof(Value));
}

float real(std::uint32_t bits) {
    float x;
    std::memcpy(&x, &bits, sizeof(x));
    return x;
}
struct MaterialText {
    NativeScoreString value{0, 0, nullptr, services().foundation.RequiredStringAllocator()};
    ~MaterialText() {
        if (value.characters) value.allocator->methods->release(value.allocator, value.characters);
    }
    void append(int size, const char* format, ...) {
        va_list args;
        va_start(args, format);
        try {
            services().foundation.AppendFormatString(value, size, format,
                                                     {reinterpret_cast<const unsigned char*>(args)});
        } catch (...) {
            va_end(args);
            throw;
        }
        va_end(args);
    }
};
NativeScoreString* __fastcall describeDetails(Material* mat, void*, NativeScoreString* result) {
    const auto& desc = mat->description;
    MaterialText buffer;
    buffer.append(128, "'%s' ", desc.shader ? text(desc.shader->name) : "<sclass==null>");
    for (int i = 0; i < 3; i++) {
        const auto id = desc.textures[i];
        buffer.append(128, "%d='%s' ", id, resources::ManagedTextureName(services().textures, id));
    }
    buffer.append(128, "lm=%d f=%d ", int(std::int16_t(desc.descriptorFlags)), int(desc.property90));
    buffer.append(128, "l=%d lmcu=%d lmcui=%d ", desc.option8c, desc.option8a, desc.option8b);
    for (int i = 0; i < desc.staticValueCount; ++i) {
        const auto& variable = desc.shader->staticVariables[i];
        buffer.append(128, "%s=", text(variable.name));
        const auto& v = desc.staticValues[i].words;
        switch (variable.type) {
        case Type::Integer:
        case Type::Texture:
            buffer.append(128, "(%d) ", int(v[0]));
            break;
        case Type::Real:
            buffer.append(128, "(%.4f) ", real(v[0]));
            break;
        case Type::Vector:
            buffer.append(128, "(%.4f %.4f %.4f %.4f) ", real(v[0]), real(v[1]), real(v[2]), real(v[3]));
            break;
        }
    }
    const auto& p = desc.parameterWords;
    buffer.append(4096, "[(%g %g %g %g) (%g %g %g %g) (%g %g %g %g) (%g %g %g %g) pow=%g]", real(p[0]),
                  real(p[1]), real(p[2]), real(p[3]), real(p[4]), real(p[5]), real(p[6]), real(p[7]),
                  real(p[8]), real(p[9]), real(p[10]), real(p[11]), real(p[12]), real(p[13]), real(p[14]),
                  real(p[15]), real(p[16]));
    *result = std::exchange(buffer.value, NativeScoreString{});
    return result;
}
int __fastcall noMaterialProperty(Material*) {
    return 0;
}
int __fastcall textureSlotCount(Material*) {
    return 8;
}
const std::uintptr_t materialMethods[35] = {method(destroyMaterial),
                                            ActorReferenceMethods().unknown04[0],
                                            ActorReferenceMethods().unknown04[1],
                                            ActorReferenceMethods().unknown04[2],
                                            method(ActorReferenceMethods().isClass),
                                            method(materialName),
                                            method(noMaterialProperty),
                                            method(cloneMaterial),
                                            method(materialFlags),
                                            method(setFlags),
                                            method(setLightmap),
                                            method(lightmap),
                                            method(lightmapChannel),
                                            method(SetGameShaderMaterialInt),
                                            method(SetGameShaderMaterialReal),
                                            method(SetGameShaderMaterialVector),
                                            method(SetGameShaderMaterialTexture),
                                            method(hasVariable),
                                            method(readVariable<Value>),
                                            method(readVariable<float>),
                                            method(readVariable<int>),
                                            method(readVariable<int>),
                                            method(enumerateChannels),
                                            method(AcquireGameShaderMaterialElement),
                                            method(MatchGameShaderMaterialChannels),
                                            method(textureSlotCount),
                                            method(getTexture),
                                            method(setTexture),
                                            method(replaceTexture),
                                            method(writeMaterial),
                                            method(bindVertexParameters),
                                            method(parameterCount),
                                            method(maxConstantIndex),
                                            method(DescribeGameShaderMaterial),
                                            method(describeDetails)};
} // namespace

GameShaderMaterialServices::GameShaderMaterialServices(
    GameFoundationBridge& foundation, shaders::ShaderVariantValueRuntime& variants,
    shaders::ShaderNameRegistry& names, resources::ManagedTextureManager& textures,
    shaders::ShaderStateRuntime& stateBlocks, shaders::ShaderGlobalRuntime& globals,
    shaders::ShaderScriptRuntime& script, shaders::ShaderMatrixRuntime& matrices,
    shaders::RenderElementCache& renderCache, dagor_native::dx9::InitializingDriver*& driver,
    NativeGameShaderElementProfiling profiling) noexcept
    : foundation(foundation), variants(variants), names(names), textures(textures), stateBlocks(stateBlocks),
      globals(globals), script(script), matrices(matrices), renderCache(renderCache), driver(driver),
      profiling(profiling) {}
GameShaderMaterialServices::~GameShaderMaterialServices() {
    Deactivate();
}
void GameShaderMaterialServices::Activate() {
    if (activeMaterials && activeMaterials != this)
        throw std::logic_error("Another native material owner is active");
    if (activeMaterials == this) return;
    activeMaterials = this;
    previousVariantDispatch_ = shaders::ActivateShaderVariantStateDispatch(&variants.program);
    shaders::ConnectShaderScriptMatrices(script, matrices);
    shaders::ConnectShaderScriptExecutor(stateBlocks, script);
}
void GameShaderMaterialServices::Deactivate() noexcept {
    if (activeMaterials != this) return;
    shaders::ActivateShaderVariantStateDispatch(previousVariantDispatch_);
    activeMaterials = nullptr;
}
GameShaderMaterialServices& GameShaderMaterialServices::Required() {
    if (!activeMaterials) throw std::logic_error("Canonical native material/element owners are required");
    return *activeMaterials;
}
// Original 00646B18: ECX=name, EAX=existing index or -1, no stack arguments.
// Lifted paint must query the same registry as the loaded shader materials.
// The original-image 00934548 table is not the live shader library's owner.
extern "C" std::int32_t __fastcall lrcHost_00646b18(const char* name) {
    return shaders::FindMaterialShaderName(GameShaderMaterialServices::Required().names, name);
}
void AddGameShaderMaterialReference(NativeGameShaderMaterial* value) {
    if (value) AddActorReference(&value->reference);
}
void ReleaseGameShaderMaterial(NativeGameShaderMaterial* value) {
    if (value) ReleaseActorReference(&value->reference);
}
void AddGameShaderElementReference(NativeGameShaderElement* value) {
    if (value) AddActorReference(&value->reference);
}
void ReleaseGameShaderElement(NativeGameShaderElement* value) {
    if (value) ReleaseActorReference(&value->reference);
}

NativeGameShaderMaterial* __fastcall ConstructGameShaderMaterialAt(
    void* storage, void*, const shaders::MaterialDescription* source) {
    auto* mat = static_cast<Material*>(storage);
    ConstructActorReference(mat->reference);
    mat->reference.methods = reinterpret_cast<const NativeActorReferenceMethods*>(materialMethods);
    mat->description.staticValues = nullptr;
    mat->description.staticValueCount = 0;
    mat->elements.initialize(scoreAllocator);
    mat->vertexParameters = nullptr;
    mat->cachedElementIndex = -1;
    mat->variantState = nullptr;
    try {
        auto allocator = BorrowGameNativeAllocator(scoreAllocator);
        shaders::CopyMaterialDescription(mat->description, *source, allocator);
        auto* shader = mat->description.shader;
        if (!shader) throw std::invalid_argument("material requires a shader class");
        auto& table = mat->elements;
        const int slots = shader->elementCodes.storage.count;
        ResizeGameShaderTable(table, slots);
        if (slots) std::fill_n(table.entries, slots, nullptr);
        auto* state = makeVariantState(shader->variants, true);
        if (mat->variantState != state) deleteVariantState(mat->variantState);
        mat->variantState = state;
    } catch (...) {
        releaseSlots(*mat);
        throw;
    }
    return mat;
}
NativeScoreString* __fastcall DescribeGameShaderMaterial(Material* mat, void*, NativeScoreString* result) {
    const auto* shader = mat->description.shader;
    auto& foundation = services().foundation;
    auto* allocator = shader ? foundation.NativeAllocatorForBackend(*shader->name.allocator)
                             : foundation.RequiredStringAllocator();
    *result = {0, 0, nullptr, allocator};
    const int size = shader ? shader->name.storage.count : int(sizeof("<sclass==null>"));
    if (size > 0) {
        auto* data = static_cast<char*>(allocator->methods->allocate(allocator, size));
        if (!data) throw shaders::MaterialAllocationFailure();
        result->characters = data;
        result->capacity = allocator->methods->blockSize(allocator, data);
        result->count = size;
        std::memcpy(data, shader ? text(shader->name) : "<sclass==null>", size);
    }
    return result;
}
std::uint32_t __fastcall SetGameShaderMaterialInt(Material* mat, void*, int name, int value) {
    return setVariable(*mat, name, Type::Integer, value);
}
std::uint32_t __fastcall SetGameShaderMaterialReal(Material* mat, void*, int name, float value) {
    return setVariable(*mat, name, Type::Real, value);
}
std::uint32_t __fastcall SetGameShaderMaterialVector(Material* mat, void*, int name, const Value* value) {
    return value && setVariable(*mat, name, Type::Vector, *value);
}
std::uint32_t __fastcall SetGameShaderMaterialTexture(Material* mat, void*, int name, int value) {
    return setVariable(*mat, name, Type::Texture, value);
}
std::uint32_t __fastcall MatchGameShaderMaterialChannels(Material* mat, void*, const Overrides* overrides,
                                                         const shaders::ShaderVertexChannel* supplied,
                                                         int count) {
    auto& owner = services();
    const auto table = viewOverrides(overrides);
    return shaders::MatchMaterialMeshChannels(owner.variants, owner.names, viewMaterial(*mat), &table,
                                              supplied, count);
}
NativeGameShaderElement* __fastcall AcquireGameShaderMaterialElement(
    Material* mat, void*, const Overrides* overrides, const void*,
    NativeGameMaterialElementProgress* progress) {
    auto& owner = services();
    const auto table = viewOverrides(overrides);
    auto* variant = shaders::SelectMaterialVariant(owner.variants, owner.names, viewMaterial(*mat), &table);
    if (!variant || variant->codeId < 0 || variant->codeId >= mat->elements.count) return nullptr;
    const auto id = variant->codeId;
    auto** slots = mat->elements.entries;
    if (slots[id]) return slots[id];
    auto* code = mat->description.shader->elementCodes[id];
    if (!code) return nullptr;
    // Loading a pass may invoke callbacks that populate the slot recursively.
    auto* element = createElement(*mat, *code, progress);
    AddGameShaderElementReference(element);
    auto* previous = std::exchange(slots[id], element);
    AddGameShaderElementReference(element);
    try {
        ReleaseGameShaderElement(previous);
    } catch (...) {
        ReleaseGameShaderElement(element);
        throw;
    }
    ReleaseGameShaderElement(element);
    return mat->elements.entries[id];
}
void RenderNativeGameShaderElement(Element* element, int firstVertex, int vertices, int firstFace,
                                   int faces) {
    using Draw = void(__thiscall*)(Element*, int, int, int, int);
    dispatch<Draw>(element, 9)(element, firstVertex, vertices, firstFace, faces);
}
} // namespace lrc::game
