#pragma once
#include "game_resources.h"

namespace lrc::resources {
using RawTexture = std::uintptr_t;
using ManagedTextureId = std::int32_t;

// Decoder/managed-texture services are explicit typed interfaces. Production
// adapters compose this factory with DtxResourceTextureCodec and the recovered
// ManagedTextureManager; graphics-device calls retain their own boundary.
class ResourceTextureCodec {
public:
    virtual ~ResourceTextureCodec() = default;
    // dataSize <= 0 means the native decoder reads the size from the stream.
    virtual RawTexture DecodeTexture(ResourcePackInput&, std::int32_t dataSize,
        std::int32_t quality, std::uint32_t flags, std::int32_t mipLevels,
        std::int32_t fatalOnError, std::int32_t software) = 0;
    virtual void DestroyTexture(RawTexture) = 0;
};
class ResourceTextureHost : public ResourceTextureCodec {
public:
    virtual ManagedTextureId RegisterTexture(const char* name, RawTexture) = 0;
    virtual std::int32_t ReferenceCount(ManagedTextureId) = 0;
    virtual RawTexture GetTexture(ManagedTextureId, std::int32_t variant) = 0;
    virtual void UnregisterTexture(ManagedTextureId) = 0;
};
struct TextureResourceEntry {
    std::int32_t canonicalId;
    ManagedTextureId textureId;
};
class TextureResourceFactory final : public GameResourceFactory {
public:
    TextureResourceFactory(GameResources& resources, ResourceTextureHost& host)
        : resources_(resources), host_(host) {}
    std::uint32_t ClassId() override { return 0xfa2d34b4u; } // 006BEE88
    const char* ClassName() override { return "Texture"; } // 006BEE90
    ResourceHandle Acquire(std::int32_t resourceId) override; // 006BEE98
    void AddReference(ResourceHandle) override {} // shared 004010C4
    void Release(ResourceHandle) override {} // shared 004010C4
    void ReleaseId(std::int32_t) override {} // shared 004010C4
    void FreeUnused() override; // 006BEF0C
    void ReadResourceData(std::int32_t canonicalId, ResourcePackInput&) override; // 006BEFE0
    void CreateResource(std::int32_t, std::int32_t, const std::int32_t*, std::int32_t) override {} // 00696A08
    const std::vector<TextureResourceEntry>& Entries() const noexcept { return entries_; }
private:
    const TextureResourceEntry* Find(std::int32_t canonicalId) const;
    GameResources& resources_;
    ResourceTextureHost& host_;
    std::vector<TextureResourceEntry> entries_;
};

// Effect payloads call this resolver while loading their parameters. Each valid
// index acquires the referenced game resource (and therefore its reference).
class EffectReferenceResolver {
public:
    EffectReferenceResolver(GameResources& resources, const std::int32_t* ids, std::int32_t count)
        : resources_(resources), ids_(ids), count_(count) {}
    ResourceHandle Resolve(std::int32_t index); // 006C0014
private:
    GameResources& resources_;
    const std::int32_t* ids_;
    std::int32_t count_;
};
class ResourceEffect {
public:
    virtual ~ResourceEffect() = default;
    // Native deleting destructor at effect vtable +00, called with flag 1.
    virtual void Destroy() = 0;
    virtual void LoadParameters(const void* data, std::int32_t size,
        EffectReferenceResolver&) = 0; // native effect vtable +08
};
class EffectPrototype {
public:
    virtual ~EffectPrototype() = default;
    virtual ResourceEffect* Create() = 0; // native prototype vtable +00
    virtual const char* ClassName() = 0; // +08
    virtual bool IsClass(std::uint32_t) = 0; // +0C
};
class EffectPrototypeRegistry {
public:
    EffectPrototype* Find(const char* className); // 005848A8
    // Explicit host registration boundary. The original registry uses 8-byte
    // pairs; lookup only examines their first pointer. The second word's
    // ownership policy is not inferred here.
    std::vector<EffectPrototype*>& Prototypes() noexcept { return prototypes_; }
private:
    std::vector<EffectPrototype*> prototypes_;
};
struct EffectClassData {
    std::int32_t canonicalId;
    EffectPrototype* prototype = nullptr;
    std::vector<std::uint8_t> parameters;
};
struct EffectResourceEntry {
    std::int32_t resourceId;
    ResourceEffect* effect = nullptr;
    std::uint32_t references = 0;
};
class EffectResourceFactory final : public GameResourceFactory {
public:
    explicit EffectResourceFactory(GameResources& resources) : resources_(resources) {}
    std::uint32_t ClassId() override { return 0x88b7a117u; } // 006BF3C4
    const char* ClassName() override { return "Effect"; } // 006BF3CC
    ResourceHandle Acquire(std::int32_t resourceId) override; // 006BF3D4
    void AddReference(ResourceHandle) override; // 006BF468
    void Release(ResourceHandle) override; // 006BF634
    void ReleaseId(std::int32_t) override; // 006BF4BC
    void FreeUnused() override; // 006BF7AC
    void ReadResourceData(std::int32_t canonicalId, ResourcePackInput&) override; // 006BF934
    void CreateResource(std::int32_t resourceId, std::int32_t canonicalId,
        const std::int32_t* references, std::int32_t referenceCount) override; // 006BFCF8
    void ClearCache();
    EffectPrototypeRegistry& Prototypes() noexcept { return prototypes_; }
    const std::vector<EffectClassData>& ClassData() const noexcept { return classData_; }
    const std::vector<EffectResourceEntry>& Entries() const noexcept { return entries_; }
private:
    EffectResourceEntry* FindId(std::int32_t);
    EffectResourceEntry* FindHandle(ResourceHandle);
    EffectClassData* FindClass(std::int32_t);
    void DropReference(EffectResourceEntry*);
    GameResources& resources_;
    std::vector<EffectClassData> classData_;
    std::vector<EffectResourceEntry> entries_;
    EffectPrototypeRegistry prototypes_;
};

// Owning counterpart of the two original process singletons, bound to one
// resource manager. Repeated registration reuses the same factory object.
class DefaultResourceFactories {
public:
    DefaultResourceFactories(GameResources& resources, ResourceTextureHost& textures)
        : resources_(resources), textures_(&textures) {}
    DefaultResourceFactories(GameResources& resources, TextureResourceFactory& existing)
        : resources_(resources), externalTexture_(&existing) {}
    TextureResourceFactory& RegisterTexture(); // 006BF36C
    EffectResourceFactory& RegisterEffects(); // 006C0044
    void ClearEffects();
    EffectPrototypeRegistry* EffectPrototypes() noexcept; // 006C0034
private:
    GameResources& resources_;
    ResourceTextureHost* textures_ = nullptr;
    TextureResourceFactory* externalTexture_ = nullptr;
    std::unique_ptr<TextureResourceFactory> textureFactory_;
    std::unique_ptr<EffectResourceFactory> effectFactory_;
};
}
