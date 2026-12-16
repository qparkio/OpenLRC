#pragma once
#include "foundation.h"
#include <memory>
#include <optional>

namespace lrc::streaming {

using AsyncFileHandle = std::uintptr_t;
using TextureHandle = std::uintptr_t;

struct TexturePackEntry {
    std::string name;
    std::uint32_t offset;
    std::uint32_t length;
    std::uint32_t reserved; // Preserved directory word; factory never reads it.
};

struct TexturePackEntry32 {
    std::uint32_t name, offset, length, reserved;
};
struct TexturePack32 {
    std::uint32_t vtable, file, alignment, names, entries, count;
};
static_assert(sizeof(TexturePackEntry32)==0x10);
static_assert(sizeof(TexturePack32)==0x18);

// The file/VFS/texture-codec boundary, not a success-emulating replacement.
// Implementations must supply real I/O and decoding; the reference oracle uses
// a recording host to isolate the native pack's parsing and dispatch decisions.
class TexturePackHost {
public:
    virtual ~TexturePackHost()=default;
    virtual std::unique_ptr<foundation::ByteInput> OpenIndex(const char* path)=0;
    virtual void ResolvePath(std::string& path)=0; // 0079D210; result is ignored
    virtual AsyncFileHandle OpenAsync(const char* path,bool direct)=0; // 007A5000
    virtual std::uint32_t SectorSize(const char* path)=0; // 007A503C
    virtual void CloseAsync(AsyncFileHandle)=0; // 007A5608; zero is allowed
    virtual void* AllocateAligned(std::uint32_t bytes,std::uint32_t alignment)=0;
    virtual void FreeAligned(void*)=0;
    virtual std::int32_t RegisterTexture(const char* name,void* factory)=0;
    virtual const char* TextureName(std::int32_t id)=0;
    // 0070F178 is called with handle, alignment, offset, length, -1, 0x4C0,
    // 0, true, false. The codec itself is a separately recoverable subsystem.
    virtual TextureHandle DecodePackedTexture(AsyncFileHandle,std::uint32_t alignment,
        std::uint32_t offset,std::uint32_t length,std::int32_t mipCount,
        std::uint32_t creationFlags,std::int32_t firstMip,bool fatalOnError,bool systemCopy)=0;
    virtual void ReleaseTexture(TextureHandle)=0; // native texture vtable +04
};

enum class PackIndexStatus { Unavailable, BadMagic, UnsupportedVersion, Loaded };

// Factory vtable 009FAF00. Both accepted on-disk versions have identical
// directory layouts: "DTBP", "1111" or "1112", count, pool size, pool, entries.
class TexturePack {
public:
    TexturePack(TexturePackHost&,const char* path); // 006A5C10
    ~TexturePack(); // 006A3924 / deleting wrapper 006A3904
    TexturePack(const TexturePack&)=delete;
    TexturePack& operator=(const TexturePack&)=delete;
    TextureHandle CreateTexture(std::int32_t id); // 006A6130
    void ReleaseTexture(TextureHandle texture); // 006A61C8
    const std::vector<TexturePackEntry>& Entries() const noexcept {return entries_;}
    AsyncFileHandle File() const noexcept {return file_;}
    // Unsupported-version early return leaves native +08 uninitialized. An
    // empty optional exposes that condition instead of inventing an alignment.
    std::optional<std::uint32_t> Alignment() const noexcept {return alignment_;}
    PackIndexStatus Status() const noexcept {return status_;}
private:
    TexturePackHost& host_;
    std::vector<TexturePackEntry> entries_;
    AsyncFileHandle file_=0;
    std::optional<std::uint32_t> alignment_;
    PackIndexStatus status_=PackIndexStatus::Unavailable;
};

class RegisteredTexturePack {
public:
    RegisteredTexturePack(TexturePackHost&,const char* path); // 006A5AF8
    ~RegisteredTexturePack(); // 006A6094
    RegisteredTexturePack(const RegisteredTexturePack&)=delete;
    RegisteredTexturePack& operator=(const RegisteredTexturePack&)=delete;
    TexturePack& Factory() noexcept {return *factory_;}
    const std::vector<std::int32_t>& TextureIds() const noexcept {return ids_;}
    void ClearTextureIds(); // 006A5BF0; intentionally does not unregister names
private:
    std::vector<std::int32_t> ids_;
    std::unique_ptr<TexturePack> factory_;
};

struct SceneClip {
    foundation::Vector3 center{};
    float minimum=-1,maximum=-1;
};
static_assert(sizeof(SceneClip)==0x14);

// ShaderScene has many additional fields. Only the observed +70 grouping byte
// is represented here; this interface is not advertised as its native layout.
struct StreamingScene {
    bool secondRenderGroup=false;
};
class StreamingSceneHost {
public:
    virtual ~StreamingSceneHost()=default;
    virtual StreamingScene* CreateScene(foundation::ByteInput&,bool loadTextures,int mode)=0;
    virtual void DestroyScene(StreamingScene*)=0;
    virtual void BeginRender()=0; // 0064D138
    virtual void EndRender()=0; // 0064D7EC
    virtual void SetClip(StreamingScene&,const SceneClip&)=0; // 0066314C
    virtual void Render(StreamingScene&)=0; // 00661238
    virtual void RenderAdditionalPass(StreamingScene&)=0; // 00661F60
};

// Streamed scene owner: two parallel native Tab arrays, first empty-slot reuse,
// first matching ID removal and trailing-hole trim. Handles are NOT compacted.
class SceneRegistry {
public:
    explicit SceneRegistry(StreamingSceneHost&); // 006A625C
    ~SceneRegistry(); // 006A62E0
    SceneRegistry(const SceneRegistry&)=delete;
    SceneRegistry& operator=(const SceneRegistry&)=delete;
    std::int32_t Add(StreamingScene*,std::int32_t resourceId); // 006A6554
    void Load(foundation::ByteInput&,std::int32_t resourceId); // 006A64A4
    void Remove(std::int32_t resourceId); // 006A66E0; first match only
    void Render(); // 006A63D4, group 0 then group 1, stable slot order
    void RenderAdditionalPass(); // 006A6468
    void Clear(); // 006A62E0 logical cleanup, reverse destruction order
    void SetClip(const SceneClip& clip,bool enabled) {clip_=clip;clipEnabled_=enabled;}
    const SceneClip& Clip() const noexcept {return clip_;}
    bool ClipEnabled() const noexcept {return clipEnabled_;}
    const std::vector<StreamingScene*>& Scenes() const noexcept {return scenes_;}
    const std::vector<std::int32_t>& ResourceIds() const noexcept {return resourceIds_;}
private:
    StreamingSceneHost& host_;
    std::vector<StreamingScene*> scenes_;
    std::vector<std::int32_t> resourceIds_;
    SceneClip clip_;
    bool clipEnabled_=false;
};

} // namespace lrc::streaming
