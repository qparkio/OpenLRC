#pragma once
#include "../recovery/foundation.h"
#include <array>
#include <cstddef>
#include <cstdint>
#include <memory>
#include <string>
#include <vector>

namespace dagor::script {

// A PE32 address is kept separate from a host pointer. This permits an actual
// Win32 executable allocator, or an address-space adapter, without truncating
// pointers in a 64-bit host. storage/address denote the SAME first byte.
struct NativeModuleMemory {
    unsigned char* storage=nullptr;
    std::uint32_t address=0;
    std::uint32_t size=0;
};
class NativeModuleInput:public lrc::foundation::ByteInput {
public:
    virtual std::int32_t tell() const=0;       // native stream +0C
    virtual void seekTo(std::int32_t)=0;      // native stream +10
    virtual std::int32_t length() const=0;    // physical-file size boundary
    virtual bool opened() const=0;           // native file stream +14 != 0
};
class NativeModuleError:public std::runtime_error {
public:
    explicit NativeModuleError(const char* text):std::runtime_error(text) {}
};

// The loader has exactly seven CORE imports in this order. "engine" is the
// ADDRESS OF the interface pointer (native 00932C0C), not the interface itself.
struct NativeModuleCore {
    std::uint32_t free=0,freeAnywhere=0,allocate=0,size=0,reallocate=0,debug=0,engine=0;
    std::uint32_t find(const char* name) const;
};
struct NativeModuleHost {
    virtual ~NativeModuleHost()=default;
    virtual NativeModuleMemory allocateImage(std::uint32_t bytes)=0;
    virtual void freeImage(NativeModuleMemory)=0;
    // The production host must supply a real execution boundary. No successful
    // entry call is fabricated by the loader. The calling convention is cdecl.
    virtual std::uint32_t call(std::uint32_t procedure,const std::uint32_t* arguments,
                               std::size_t count)=0;
    virtual std::unique_ptr<NativeModuleInput> openDependency(const char* name)=0;
};

class NativeModuleImage {
public:
    ~NativeModuleImage();
    NativeModuleImage(const NativeModuleImage&)=delete;
    NativeModuleImage& operator=(const NativeModuleImage&)=delete;
    std::uint32_t firstSectionAddress() const noexcept { return firstSectionAddress_; }
    std::uint32_t firstSectionRva() const noexcept { return firstSectionRva_; }
    std::uint32_t mappedSize() const noexcept { return mappedSize_; }
    std::uint32_t addressOf(std::uint32_t rva) const noexcept;
    const unsigned char* bytes() const noexcept { return memory_.storage+alignment_; }
    unsigned char* bytes() noexcept { return memory_.storage+alignment_; }
    std::uint32_t entryPoint() const noexcept { return entryPoint_; }
    std::uint32_t exportsRva() const noexcept { return exportsRva_; }
    std::uint32_t importsRva() const noexcept { return importsRva_; }
    const std::string& name() const noexcept { return name_; }
    std::int32_t references() const noexcept;
    std::uint32_t findExport(const char* name) const; // 00585CD8 export walk
    std::uint32_t findOrdinal(std::uint32_t ordinal) const; // 005858AC..005858E9
private:
    friend class NativeModuleRegistry;
    NativeModuleImage(NativeModuleHost&,NativeModuleMemory,std::uint32_t firstRva,
                      std::uint32_t bytes,std::uint32_t exports,std::uint32_t imports,
                      std::uint32_t entryRva);
    unsigned char* at(std::uint32_t rva,std::size_t count);
    const unsigned char* at(std::uint32_t rva,std::size_t count) const;
    std::uint32_t read32(std::uint32_t rva) const;
    std::uint16_t read16(std::uint32_t rva) const;
    const char* string(std::uint32_t rva) const;
    void write32(std::uint32_t rva,std::uint32_t value);
    NativeModuleHost& host_;
    NativeModuleMemory memory_;
    std::uint32_t alignment_,firstSectionAddress_,firstSectionRva_,mappedSize_;
    std::uint32_t exportsRva_,importsRva_,entryPoint_;
    std::uint32_t references_=0;
    std::string name_;
};

// The native descriptor is 44 bytes, and its table contains x86 pointers.
// These owning host objects preserve the loader's graph and callback order;
// their C++ layout and descriptor/String/table allocation are not an ABI claim.
class NativeModuleRegistry {
public:
    NativeModuleRegistry(NativeModuleHost& host,NativeModuleCore core):host_(host),core_(core) {}
    // 00585298. Position is the beginning of an embedded PE image. The original
    // validates MZ/e_lfanew/section count, then maps sections, imports and fixups.
    std::unique_ptr<NativeModuleImage> readImage(NativeModuleInput&,std::uint32_t length);
    // 00585034. A -1 length consumes a leading signed 32-bit length word.
    // Existing names gain a reference without reading the supplied stream.
    int load(const char* name,NativeModuleInput&,std::int32_t length);
    // 00584BC4 entry-export decision after the outer path/stream preparation.
    int activate(const char* name,NativeModuleInput&,std::int32_t length);
    bool unload(int index);                       // 00585BB8
    bool unloadIfPresent(int index);              // 00584E2C: means "was called"
    std::uint32_t findExport(int index,const char* name) const; // 00585CD8
    const NativeModuleImage* image(int index) const;
    std::size_t count() const noexcept { return modules_.size(); }
private:
    NativeModuleImage* checkedImage(int index) const;
    int find(const char* name) const;
    bool bindImports(NativeModuleImage&);
    bool bindImportTable(NativeModuleImage&,std::uint32_t lookup,std::uint32_t addresses,
                         const NativeModuleImage* dependency,bool core);
    void notify(NativeModuleImage&,int index,std::uint32_t reason);
    NativeModuleHost& host_;
    NativeModuleCore core_;
    std::vector<std::unique_ptr<NativeModuleImage>> modules_;
};
} // namespace dagor::script
