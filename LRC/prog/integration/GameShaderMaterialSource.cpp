#include "GameShaderMaterialSource.h"
#include "memory/MemoryManagers.h"
#include <algorithm>
#include <cstring>
#include <iterator>
#include <stdexcept>
#include <utility>

namespace lrc::game {
namespace {
using Source = NativeGameMaterialSource;
using Group = NativeGameMaterialGroup;
using Methods = NativeGameMaterialSourceMethods;
GameMaterialSourceServices* activeMaterialSources;

void freeString(char*& field) {
    auto* text = std::exchange(field, nullptr);
    auto* allocator = lrc_score_host::stringAllocator;
    if (text) allocator->methods->release(allocator, text);
}
void freeStorage(void* value, std::uint32_t flags) {
    if (flags & 1u) GameMaterialSourceServices::Required().foundation.ReleaseAnyMemory(value);
}

// The loader uses the same virtual interface for a single source and a
// group. Group slot 7 counts children and slot 8 selects one by index.
template <int value> int __fastcall constant(Source*, void*) {
    return value;
}
std::uint32_t __fastcall missingTexture(Source*, void*, int) {
    return 0xffff;
}
void __fastcall ignoreTexture(Source*, void*, int, std::uint16_t) {}
float __fastcall noOption(Source*, void*, int) {
    return 0.0f;
}
std::uint32_t __fastcall sourceFlags(Source* source, void*, std::uint32_t) {
    return source->sourceFlags;
}
std::uintptr_t __fastcall noChildren(Source*, void*) {
    return 0;
}
Source* __fastcall self(Source* source, void*, std::uint32_t) {
    return source;
}
const char* __fastcall noShader(Source*, void*) {
    return nullptr;
}
void __fastcall ignoreShader(Source*, void*, const char*) {}

std::uint32_t __fastcall textureToken(Source* source, void*, int index) {
    return unsigned(index) < std::size(source->textureTokens) ? source->textureTokens[index] : 0xffff;
}
void __fastcall setTextureToken(Source* source, void*, int index, std::uint16_t token) {
    if (unsigned(index) < std::size(source->textureTokens)) source->textureTokens[index] = token;
}
float __fastcall textureOption(Source* source, void*, int index) {
    return unsigned(index) < std::size(source->textureOptions) ? source->textureOptions[index] : 0.0f;
}
const char* __fastcall shaderClass(Source* source, void*) {
    return source->shaderClass;
}
std::uintptr_t __fastcall childCount(Group* group, void*) {
    return group->sources.count;
}
Source* __fastcall childAt(Group* group, void*, std::uint32_t index) {
    const auto& children = group->sources;
    return index < unsigned(children.count) ? children.entries[index] : nullptr;
}
std::uint32_t __fastcall childFlags(Group* group, void*, std::uint32_t index) {
    auto* child = childAt(group, nullptr, std::uint16_t(index));
    return child ? child->sourceFlags : 0;
}
void __fastcall destroyBase(Source*, void*, std::uint32_t);
void __fastcall destroySource(Source*, void*, std::uint32_t);
void __fastcall destroyGroup(Group*, void*, std::uint32_t);

// Only the Win32 vtable boundary changes the calling convention.
const Methods baseMethods{reinterpret_cast<decltype(Methods::destroy)>(destroyBase),
                          reinterpret_cast<decltype(Methods::textureCount)>(constant<0>),
                          reinterpret_cast<decltype(Methods::textureToken)>(missingTexture),
                          reinterpret_cast<decltype(Methods::setTextureToken)>(ignoreTexture),
                          reinterpret_cast<decltype(Methods::textureOption)>(noOption),
                          reinterpret_cast<decltype(Methods::flags)>(sourceFlags),
                          reinterpret_cast<decltype(Methods::sourceType)>(constant<1>),
                          reinterpret_cast<decltype(Methods::childCount)>(noChildren),
                          reinterpret_cast<decltype(Methods::identity)>(self),
                          reinterpret_cast<decltype(Methods::shaderClass)>(noShader),
                          reinterpret_cast<decltype(Methods::setShaderClass)>(ignoreShader)};
const Methods sourceMethods{reinterpret_cast<decltype(Methods::destroy)>(destroySource),
                            reinterpret_cast<decltype(Methods::textureCount)>(constant<8>),
                            reinterpret_cast<decltype(Methods::textureToken)>(textureToken),
                            reinterpret_cast<decltype(Methods::setTextureToken)>(setTextureToken),
                            reinterpret_cast<decltype(Methods::textureOption)>(textureOption),
                            baseMethods.flags,
                            reinterpret_cast<decltype(Methods::sourceType)>(constant<3>),
                            baseMethods.childCount,
                            baseMethods.identity,
                            reinterpret_cast<decltype(Methods::shaderClass)>(shaderClass),
                            reinterpret_cast<decltype(Methods::setShaderClass)>(SetGameMaterialShaderClass)};
const Methods groupMethods{reinterpret_cast<decltype(Methods::destroy)>(destroyGroup),
                           baseMethods.textureCount,
                           baseMethods.textureToken,
                           baseMethods.setTextureToken,
                           baseMethods.textureOption,
                           reinterpret_cast<decltype(Methods::flags)>(childFlags),
                           reinterpret_cast<decltype(Methods::sourceType)>(constant<2>),
                           reinterpret_cast<decltype(Methods::childCount)>(childCount),
                           reinterpret_cast<decltype(Methods::identity)>(childAt),
                           baseMethods.shaderClass,
                           baseMethods.setShaderClass};

template <class T> void releaseBase(T* value, std::uint32_t flags) {
    value->methods = &baseMethods;
    freeString(value->script);
    freeString(value->name);
    freeStorage(value, flags);
}
void __fastcall destroyBase(Source* source, void*, std::uint32_t flags) {
    releaseBase(source, flags);
}
void __fastcall destroySource(Source* source, void*, std::uint32_t flags) {
    freeString(source->shaderClass);
    releaseBase(source, flags);
}
void __fastcall destroyGroup(Group* group, void*, std::uint32_t flags) {
    auto& children = group->sources;
    for (int i = 0; i < children.count; ++i)
        ReleaseGameMaterialSource(children.entries[i]);
    children.release();
    releaseBase(group, flags);
}
template <class T> void initialize(T& value, const Methods& methods) {
    value.methods = &methods;
    value.sourceFlags = 0;
    value.references = 1;
    value.name = value.script = nullptr;
}
} // namespace

GameMaterialSourceServices::~GameMaterialSourceServices() {
    Deactivate();
}
void GameMaterialSourceServices::Activate() {
    if (activeMaterialSources && activeMaterialSources != this)
        throw std::logic_error("Another material source cache is active");
    activeMaterialSources = this;
}
void GameMaterialSourceServices::Deactivate() noexcept {
    if (activeMaterialSources == this) activeMaterialSources = nullptr;
}
GameMaterialSourceServices& GameMaterialSourceServices::Required() {
    if (!activeMaterialSources) throw std::logic_error("Canonical material source cache is required");
    return *activeMaterialSources;
}

NativeGameMaterialSource* __fastcall ConstructGameMaterialSource(NativeGameMaterialSource* source) {
    initialize(*source, sourceMethods);
    source->shaderClass = nullptr;
    std::fill_n(source->textureTokens, std::size(source->textureTokens), std::uint16_t(0xffff));
    std::fill_n(source->textureOptions, std::size(source->textureOptions), 0.0f);
    return source;
}
NativeGameMaterialGroup* __fastcall ConstructGameMaterialGroup(NativeGameMaterialGroup* group) {
    initialize(*group, groupMethods);
    group->sources.initialize(lrc_score_host::scoreAllocator);
    return group;
}
void __fastcall ReleaseGameMaterialSource(NativeGameMaterialSource* source) {
    if (!source || --source->references > 0) return;
    auto& pool = GameMaterialSourceServices::Required().pool;
    for (int i = 0; i < pool.count; ++i) {
        if (pool.entries[i] != source) continue;
        const int remaining = --pool.count - i;
        if (remaining)
            std::memmove(pool.entries + i, pool.entries + i + 1, remaining * sizeof(*pool.entries));
        break;
    }
    source->methods->destroy(source, 1);
}
void __fastcall SetGameMaterialShaderClass(NativeGameMaterialSource* source, void*, const char* text) {
    auto& foundation = GameMaterialSourceServices::Required().foundation;
    // The caller can supply the current class name, or a suffix of it.
    auto* copy = memory::DuplicateString(text, foundation.CapturedAllocator(lrc_score_host::stringAllocator));
    if (!copy) {
        constexpr auto file = "../..\\prog/engine/core\\mattex.cpp";
        auto& diagnostics = foundation.Diagnostics();
        diagnostics.SetContext(file, 0x7f);
        diagnostics.FatalImmediate("verify failed in %s:%i,%s() :\n\"%s\"\n", file, 0x7f,
                                   "NullMat::setclassname", "classname");
        return;
    }
    freeString(source->shaderClass);
    source->shaderClass = copy;
}
} // namespace lrc::game
