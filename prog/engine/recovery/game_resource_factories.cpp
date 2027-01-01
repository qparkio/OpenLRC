#include "game_resource_factories.h"
#include <algorithm>

namespace lrc::resources {
namespace {
ResourceHandle TextureHandle(ManagedTextureId id) {
    return static_cast<std::uint32_t>(id);
}
bool EqualClassName(const char* left, const char* right) {
    // The executable's initial C locale folds ASCII, leaving bytes >=128 alone.
    for (;;) {
        auto a = static_cast<unsigned char>(*left++);
        auto b = static_cast<unsigned char>(*right++);
        if (a >= 'A' && a <= 'Z') a += 'a' - 'A';
        if (b >= 'A' && b <= 'Z') b += 'a' - 'A';
        if (a != b) return false;
        if (!a) return true;
    }
}
}
const TextureResourceEntry* TextureResourceFactory::Find(std::int32_t id) const {
    const auto it = std::find_if(entries_.begin(), entries_.end(),
        [id](const auto& entry) { return entry.canonicalId == id; });
    return it == entries_.end() ? nullptr : &*it;
}
ResourceHandle TextureResourceFactory::Acquire(std::int32_t resourceId) {
    const auto canonicalId = resources_.CanonicalId(resourceId);
    if (canonicalId == -1) return TextureHandle(-1);
    if (!Find(canonicalId)) resources_.EnsureLoaded(resourceId);
    const auto* entry = Find(canonicalId);
    return TextureHandle(entry ? entry->textureId : -1);
}
void TextureResourceFactory::ReadResourceData(std::int32_t canonicalId, ResourcePackInput& input) {
    if (Find(canonicalId)) return;
    const auto texture = host_.DecodeTexture(input, -1, -1, 0x4c0, 0, 0, 0);
    ManagedTextureId id = -1;
    if (texture) {
        const auto name = "dtx:" + std::to_string(canonicalId);
        id = host_.RegisterTexture(name.c_str(), texture);
    } else {
        (void)resources_.ResourceName(canonicalId); // native diagnostic
    }
    // Failed loads remain cached as -1; a later Acquire must not retry them.
    entries_.push_back({canonicalId, id});
}
void TextureResourceFactory::FreeUnused() {
    for (std::size_t remaining = entries_.size(); remaining; --remaining) {
        const auto index = remaining - 1;
        const auto id = entries_[index].textureId;
        if (host_.ReferenceCount(id) != 0) continue;
        const auto texture = host_.GetTexture(id, 0);
        host_.UnregisterTexture(id);
        entries_.erase(entries_.begin() + index);
        // The destructor sees the already erased cache entry.
        if (texture) host_.DestroyTexture(texture);
    }
}
ResourceHandle EffectReferenceResolver::Resolve(std::int32_t index) {
    return index >= 0 && index < count_ ? resources_.Acquire(ids_[index]) : 0;
}
EffectPrototype* EffectPrototypeRegistry::Find(const char* name) {
    for (std::size_t i = 0; i < prototypes_.size(); ++i) {
        auto* prototype = prototypes_[i];
        if (!prototype) continue;
        const auto* candidate = prototype->ClassName();
        if (candidate && EqualClassName(candidate, name)) return prototype;
    }
    return nullptr;
}
EffectResourceEntry* EffectResourceFactory::FindId(std::int32_t id) {
    const auto it = std::find_if(entries_.begin(), entries_.end(),
        [id](const auto& entry) { return entry.resourceId == id; });
    return it == entries_.end() ? nullptr : &*it;
}
EffectResourceEntry* EffectResourceFactory::FindHandle(ResourceHandle handle) {
    const auto it = std::find_if(entries_.begin(), entries_.end(),
        [handle](const auto& entry) { return reinterpret_cast<ResourceHandle>(entry.effect) == handle; });
    return it == entries_.end() ? nullptr : &*it;
}
EffectClassData* EffectResourceFactory::FindClass(std::int32_t id) {
    const auto it = std::find_if(classData_.begin(), classData_.end(),
        [id](const auto& data) { return data.canonicalId == id; });
    return it == classData_.end() ? nullptr : &*it;
}
ResourceHandle EffectResourceFactory::Acquire(std::int32_t id) {
    if (!FindId(id)) resources_.EnsureLoaded(id);
    auto* entry = FindId(id);
    if (!entry) return 0;
    ++entry->references; // including a cached null effect; modulo 2^32
    return reinterpret_cast<ResourceHandle>(entry->effect);
}
void EffectResourceFactory::AddReference(ResourceHandle handle) {
    if (auto* entry = FindHandle(handle)) ++entry->references;
}
void EffectResourceFactory::DropReference(EffectResourceEntry* entry) {
    if (!entry) return;
    if (entry->references) --entry->references;
    else (void)resources_.ResourceName(entry->resourceId); // native warning
}
void EffectResourceFactory::Release(ResourceHandle handle) { DropReference(FindHandle(handle)); }
void EffectResourceFactory::ReleaseId(std::int32_t id) { DropReference(FindId(id)); }
void EffectResourceFactory::FreeUnused() {
    for (std::size_t remaining = entries_.size(); remaining; --remaining) {
        const auto index = remaining - 1;
        if (entries_[index].references) continue;
        if (entries_[index].effect) entries_[index].effect->Destroy();
        entries_[index].effect = nullptr;
        entries_.erase(entries_.begin() + index);
    }
    // Original releases EVERY class payload, including those whose created
    // effect instances still have references. Prototypes are borrowed.
    std::vector<EffectClassData>().swap(classData_);
}
void EffectResourceFactory::ReadResourceData(std::int32_t id, ResourcePackInput& input) {
    if (FindClass(id)) return;
    const auto index = classData_.size();
    classData_.push_back({id, nullptr, {}});
    std::uint8_t lengthBytes[2];
    input.Read(lengthBytes, 2);
    const auto length = lengthBytes[0] | (static_cast<unsigned>(lengthBytes[1]) << 8);
    std::string className(length, '\0');
    input.Read(className.data(), static_cast<std::int32_t>(length));
    auto* prototype = prototypes_.Find(className.c_str());
    if (!prototype || !prototype->IsClass(0x1867a06b)) return;
    classData_[index].prototype = prototype;
    const auto bytes = input.BeginBlock();
    if (bytes < 0) throw foundation::StreamError("negative effect parameter block");
    auto& parameters = classData_[index].parameters;
    parameters.resize(static_cast<std::size_t>(bytes));
    input.Read(parameters.empty() ? nullptr : parameters.data(), bytes);
    input.EndBlock();
}
void EffectResourceFactory::CreateResource(std::int32_t id, std::int32_t canonicalId,
    const std::int32_t* references, std::int32_t count) {
    if (FindId(id)) return;
    auto* data = FindClass(canonicalId);
    if (!data) { (void)resources_.ResourceName(canonicalId); return; }
    const auto index = entries_.size();
    entries_.push_back({id, nullptr, 0});
    if (!data->prototype) return;
    auto* effect = data->prototype->Create();
    if (!effect) return;
    EffectReferenceResolver resolver(resources_, references, count);
    try {
        effect->LoadParameters(data->parameters.empty() ? nullptr : data->parameters.data(),
            static_cast<std::int32_t>(data->parameters.size()), resolver);
        entries_[index].effect = effect;
    } catch (...) {
        effect->Destroy();
        entries_.erase(entries_.begin() + index);
        throw;
    }
}
void EffectResourceFactory::ClearCache() {
    for (auto& entry : entries_) if (entry.effect) entry.effect->Destroy();
    entries_.clear();
    classData_.clear();
}
void DefaultResourceFactories::ClearEffects() {
    if (effectFactory_) effectFactory_->ClearCache();
}
TextureResourceFactory& DefaultResourceFactories::RegisterTexture() {
    // The game already registered this factory during engine startup.
    // Keep a single registry entry and a single cache of managed IDs.
    if (externalTexture_) {
        resources_.RegisterFactory(externalTexture_);
        return *externalTexture_;
    }
    if (!textureFactory_) textureFactory_ = std::make_unique<TextureResourceFactory>(resources_, *textures_);
    resources_.RegisterFactory(textureFactory_.get());
    return *textureFactory_;
}
EffectResourceFactory& DefaultResourceFactories::RegisterEffects() {
    if (!effectFactory_) effectFactory_ = std::make_unique<EffectResourceFactory>(resources_);
    resources_.RegisterFactory(effectFactory_.get());
    return *effectFactory_;
}
EffectPrototypeRegistry* DefaultResourceFactories::EffectPrototypes() noexcept {
    return effectFactory_ ? &effectFactory_->Prototypes() : nullptr;
}
}
