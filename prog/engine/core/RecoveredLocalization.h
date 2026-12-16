#pragma once
#include "../recovery/foundation_containers.h"
#include "../recovery/foundation_string_format.h"
#include <cstdint>

namespace lrc::localization {
using foundation::ContainerAllocator;
using foundation::RawStorage;
using foundation::StringBuffer;
using StringId = std::int32_t;

struct StringToken { StringId id; };
struct StringLocation { std::int32_t file, index; };
struct DirectoryEntry { char* name; StringId id; };
struct Directory {
    char* name;
    Directory* parent;
    RawStorage children;
    ContainerAllocator* childAllocator;
    RawStorage entries;
    ContainerAllocator* entryAllocator;
};
struct StringFile {
    char* filename;
    std::int32_t references, declaredStrings;
    RawStorage strings;
    ContainerAllocator* stringAllocator;
};
static_assert(sizeof(StringToken)==4 && sizeof(StringLocation)==8 && sizeof(DirectoryEntry)==8);
static_assert(sizeof(Directory)==40 && sizeof(StringFile)==28);

enum class Diagnostic { MissingScope, BadStringId, DirectoryNameAllocation, EntryNameAllocation };
struct Catalog;
struct CatalogCallbacks {
    void* context;
    // 006DDEAC is recovered with the parser/file-loading group. The catalog
    // re-reads the location after this callback, as the original does.
    void (*loadFile)(void*,Catalog&,std::int32_t file);
    void (*setDiagnosticContext)(void*,std::int32_t sourceLine);
    void (*fatal)(void*,Diagnostic,const char* argument,const char* currentScope);
};
// Native globals are represented explicitly. Permanent and temporary select
// current global009B6A2C/34; array allocators are separately captured pointers.
// This non-owning state has no invented native destructor or C++ vtable.
struct Catalog {
    Directory* root = nullptr;                 // 009A1CE4
    Directory* current = nullptr;              // 009A1CE8
    RawStorage files;                          // 009A1CEC
    ContainerAllocator* fileAllocator = nullptr;
    RawStorage locations;                      // 009A1CFC
    ContainerAllocator* locationAllocator = nullptr;
    ContainerAllocator* permanent = nullptr;
    ContainerAllocator* temporary = nullptr;
    foundation::FormatWorkspace* format = nullptr;
    CatalogCallbacks callbacks{};
};

Directory* FindDirectory(Directory&,const char* relativePath); // 006DCFF4
void PrependDirectoryPath(Directory&,StringBuffer& initializedText); // 006DD0FC
void SelectScope(Catalog&,const char* path,bool reportMissing); // 006DCB6C
StringToken* Acquire(Catalog&,StringToken&,char* writablePath,bool createMissing); // 006DD1D4
StringId AddTemporaryString(Catalog&,Directory&,char* writablePath,const char* fullName); // 006DD838
bool AddEntry(Catalog&,Directory&,const char* name,std::int32_t file,std::int32_t index); // 006DE5B0
void AddReference(Catalog&,StringId); // 006DDE48
void Release(Catalog&,StringId); // 006DD184
const char* Text(Catalog&,const StringToken&); // 006DE4BC

enum class ExitOperation { ReleaseFileArray, ReleaseLocationArray };
struct CatalogStartup {
    void* context;
    ContainerAllocator& (*defaultAllocator)(void*);
    void (*registerExit)(void*,ExitOperation);
    void* firstModule;
    void* secondModule;
};
void InitializeArrays(Catalog&,CatalogStartup&); // 006DE520
void ReleaseFileArrayAtExit(Catalog&); // 006DE580
void ReleaseLocationArrayAtExit(Catalog&); // 006DE598

// Shared implementation of inlined native TSdir construction. Its separate
// function is a readable composition helper, not an additional address claim.
Directory* AllocateDirectory(Catalog&,const char* name,Directory* parent);
}
