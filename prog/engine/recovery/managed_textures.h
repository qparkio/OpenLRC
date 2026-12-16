#pragma once
#include "game_resource_factories.h"
#include <array>

namespace lrc::resources {
// Native managed-texture factory slots +00/+04/+08. Registration is per
// managed variant; the same name/id is registered twice for the two variants.
class ManagedTextureFactory {
public:
    virtual ~ManagedTextureFactory() = default;
    virtual void RegisterName(const char* name, ManagedTextureId) = 0;
    virtual RawTexture CreateTexture(ManagedTextureId, std::int32_t variant) = 0;
    virtual void ReleaseTexture(RawTexture, ManagedTextureId, std::int32_t variant) = 0;
};
class ManagedTextureServices {
public:
    virtual ~ManagedTextureServices() = default;
    virtual ManagedTextureFactory* DefaultFactory() = 0; // 007030D4
    virtual ManagedTextureFactory* EmbmFactory() = 0; // original object 009A2280
    virtual const char* TextureName(std::uint32_t token) = 0; // 006FA164
};

// Owning semantic counterpart of one 0x28-byte native variant. Two variants
// occur in each 0x64-byte native managed record, after its 16-byte name.
struct ManagedTextureVariant {
    bool strictDestruction = false;
    ManagedTextureFactory* factory = nullptr;
    RawTexture texture = 0;
    std::uint32_t references = 0;
    std::string name;
    ManagedTextureId resourceId = -1;
    std::int32_t variant = 2;

    bool Initialize(const char* name, ManagedTextureFactory*, RawTexture,
        ManagedTextureId, std::int32_t variant); // 0071BA04
    RawTexture Acquire(); // 0071B284
    void Release(); // 0071B304
    void CheckDestruction() const; // diagnostic portion of 0071A4BC
    [[noreturn]] void Fail(const char* reason) const; // 0071B88C
};
struct ManagedTextureRecord {
    std::string name;
    std::array<ManagedTextureVariant, 2> variants;
    ManagedTextureId id = -1;
    bool Matches(const char* name); // 0071ACB0, mutates stored name's case
};
class ManagedTextureManager {
public:
    explicit ManagedTextureManager(ManagedTextureServices& services) : services_(services) {}
    ManagedTextureId RegisterTexture(const char* name, RawTexture); // 0071A9A0
    ManagedTextureId RegisterName(const char* name, ManagedTextureFactory* = nullptr); // 0071B4E4
    ManagedTextureId RegisterToken(std::uint32_t token, bool embm); // 0071B344
    ManagedTextureId FindName(const char* name); // 0071B1A4
    const std::string& Name(ManagedTextureId) const; // 0071B088
    void UnregisterTexture(ManagedTextureId); // 0071B21C
    RawTexture Acquire(ManagedTextureId, std::int32_t variant); // 0071B248 / 0071B268
    void Release(ManagedTextureId, std::int32_t variant); // 0071B2CC / 0071B2E8
    RawTexture GetTexture(ManagedTextureId, std::int32_t variant) const; // 0071B818 / 0071B840
    std::int32_t ReferenceCount(ManagedTextureId) const; // 0071B850
    void Clear(); // 0071A078
    ManagedTextureRecord* Record(ManagedTextureId); // 005026EC
    const ManagedTextureRecord* Record(ManagedTextureId) const;
    const std::vector<std::unique_ptr<ManagedTextureRecord>>& Records() const noexcept { return records_; }
private:
    ManagedTextureRecord* Find(const char* name);
    ManagedTextureId Append(const char* name, ManagedTextureFactory*, RawTexture);
    ManagedTextureServices& services_;
    std::vector<std::unique_ptr<ManagedTextureRecord>> records_;
};

// Original exported wrappers use a process singleton. Here the manager is an
// explicit parameter so hosts can own its lifetime; forwarding order is kept.
ManagedTextureId RegisterManagedTextureName(ManagedTextureManager&, const char*); // 0068DF9C
ManagedTextureId RegisterManagedTextureName(ManagedTextureManager&, const char*, ManagedTextureFactory*); // 0068DFB4
ManagedTextureId RegisterManagedTexture(ManagedTextureManager&, const char*, RawTexture); // 0068DFCC
const char* ManagedTextureName(ManagedTextureManager&, ManagedTextureId); // 0068DFE4
ManagedTextureId FindManagedTexture(ManagedTextureManager&, const char*); // 0068E010
void UnregisterManagedTexture(ManagedTextureManager&, ManagedTextureId); // 0068E124
RawTexture AcquireManagedTexture(ManagedTextureManager&, ManagedTextureId, std::int32_t variant); // 0068E138
void ReleaseManagedTexture(ManagedTextureManager&, ManagedTextureId, std::int32_t variant); // 0068E150
ManagedTextureId RegisterManagedTextureToken(ManagedTextureManager&, std::uint32_t, bool); // 0068E168
RawTexture GetManagedTexture(ManagedTextureManager&, ManagedTextureId, std::int32_t variant); // 0068E180
std::int32_t ManagedTextureReferenceCount(ManagedTextureManager&, ManagedTextureId); // 0068E198

// Connects the restored game-resource factory to the restored manager. The
// concrete image decoder and graphics-object destructor are the only services
// supplied by the host at this boundary.
class ManagedResourceTextureHost final : public ResourceTextureHost {
public:
    ManagedResourceTextureHost(ManagedTextureManager& manager, ResourceTextureCodec& codec)
        : manager_(manager), codec_(codec) {}
    RawTexture DecodeTexture(ResourcePackInput& input, int size, int option, std::uint32_t flags,
        int option2, int option3, int option4) override {
        return codec_.DecodeTexture(input, size, option, flags, option2, option3, option4);
    }
    ManagedTextureId RegisterTexture(const char* name, RawTexture raw) override {
        return RegisterManagedTexture(manager_, name, raw);
    }
    std::int32_t ReferenceCount(ManagedTextureId id) override { return ManagedTextureReferenceCount(manager_, id); }
    RawTexture GetTexture(ManagedTextureId id, std::int32_t variant) override { return GetManagedTexture(manager_, id, variant); }
    void UnregisterTexture(ManagedTextureId id) override { UnregisterManagedTexture(manager_, id); }
    void DestroyTexture(RawTexture raw) override { codec_.DestroyTexture(raw); }
private:
    ManagedTextureManager& manager_;
    ResourceTextureCodec& codec_;
};
}
