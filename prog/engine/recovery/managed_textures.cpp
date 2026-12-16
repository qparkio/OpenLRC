#include "managed_textures.h"
#include <algorithm>

namespace lrc::resources {
namespace {
void LowerAscii(std::string& text) {
    for (char& c : text) if (c >= 'A' && c <= 'Z') c += 'a' - 'A';
}
bool IsSlash(char c) { return c == '/' || c == '\\'; }
std::int32_t Signed(std::uint32_t value) { return static_cast<std::int32_t>(value); }
}
[[noreturn]] void ManagedTextureVariant::Fail(const char* reason) const {
    throw ResourceError("texManager: <ID=" + std::to_string(resourceId) + " name='" + name +
        "' mtt=" + std::to_string(variant) + " ref=" + std::to_string(Signed(references)) + "> - " + reason);
}
bool ManagedTextureVariant::Initialize(const char* newName, ManagedTextureFactory* newFactory,
    RawTexture raw, ManagedTextureId id, std::int32_t type) {
    if (texture || references) Fail("try to init texture with refCount != 0!");
    name = newName ? newName : "";
    factory = newFactory;
    texture = raw;
    resourceId = id;
    variant = type;
    if (factory) factory->RegisterName(name.c_str(), resourceId);
    return true;
}
RawTexture ManagedTextureVariant::Acquire() {
    if (resourceId == -1) return 0;
    if (!texture && !factory) Fail("cannot get texture: baseTexture & factory is NULL!");
    if (!texture) texture = factory->CreateTexture(resourceId, variant);
    if (texture) ++references;
    return texture;
}
void ManagedTextureVariant::Release() {
    if (resourceId == -1 || !texture) return;
    // The original clamps a nonpositive SIGNED count to zero, then subtracts
    // one, leaving -1. It is deliberately not a saturating decrement.
    if (Signed(references) <= 0) references = 0;
    --references;
    if (!references && factory) {
        factory->ReleaseTexture(texture, resourceId, variant);
        texture = 0;
    }
}
void ManagedTextureVariant::CheckDestruction() const {
    if (!references || !strictDestruction) return;
    const char* type = variant == 0 ? "MTTT_NONE" : variant == 1 ? "MTTT_EMBM" : "<unknown>";
    const auto reason = std::string("(tm=") + type + ") refcount == " + std::to_string(Signed(references)) +
        (texture ? ", texture is not released correctly!" : ", but baseTexture is NULL!");
    Fail(reason.c_str());
}
bool ManagedTextureRecord::Matches(const char* requestedName) {
    std::string requested = requestedName ? requestedName : "";
    LowerAscii(name);
    if (requested.size() != name.size()) return false;
    LowerAscii(requested);
    for (std::size_t i = 0; i < requested.size(); ++i) {
        if (IsSlash(requested[i])) {
            if (!IsSlash(name[i])) return false;
        } else {
            if (requested[i] == '.' && name[i] == '.' &&
                requested.find_first_of("/\\", i) == std::string::npos &&
                name.find_first_of("/\\", i) == std::string::npos) return true;
            if (requested[i] != name[i]) return false;
        }
    }
    return true;
}
ManagedTextureRecord* ManagedTextureManager::Record(ManagedTextureId id) {
    return id >= 0 && static_cast<std::size_t>(id) < records_.size() ? records_[id].get() : nullptr;
}
const ManagedTextureRecord* ManagedTextureManager::Record(ManagedTextureId id) const {
    return id >= 0 && static_cast<std::size_t>(id) < records_.size() ? records_[id].get() : nullptr;
}
ManagedTextureRecord* ManagedTextureManager::Find(const char* name) {
    for (const auto& record : records_) if (record && record->Matches(name)) return record.get();
    return nullptr;
}
ManagedTextureId ManagedTextureManager::Append(const char* name, ManagedTextureFactory* factory, RawTexture raw) {
    const auto id = static_cast<ManagedTextureId>(records_.size());
    auto record = std::make_unique<ManagedTextureRecord>();
    record->name = name;
    record->id = id;
    for (int variant = 0; variant < 2; ++variant)
        record->variants[variant].Initialize(name, factory, raw, id, variant);
    // Factory registration sees the previous table; the record is appended
    // only after both variants have been initialized.
    records_.push_back(std::move(record));
    return id;
}
ManagedTextureId ManagedTextureManager::RegisterTexture(const char* name, RawTexture texture) {
    if (!name) return -1;
    if (const auto* found = Find(name)) return found->id;
    return Append(name, nullptr, texture);
}
ManagedTextureId ManagedTextureManager::RegisterName(const char* name, ManagedTextureFactory* factory) {
    if (!name) return -1;
    if (const auto* found = Find(name)) return found->id;
    if (!factory) factory = services_.DefaultFactory();
    return Append(name, factory, 0);
}
ManagedTextureId ManagedTextureManager::RegisterToken(std::uint32_t token, bool embm) {
    if (token == 0xffff) return -1;
    const auto* name = services_.TextureName(token & 0xffff);
    if (!name || !*name) return -1;
    return RegisterName(name, embm ? services_.EmbmFactory() : nullptr);
}
ManagedTextureId ManagedTextureManager::FindName(const char* name) {
    const auto* found = Find(name ? name : "");
    return found ? found->id : -1;
}
const std::string& ManagedTextureManager::Name(ManagedTextureId id) const {
    static const std::string empty;
    const auto* record = Record(id);
    return record ? record->name : empty;
}
void ManagedTextureManager::UnregisterTexture(ManagedTextureId id) {
    if (!Record(id)) return;
    auto record = std::move(records_[id]);
    record->variants[1].CheckDestruction();
    record->variants[0].CheckDestruction();
}
RawTexture ManagedTextureManager::Acquire(ManagedTextureId id, std::int32_t variant) {
    auto* record = Record(id);
    return record ? record->variants[variant].Acquire() : 0;
}
void ManagedTextureManager::Release(ManagedTextureId id, std::int32_t variant) {
    if (auto* record = Record(id)) record->variants[variant].Release();
}
RawTexture ManagedTextureManager::GetTexture(ManagedTextureId id, std::int32_t variant) const {
    const auto* record = Record(id);
    return record ? record->variants[variant].texture : 0;
}
std::int32_t ManagedTextureManager::ReferenceCount(ManagedTextureId id) const {
    const auto* record = Record(id);
    return record ? Signed(record->variants[0].references + record->variants[1].references) : 0;
}
void ManagedTextureManager::Clear() {
    for (const auto& record : records_) if (record) {
        record->variants[1].CheckDestruction();
        record->variants[0].CheckDestruction();
    }
    std::vector<std::unique_ptr<ManagedTextureRecord>>().swap(records_);
}
ManagedTextureId RegisterManagedTextureName(ManagedTextureManager& m, const char* name) { return m.RegisterName(name); }
ManagedTextureId RegisterManagedTextureName(ManagedTextureManager& m, const char* name, ManagedTextureFactory* f) { return m.RegisterName(name, f); }
ManagedTextureId RegisterManagedTexture(ManagedTextureManager& m, const char* name, RawTexture t) { return m.RegisterTexture(name, t); }
const char* ManagedTextureName(ManagedTextureManager& m, ManagedTextureId id) { return m.Name(id).c_str(); }
ManagedTextureId FindManagedTexture(ManagedTextureManager& m, const char* name) { return m.FindName(name); }
void UnregisterManagedTexture(ManagedTextureManager& m, ManagedTextureId id) { m.UnregisterTexture(id); }
RawTexture AcquireManagedTexture(ManagedTextureManager& m, ManagedTextureId id, int variant) { return m.Acquire(id, variant); }
void ReleaseManagedTexture(ManagedTextureManager& m, ManagedTextureId id, int variant) { m.Release(id, variant); }
ManagedTextureId RegisterManagedTextureToken(ManagedTextureManager& m, std::uint32_t token, bool embm) { return m.RegisterToken(token, embm); }
RawTexture GetManagedTexture(ManagedTextureManager& m, ManagedTextureId id, int variant) { return m.GetTexture(id, variant); }
std::int32_t ManagedTextureReferenceCount(ManagedTextureManager& m, ManagedTextureId id) { return m.ReferenceCount(id); }
}
