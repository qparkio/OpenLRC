#pragma once
#include "foundation.h"
#include <cstdint>
#include <deque>
#include <memory>
#include <stdexcept>
#include <string>
#include <vector>

namespace lrc::resources {
using ResourceHandle = std::uintptr_t;
class ResourceError : public std::runtime_error { public: using std::runtime_error::runtime_error; };

// The synchronous file/IGenLoad boundary used by the GRP0 loader. The host
// supplies actual I/O; none of these methods may synthesize a successful read.
class ResourcePackInput : public foundation::ByteInput {
public:
    virtual std::int32_t Tell() const = 0;
    virtual void SeekTo(std::int32_t position) = 0;
    virtual void SeekRelative(std::int32_t delta) = 0;
    virtual std::int32_t BeginBlock() = 0;
    virtual void EndBlock() = 0;
};
class GameResourceHost {
public:
    virtual ~GameResourceHost() = default;
    // Missing/unopenable files return null, as df_open does in the executable.
    virtual std::unique_ptr<ResourcePackInput> OpenPack(const char* filename) = 0;
};
using ResourceSearchHandle = std::uintptr_t;
struct ResourceDirectoryEntry {
    std::string name;
    std::uint32_t attributes = 0;
};
class ResourceDirectoryHost {
public:
    virtual ~ResourceDirectoryHost() = default;
    virtual bool FindFirst(const char* pattern, std::uint32_t attributes,
        ResourceSearchHandle& search, ResourceDirectoryEntry& entry) = 0;
    virtual bool FindNext(ResourceSearchHandle, ResourceDirectoryEntry&) = 0;
    virtual void CloseSearch(ResourceSearchHandle) = 0;
};

// The original factory's slots 00..20, exposed as semantic methods.
// This is an owning-code interface, not an overlay of the executable's vtable.
// Factories are borrowed: registration does not transfer or destroy ownership.
class GameResourceFactory {
public:
    virtual ~GameResourceFactory()=default;
    virtual std::uint32_t ClassId()=0;
    virtual const char* ClassName()=0;
    virtual ResourceHandle Acquire(std::int32_t resourceId)=0;
    virtual void AddReference(ResourceHandle)=0; // +0C
    virtual void Release(ResourceHandle)=0;
    virtual void ReleaseId(std::int32_t resourceId)=0;
    virtual void FreeUnused()=0;
    virtual void ReadResourceData(std::int32_t canonicalId, ResourcePackInput&) = 0; // +1C
    virtual void CreateResource(std::int32_t resourceId, std::int32_t canonicalId,
        const std::int32_t* references, std::int32_t referenceCount) = 0; // +20
};
struct ResourceRecord {
    std::int32_t id, typeIndex, dataPackIndex;
};
struct ResourceTypeRecord {
    std::uint32_t classId;
    std::int32_t canonicalResourceId, classPackIndex;
};
static_assert(sizeof(ResourceRecord)==12);
static_assert(sizeof(ResourceTypeRecord)==12);

struct ResourcePack {
    std::string filename;
    std::int32_t classEntryCount = 0;
    // Native temporary Tab<int>: {resourceId, refCount, refIds...}. It is
    // retained through nested factory calls and discarded by the outer load.
    std::vector<std::int32_t> pendingResources;
    std::int32_t cursor = 0;
};

class GameResources {
public:
    GameResources() = default;
    explicit GameResources(GameResourceHost& host) : host_(&host) {}
    void RegisterFactory(GameResourceFactory*); // 006C022C
    // Empty/null names return -1; other names are INTERNED case insensitively,
    // including names that have no corresponding resource record yet.
    std::int32_t ResourceId(const char*); // 006C1D4C / 006C03D0
    std::string ResourceName(std::int32_t) const; // 006C107C / 006C03B4
    ResourceHandle Acquire(std::int32_t); // 006C03D8
    ResourceHandle Acquire(const char*, bool fatalOnMissingFactory); // 006C03BC
    void Release(ResourceHandle); // 006C05E0: broadcast, including zero
    void ReleaseId(std::int32_t); // 006C0620: first class-matching factory
    void FreeUnused(); // 006C06CC: registration order
    std::uint32_t ClassId(std::int32_t) const; // 006C0678
    std::uint32_t ClassId(const char*); // 006C37C0
    std::int32_t CanonicalId(std::int32_t) const; // 006C3BA4
    std::string CanonicalName(const char*) const; // 006C37E4: exact case lookup
    std::string ClassName(std::uint32_t); // 006C3414
    void AppendResourceNames(std::vector<std::string>&) const; // 006C3524
    void ScanPack(const char* filename); // 006C20F4
    void ScanDirectory(ResourceDirectoryHost&, const char* directory, bool recursive); // 006C1D6C
    void RegisterResource(std::int32_t id, std::uint32_t classId,
        std::int32_t canonicalId, std::int32_t packIndex); // 006C2980
    void EnsureLoaded(std::int32_t resourceId); // 006C070C
    void EnsureLoaded(const char* name); // 006C06FC
    bool ProcessPackResources(std::int32_t packIndex); // 006C0A6C
    void ReadPack(std::int32_t packIndex); // 006C11C4
    bool FatalOnMissingFactory() const noexcept {return fatalOnMissingFactory_;}
    const foundation::NameMap& Names() const noexcept {return names_;}
    const std::vector<GameResourceFactory*>& Factories() const noexcept {return factories_;}
    const std::vector<ResourceRecord>& Records() const noexcept {return records_;}
    const std::vector<ResourceTypeRecord>& Types() const noexcept {return types_;}
    const std::deque<ResourcePack>& Packs() const noexcept { return packs_; }
    const std::vector<std::int32_t>& LoadingQueue() const noexcept { return loadingQueue_; }
    bool IsLoading() const noexcept { return loading_; }
    // Direct catalog injection for hosts/tests that already have a catalog.
    // Records retain their order and duplicates; the first matching ID wins.
    void SetCatalog(std::vector<ResourceRecord>,std::vector<ResourceTypeRecord>);
private:
    const ResourceRecord* FindRecord(std::int32_t) const;
    GameResourceFactory* FindFactory(std::uint32_t);
    std::int32_t FindType(std::uint32_t, std::int32_t canonicalId) const;
    void LoadQueuedPack(std::int32_t packIndex);
    GameResourceHost* host_ = nullptr;
    foundation::NameMap names_;
    std::vector<GameResourceFactory*> factories_;
    std::vector<ResourceRecord> records_;
    std::vector<ResourceTypeRecord> types_;
    std::deque<ResourcePack> packs_;
    std::vector<std::int32_t> loadingQueue_;
    bool loading_ = false; // byte 009A17EC
    bool fatalOnMissingFactory_=true; // byte 0092D2A4 in the original image
};
}
