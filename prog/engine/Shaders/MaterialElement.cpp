#include "MaterialElement.h"
#include <cstring>

namespace dagor_native::shaders {
namespace {
constexpr const char* elementSource = "../..\\prog/engine/Shaders\\ScriptSElem.cpp";
const char* Text(const ShaderGlobalText& text) {
    return text.storage.data && text.storage.count > 0 ? reinterpret_cast<const char*>(text.storage.data)
                                                       : "";
}
template <class T>
void Initialize(ShaderValueTable<T>& table, lrc::foundation::ContainerAllocator* allocator) {
    table.storage = {};
    table.allocator = allocator;
}
template <class T> void ReleaseTable(ShaderValueTable<T>& table) {
    if (table.storage.data) table.allocator->release(table.allocator->context, table.storage.data);
}
void Resize(lrc::foundation::RawStorage& storage, lrc::foundation::ContainerAllocator& allocator,
            std::int32_t count, std::uint32_t stride) {
    if (count < 0 || std::uint32_t(count) > 0x7fffffffu / stride) throw MaterialAllocationFailure();
    if (count <= storage.capacity) {
        storage.count = count;
        return;
    }
    auto* data = static_cast<unsigned char*>(
        allocator.reallocate(allocator.context, storage.data, std::uint32_t(count) * stride));
    const auto bytes = allocator.getSize(allocator.context, data);
    if (data) storage = {static_cast<std::int32_t>(bytes / stride), count, data};
}
template <class T> std::int32_t Append(ShaderValueTable<T>& table, const T* value) {
    auto& s = table.storage;
    auto& a = *table.allocator;
    if (s.count < 0 || s.count > 0x07ffffff) throw MaterialAllocationFailure();
    if (s.count + 1 > s.capacity) {
        const auto requested = std::uint32_t((s.count + 8) / 8) * 8 * std::uint32_t(sizeof(T));
        auto* data = static_cast<unsigned char*>(a.reallocate(a.context, s.data, requested));
        const auto bytes = a.getSize(a.context, data);
        if (!data) return lrc::foundation::InsertRecords(s, a, s.count, 1, sizeof(T), value, 8);
        s.data = data;
        s.capacity = static_cast<std::int32_t>(bytes / sizeof(T));
    }
    const auto index = s.count;
    if (value) std::memcpy(s.data + std::size_t(index) * sizeof(T), value, sizeof(T));
    ++s.count;
    return index;
}
unsigned char* Field(ShaderValueTable<std::uint8_t>& bytes, std::int32_t offset, std::uint32_t size) {
    if (offset < 0 || !bytes.storage.data || std::uint32_t(offset) > std::uint32_t(bytes.storage.count) ||
        size > std::uint32_t(bytes.storage.count) - std::uint32_t(offset))
        throw MaterialAllocationFailure();
    return bytes.storage.data + offset;
}
std::uint32_t Word(const unsigned char* pointer) {
    std::uint32_t value;
    std::memcpy(&value, pointer, 4);
    return value;
}
void Word(unsigned char* pointer, std::uint32_t value) {
    std::memcpy(pointer, &value, 4);
}
struct StateDispatch {
    ShaderVariantProgramRuntime* previous;
    explicit StateDispatch(ShaderVariantProgramRuntime& value)
        : previous(ActivateShaderVariantStateDispatch(&value)) {}
    ~StateDispatch() { ActivateShaderVariantStateDispatch(previous); }
};
} // namespace
std::int32_t FindMaterialShaderName(const ShaderNameRegistry& registry, const char* name) {
    if (registry.storage.count <= 0) return -1;
    if (!name) throw std::invalid_argument("native shader-name lookup needs readable text");
    const auto* entries = reinterpret_cast<const ShaderGlobalText*>(registry.storage.data);
    for (std::int32_t i = 0; i < registry.storage.count; ++i)
        if (std::strcmp(Text(entries[i]), name) == 0) return i;
    return -1;
}
std::int32_t FindMaterialStaticVariable(const MaterialShaderClass& shader, std::int32_t nameId) {
    for (std::int32_t i = 0; i < shader.staticVariables.storage.count; ++i)
        if (shader.staticVariables[i].nameId == nameId) return i;
    return -1;
}
MaterialStaticValue MaterialVectorValue(const ShaderMaterial& material, std::int32_t index) {
    return material.description.staticValues[index];
}
float MaterialRealValue(const ShaderMaterial& material, std::int32_t index) {
    float result;
    const auto word = material.description.staticValues[index].words[0];
    std::memcpy(&result, &word, 4);
    return result;
}
std::int32_t MaterialIntegerValue(const ShaderMaterial& material, std::int32_t index) {
    return static_cast<std::int32_t>(material.description.staticValues[index].words[0]);
}
void DeleteMaterialStateBlockGroup(MaterialElementRuntime& runtime, MaterialStateBlockGroup& group,
                                   std::uint32_t flags) {
    ReleaseTable(group);
    if (flags & 1)
        runtime.materials.variants.variants.deleteObject(runtime.materials.variants.variants.deleteContext,
                                                         &group);
}
ShaderElement::ShaderElement(MaterialElementRuntime& runtime, MaterialElementCode& source,
                             ShaderMaterial& material, const void*, MaterialElementProgress* progress)
    : DObject(runtime.materials.objects), runtime_(runtime) {
    code = &source;
    auto* arrays = runtime.materials.materials.arrays;
    Initialize(staticValues, arrays);
    Initialize(dynamicValues, arrays);
    vertexParameters = nullptr;
    stateBlocks.storage = {};
    stateBlocks.allocator = arrays;
    cachedGroupIndex = -1;
    selectedBlocks = nullptr;
    selectedPasses = nullptr;
    Initialize(textureOffsets, arrays);
    variantState = nullptr;
    Initialize(dynamicBindings, arrays);
    shaderName.storage = {};
    shaderName.allocator = runtime.materials.materials.strings;
    if (!shaderName.allocator) {
        auto& load = runtime.materials.materials;
        if (!load.fallbackStrings) throw MaterialAllocationFailure();
        shaderName.allocator = load.fallbackStrings(load.fallbackContext);
    }
    Initialize(unresolvedTextures, arrays);
    property94 = 0;
    vertexParametersUploaded = 0;
    runtime.script.worldValid = 0;
    runtime.script.inverseWorldViewValid = 0;
    try {
        lrc::foundation::AssignStringStorage(shaderName.storage, *shaderName.allocator,
                                             Text(material.description.shader->name));
        Resize(staticValues.storage, *staticValues.allocator, code->staticByteCount, 1);
        Resize(dynamicValues.storage, *dynamicValues.allocator, code->dynamicByteCount, 1);
        if (staticValues.storage.count) std::memset(staticValues.storage.data, 0, staticValues.storage.count);
        InitializeValues(material);
        InitializeBlocks(material, progress);
        if (code->variants.codes.storage.count == 0) {
            cachedGroupIndex = 0;
            selectedBlocks = stateBlocks.storage.count > 0 ? stateBlocks[0] : nullptr;
            selectedPasses = code->passGroups.storage.count > 0 ? code->passGroups[0] : nullptr;
        } else {
            auto* next = CreateShaderVariantState(runtime.materials.variants, code->variants, 1,
                                                  runtime.materials.materials.arrays);
            if (variantState && variantState != next) {
                StateDispatch dispatch(runtime.materials.variants);
                variantState->methods->Delete(variantState, 1);
            }
            variantState = next;
            InitializeDynamicBindings(material);
        }
    } catch (...) {
        ReleaseOwnedFields();
        throw;
    }
}
void InitializeMaterialValues(const MaterialElementCode& code, const MaterialDescription& description,
                              lrc::resources::ManagedTextureManager& textures,
                              ShaderValueTable<std::uint8_t>& staticValues,
                              ShaderValueTable<std::int32_t>& textureOffsets,
                              ShaderValueTable<std::int32_t>& unresolvedTextures) {
    for (std::int32_t i = 0; i < code.initializerWords.storage.count;) {
        if (i + 1 >= code.initializerWords.storage.count) throw MaterialAllocationFailure();
        const auto offset = code.initializerWords[i++], opcode = code.initializerWords[i++];
        if (opcode >= 5 && opcode <= 8) {
            const auto first = opcode == 5 ? 0 : opcode == 6 ? 12 : opcode == 7 ? 8 : 4;
            std::memcpy(Field(staticValues, offset, 16), description.parameterWords.data() + first, 16);
        } else if (opcode == 0x3a) {
            if (i >= code.initializerWords.storage.count) throw MaterialAllocationFailure();
            const auto index = code.initializerWords[i++];
            if (index < 0 || index >= 8) throw MaterialAllocationFailure();
            auto id = description.textures[index];
            if (id == -1) id = lrc::resources::RegisterManagedTextureName(textures, "tex/missing");
            auto* target = Field(staticValues, offset, 8);
            Word(target, std::uint32_t(id));
            const auto texture = lrc::resources::AcquireManagedTexture(textures, id, 0);
            Word(target + 4, static_cast<std::uint32_t>(texture));
            try {
                if (!texture) {
                    bool found = false;
                    for (std::int32_t j = 0; j < unresolvedTextures.storage.count; ++j)
                        if (unresolvedTextures[j] == id) {
                            found = true;
                            break;
                        }
                    if (!found && Append(unresolvedTextures, &id) < 0) throw MaterialAllocationFailure();
                }
                if (Append(textureOffsets, &offset) < 0) throw MaterialAllocationFailure();
            } catch (...) {
                lrc::resources::ReleaseManagedTexture(textures, id, 0);
                throw;
            }
        }
    }
    if (code.flagsByteOffset >= 0)
        std::memcpy(Field(staticValues, code.flagsByteOffset, 2), &description.descriptorFlags, 2);
    for (std::int32_t i = 0; i < code.variables.storage.count; ++i) {
        const auto binding = code.variables[i];
        if (binding.variableIndex < 0 ||
            binding.variableIndex >= description.shader->staticVariables.storage.count)
            throw MaterialAllocationFailure();
        const auto& variable = description.shader->staticVariables[binding.variableIndex];
        if (variable.dynamic) continue;
        if (binding.variableIndex >= description.staticValueCount) throw MaterialAllocationFailure();
        const auto& value = description.staticValues[binding.variableIndex];
        if (variable.type == ShaderGlobalType::Vector) {
            std::memcpy(Field(staticValues, binding.byteOffset, 16), value.words.data(), 16);
        } else if (variable.type == ShaderGlobalType::Integer || variable.type == ShaderGlobalType::Real) {
            Word(Field(staticValues, binding.byteOffset, 4), value.words[0]);
        } else if (variable.type == ShaderGlobalType::Texture) {
            auto* target = Field(staticValues, binding.byteOffset, 8);
            if (Word(target) != 0xffffffffu && Word(target + 4)) {
                lrc::resources::ReleaseManagedTexture(textures, static_cast<std::int32_t>(Word(target)), 0);
                for (std::int32_t j = 0; j < textureOffsets.storage.count; ++j)
                    if (textureOffsets[j] == binding.byteOffset) {
                        const auto tail = textureOffsets.storage.count - j - 1;
                        if (tail > 0)
                            std::memmove(&textureOffsets[j], &textureOffsets[j + 1], std::size_t(tail) * 4);
                        --textureOffsets.storage.count;
                        break;
                    }
                Word(target, 0xffffffffu);
            }
            const auto id = static_cast<std::int32_t>(value.words[0]);
            Word(target, std::uint32_t(id));
            Word(target + 4,
                 static_cast<std::uint32_t>(lrc::resources::AcquireManagedTexture(textures, id, 0)));
            try {
                if (Append(textureOffsets, &binding.byteOffset) < 0) throw MaterialAllocationFailure();
            } catch (...) {
                lrc::resources::ReleaseManagedTexture(textures, id, 0);
                throw;
            }
        }
    }
}
void ShaderElement::InitializeValues(ShaderMaterial& material) {
    InitializeMaterialValues(*code, material.description, runtime_.textures, staticValues, textureOffsets,
                             unresolvedTextures);
}
void ShaderElement::InitializeBlocks(ShaderMaterial& material, MaterialElementProgress* progress) {
    for (std::int32_t i = 0; i < stateBlocks.storage.count; ++i)
        if (stateBlocks[i]) DeleteMaterialStateBlockGroup(runtime_, *stateBlocks[i], 1);
    if (stateBlocks.storage.data)
        stateBlocks.allocator->release(stateBlocks.allocator->context, stateBlocks.storage.data);
    stateBlocks.storage = {};
    Resize(stateBlocks.storage, *stateBlocks.allocator, code->passGroups.storage.count,
           sizeof(MaterialStateBlockGroup*));
    if (stateBlocks.storage.count)
        std::memset(stateBlocks.storage.data, 0,
                    std::size_t(stateBlocks.storage.count) * sizeof(MaterialStateBlockGroup*));
    for (std::int32_t i = 0; i < code->passGroups.storage.count; ++i) {
        const auto* source = code->passGroups[i];
        if (!source) continue;
        auto& allocator = *runtime_.materials.materials.arrays;
        auto* group = static_cast<MaterialStateBlockGroup*>(
            allocator.allocate(allocator.context, sizeof(MaterialStateBlockGroup)));
        if (i >= stateBlocks.storage.count || !stateBlocks.storage.data || !group)
            throw MaterialAllocationFailure();
        Initialize(*group, runtime_.materials.materials.arrays);
        stateBlocks[i] = group;
        Resize(group->storage, *group->allocator, source->passes.storage.count, 4);
        if (progress) progress->Step(elementSource, 0x10a);
        for (std::int32_t j = 0; j < group->storage.count; ++j) {
            (*group)[j] = RegisterShaderStateBlock(runtime_.stateBlocks, &source->passes[j].state, this,
                                                   Text(material.description.shader->name));
            if (progress) progress->Step(elementSource, 0x10e);
        }
    }
}
void BindMaterialIntervals(const MaterialElementCode& code, const MaterialShaderClass& shader,
                           const ShaderNameRegistry& names, ShaderGlobalRuntime& globals,
                           lrc::foundation::EngineDiagnostics& diagnostics,
                           ShaderValueTable<MaterialDynamicBinding>& dynamicBindings) {
    for (std::int32_t i = 0; i < code.variants.parameters.storage.count; ++i) {
        const auto& parameter = code.variants.parameters[i];
        MaterialDynamicBinding binding{};
        binding.parameterIndex = i;
        const auto source = parameter.source;
        if (source == ShaderVariantParameterSource::LocalInterval ||
            source == ShaderVariantParameterSource::GlobalInterval ||
            source == ShaderVariantParameterSource::SecondaryLocalInterval) {
            const auto name = FindMaterialShaderName(names, Text(parameter.interval->name));
            if (name == -1) continue;
            if (source == ShaderVariantParameterSource::LocalInterval) {
                const auto index = FindMaterialStaticVariable(shader, name);
                if (index < 0) continue;
                binding.type = static_cast<std::int32_t>(shader.staticVariables[index].type);
                binding.sourceIndex = -1;
                for (std::int32_t j = 0; j < code.variables.storage.count; ++j)
                    if (code.variables[j].variableIndex == index) {
                        binding.sourceIndex = code.variables[j].byteOffset;
                        break;
                    }
            } else {
                binding.type = -1;
                binding.sourceIndex = FindShaderGlobal(globals, name);
                if (binding.sourceIndex < 0) continue;
            }
        } else {
            diagnostics.SetContext(elementSource, 0x185);
            diagnostics.FatalWithShutdown("invalid dynamic type=%d typeExt=%d", static_cast<int>(source),
                                          static_cast<int>(parameter.index));
            throw MaterialDynamicTypeError();
        }
        const auto index = Append(dynamicBindings, static_cast<const MaterialDynamicBinding*>(nullptr));
        if (index < 0) throw MaterialAllocationFailure();
        dynamicBindings[index] = binding;
    }
}
void ShaderElement::InitializeDynamicBindings(ShaderMaterial& material) {
    BindMaterialIntervals(*code, *material.description.shader, runtime_.names, runtime_.globals,
                          runtime_.diagnostics, dynamicBindings);
}
void ShaderElement::ReleaseOwnedFields() {
    for (std::int32_t i = 0; i < stateBlocks.storage.count; ++i)
        if (stateBlocks[i]) {
            for (std::int32_t j = 0; j < stateBlocks[i]->storage.count; ++j)
                ReleaseShaderStateBlock(runtime_.stateBlocks, (*stateBlocks[i])[j]);
        }
    for (std::int32_t i = 0; i < stateBlocks.storage.count; ++i)
        if (stateBlocks[i]) DeleteMaterialStateBlockGroup(runtime_, *stateBlocks[i], 1);
    if (stateBlocks.storage.data)
        stateBlocks.allocator->release(stateBlocks.allocator->context, stateBlocks.storage.data);
    stateBlocks.storage = {};
    for (std::int32_t i = 0; i < textureOffsets.storage.count; ++i) {
        auto* target = Field(staticValues, textureOffsets[i], 4);
        lrc::resources::ReleaseManagedTexture(runtime_.textures, static_cast<std::int32_t>(Word(target)), 0);
        Word(target, 0xffffffffu);
    }
    ReleaseTable(unresolvedTextures);
    if (shaderName.storage.data)
        shaderName.allocator->release(shaderName.allocator->context, shaderName.storage.data);
    ReleaseTable(dynamicBindings);
    if (variantState) {
        StateDispatch dispatch(runtime_.materials.variants);
        variantState->methods->Delete(variantState, 1);
        variantState = nullptr;
    }
    ReleaseTable(textureOffsets);
    if (stateBlocks.storage.data)
        stateBlocks.allocator->release(stateBlocks.allocator->context, stateBlocks.storage.data);
    ReleaseTable(dynamicValues);
    ReleaseTable(staticValues);
}
ShaderElement::~ShaderElement() noexcept(false) {
    ReleaseOwnedFields();
}
void ShaderElement::BindHostDeletion(void* context, void (*destroy)(void*, ShaderElement&)) noexcept {
    hostDeleteContext_ = context;
    hostDelete_ = destroy;
}
void ShaderElement::DeleteThis() {
    if (hostDelete_)
        hostDelete_(hostDeleteContext_, *this);
    else
        lrc::foundation::DObject::DeleteThis();
}
const char* ShaderElement::ClassName() const {
    return "ShaderElement";
}
void ShaderElement::Execute(ShaderScriptWords& words, std::uint8_t upload, ShaderScriptBytes* overrides) {
    ShaderScriptClass shaderClass{};
    shaderClass.specialTextureOffset = code->flagsByteOffset;
    ShaderOverrideMap overrideMap{};
    if (selectedPasses) {
        const auto& table = selectedPasses->overrides;
        overrideMap.capacity = table.storage.capacity;
        overrideMap.count = table.storage.count;
        overrideMap.entries = reinterpret_cast<ShaderOverrideEntry*>(table.storage.data);
        overrideMap.allocator = table.allocator;
    }
    ShaderScriptElement view{};
    view.shaderClass = &shaderClass;
    view.staticValues = staticValues.storage.data;
    view.dynamicValues = {dynamicValues.storage.capacity, dynamicValues.storage.count,
                          dynamicValues.storage.data, dynamicValues.allocator};
    view.vertexParameters = vertexParameters;
    view.overrides = selectedPasses ? &overrideMap : nullptr;
    view.nameCount = shaderName.storage.count;
    view.name = Text(shaderName);
    view.vertexParametersUploaded = vertexParametersUploaded;
    ExecuteShaderScript(runtime_.script, view, words, upload, overrides);
    dynamicValues.storage = {view.dynamicValues.capacity, view.dynamicValues.count, view.dynamicValues.data};
    vertexParameters = view.vertexParameters;
    vertexParametersUploaded = view.vertexParametersUploaded;
}
void ConnectMaterialElementScriptExecutor(MaterialElementRuntime& runtime) {
    runtime.stateBlocks.executorContext = &runtime;
    runtime.stateBlocks.executeScript = [](void*, void* context, const void* storage, std::uint32_t upload,
                                           std::uint32_t overrides) {
        const auto& source = *static_cast<const ShaderValueTable<std::uint32_t>*>(storage);
        ShaderScriptWords words{source.storage.capacity, source.storage.count,
                                reinterpret_cast<std::uint32_t*>(source.storage.data), source.allocator};
        static_cast<ShaderElement*>(context)->Execute(
            words, static_cast<std::uint8_t>(upload),
            reinterpret_cast<ShaderScriptBytes*>(static_cast<std::uintptr_t>(overrides)));
    };
}
} // namespace dagor_native::shaders
