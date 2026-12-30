#include "GameShaderElement.h"
#include "GameShaderStorage.h"
#include <algorithm>
#include <new>

namespace lrc::game::material {
namespace {
using lrc_score_host::scoreAllocator;
constexpr auto elementSource = "../..\\prog/engine/Shaders\\ScriptSElem.cpp";

void releaseBlocks(Element& element) {
    auto& owner = services();
    auto& groups = element.stateBlocks;
    for (int g = 0; g < groups.count; ++g) {
        auto* group = groups.entries[g];
        if (!group) continue;
        for (int p = 0; p < group->count; ++p) {
            refreshDriver(owner);
            sh::ReleaseShaderStateBlock(owner.stateBlocks, group->entries[p]);
        }
    }
    for (int g = 0; g < groups.count; ++g) {
        auto* group = groups.entries[g];
        if (group) {
            group->release();
            owner.foundation.ReleaseAnyMemory(group);
        }
    }
    groups.release();
}

void releaseElement(Element& element) {
    auto& owner = services();
    releaseBlocks(element);
    for (int i = 0; i < element.textureOffsets.count; ++i) {
        auto* target = field(element.staticValues, element.textureOffsets.entries[i], 4);
        resources::ReleaseManagedTexture(owner.textures, load<int>(target), 0);
        store(target, -1);
    }
    element.unresolvedTextures.release();
    auto& name = element.shaderName;
    if (name.characters) name.allocator->methods->release(name.allocator, name.characters);
    element.dynamicBindings.release();
    deleteVariantState(element.variantState);
    element.textureOffsets.release();
    element.dynamicValues.release();
    element.staticValues.release();
    DestroyActorReference(element.reference);
}

void __fastcall destroyElement(Element* element, void*, std::uint32_t flags) {
    releaseElement(*element);
    if (flags & 1) services().foundation.ReleaseAnyMemory(element);
}
const char* __fastcall elementName(Element*) {
    return "ShaderElement";
}
int __fastcall noProperty(Element*) {
    return 0;
}
std::uint32_t __fastcall firstFlag(Element* element) {
    return element->property94 & 1u;
}
std::uint32_t __fastcall flags(Element* element) {
    return element->property94;
}
std::uint32_t __fastcall hasTexture(Element* element, void*, int id) {
    const auto& offsets = element->textureOffsets;
    for (int i = 0; i < offsets.count; ++i)
        if (load<int>(field(element->staticValues, offsets.entries[i], 4)) == id) return 1;
    return 0;
}
std::uint32_t __fastcall replaceTexture(Element* element, void*, int previous, int replacement) {
    auto& owner = services();
    bool changed = false;
    const auto& offsets = element->textureOffsets;
    for (int i = 0; i < offsets.count; ++i) {
        auto* data = field(element->staticValues, offsets.entries[i], 8);
        if (load<int>(data) != previous) continue;
        resources::ReleaseManagedTexture(owner.textures, previous, 0);
        const auto texture = resources::AcquireManagedTexture(owner.textures, replacement, 0);
        store(data, replacement);
        store(data + 4, std::uint32_t(texture));
        changed = true;
    }
    if (!changed) return 0;
    for (int i = 0; i < element->stateBlocks.count; ++i) {
        if (!element->code->passGroups[i]) continue;
        const auto& group = *element->stateBlocks.entries[i];
        for (int p = 0; p < group.count; ++p) {
            refreshDriver(owner);
            sh::RefreshShaderStateBlock(owner.stateBlocks, group.entries[p]);
        }
    }
    return 1;
}

const std::uintptr_t elementMethods[14] = {method(destroyElement),
                                           ActorReferenceMethods().unknown04[0],
                                           ActorReferenceMethods().unknown04[1],
                                           ActorReferenceMethods().unknown04[2],
                                           method(ActorReferenceMethods().isClass),
                                           method(elementName),
                                           method(noProperty),
                                           method(capture),
                                           method(drawCaptured),
                                           method(drawImmediate),
                                           method(replaceTexture),
                                           method(hasTexture),
                                           method(firstFlag),
                                           method(flags)};

void buildBlocks(Element& element, const char* name, Progress* progress) {
    auto& owner = services();
    const auto& sources = element.code->passGroups;
    auto& blocks = element.stateBlocks;
    ResizeGameShaderTable(blocks, sources.storage.count);
    if (blocks.count) std::fill_n(blocks.entries, blocks.count, nullptr);
    for (int g = 0; g < blocks.count; ++g) {
        const auto* source = sources[g];
        if (!source) continue;
        auto* group = static_cast<Blocks*>(scoreAllocator->methods->allocate(scoreAllocator, sizeof(Blocks)));
        if (!group) throw sh::MaterialAllocationFailure();
        group->initialize(scoreAllocator);
        blocks.entries[g] = group;
        const auto count = source->passes.storage.count;
        ResizeGameShaderTable(*group, count);
        // Keep only successfully registered IDs visible to unwinding.
        group->count = 0;
        if (progress) progress->methods->step(progress, elementSource, 0x10a);
        for (int p = 0; p < count; ++p) {
            refreshDriver(owner);
            const auto id =
                sh::RegisterShaderStateBlock(owner.stateBlocks, &source->passes[p].state, &element, name);
            group->entries[group->count++] = id;
            if (progress) progress->methods->step(progress, elementSource, 0x10e);
        }
    }
}
void initialize(Element& element, Material& mat, Code& code, Progress* progress) {
    auto& owner = services();
    owner.script.inverseWorldViewValid = owner.script.worldValid = 0;
    const auto* name = text(mat.description.shader->name);
    if (!element.shaderName.allocator)
        element.shaderName.allocator = owner.foundation.RequiredStringAllocator();
    lrc_score_host::assignString(&element.shaderName, name);
    ResizeGameShaderTable(element.staticValues, code.staticByteCount);
    ResizeGameShaderTable(element.dynamicValues, code.dynamicByteCount);
    if (code.staticByteCount) std::memset(element.staticValues.entries, 0, code.staticByteCount);
    {
        GameShaderTable<std::uint8_t> values(element.staticValues);
        GameShaderTable<int> offsets(element.textureOffsets), unresolved(element.unresolvedTextures);
        sh::InitializeMaterialValues(code, mat.description, owner.textures, values.table, offsets.table,
                                     unresolved.table);
    }
    buildBlocks(element, name, progress);
    if (!code.variants.codes.storage.count) {
        element.cachedGroupIndex = 0;
        if (element.stateBlocks.count) element.selectedBlocks = element.stateBlocks.entries[0];
        if (code.passGroups.storage.count) element.selectedPasses = code.passGroups[0];
    } else {
        auto* next = makeVariantState(code.variants, true);
        if (element.variantState != next) deleteVariantState(element.variantState);
        element.variantState = next;
        GameShaderTable<sh::MaterialDynamicBinding> bindings(element.dynamicBindings);
        sh::BindMaterialIntervals(code, *mat.description.shader, owner.names, owner.globals,
                                  owner.foundation.Diagnostics(), bindings.table);
    }
}
} // namespace

Element* createElement(Material& mat, Code& code, Progress* progress) {
    auto* storage = scoreAllocator->methods->allocate(scoreAllocator, sizeof(Element));
    if (!storage) return nullptr;
    auto& e = *new (storage) Element{};
    try {
        ConstructActorReference(e.reference);
        e.reference.methods = reinterpret_cast<const NativeActorReferenceMethods*>(elementMethods);
        e.code = &code;
        e.staticValues.initialize(scoreAllocator);
        e.dynamicValues.initialize(scoreAllocator);
        e.stateBlocks.initialize(scoreAllocator);
        e.cachedGroupIndex = -1;
        e.textureOffsets.initialize(scoreAllocator);
        e.dynamicBindings.initialize(scoreAllocator);
        e.shaderName.allocator = lrc_score_host::stringAllocator;
        e.unresolvedTextures.initialize(scoreAllocator);
        try {
            initialize(e, mat, code, progress);
        } catch (...) {
            releaseElement(e);
            throw;
        }
    } catch (...) {
        services().foundation.ReleaseAnyMemory(&e);
        throw;
    }
    return &e;
}

void updateStaticValue(Element& e, const Material& mat, int index) {
    const auto& bindings = e.code->variables;
    for (int i = 0; i < bindings.storage.count; ++i) {
        const auto& binding = bindings[i];
        if (binding.variableIndex != index) continue;
        const auto& value = mat.description.staticValues[index];
        const auto type = mat.description.shader->staticVariables[index].type;
        if (type == Type::Texture) {
            auto* target = field(e.staticValues, binding.byteOffset, 8);
            auto& textures = services().textures;
            const auto old = load<int>(target);
            if (old != -1) {
                resources::ReleaseManagedTexture(textures, old, 0);
                store(target, -1);
            }
            const auto id = int(value.words[0]);
            store(target, id);
            store(target + 4, std::uint32_t(resources::AcquireManagedTexture(textures, id, 0)));
        } else if (type == Type::Vector || type == Type::Integer || type == Type::Real) {
            const int size = type == Type::Vector ? 16 : 4;
            std::memcpy(field(e.staticValues, binding.byteOffset, size), value.words.data(), size);
        }
        return;
    }
}
} // namespace lrc::game::material
