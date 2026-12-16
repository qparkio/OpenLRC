#pragma once
#include "RecoveredLocalization.h"
#include "RecoveredLegacyParser.h"
#include "../recovery/foundation_vfs.h"

namespace lrc::localization {
// File endpoints preserve native handle/size/read ordering. A composition
// adapter to the recovered FileSystemRegistry is in RecoveredLocalizationVfs.h.
struct CatalogFileIo {
    void* context;
    void* (*open)(void*,const char*,std::uint32_t flags); // 0079CB54
    void (*close)(void*,void*); // 0079CF40
    parsing::ParserFileInput input;
};
enum class FileDiagnostic { OpenFailed, ParserAllocation, ReadFailed, FilenameAllocation, StringAllocation };
struct CatalogFileDiagnostics {
    void* context;
    void (*sourceContext)(void*,std::int32_t line);
    void (*fatal)(void*,FileDiagnostic,const char* filename);
};
struct CatalogSearchIo {
    void* context;
    bool (*first)(void*,const char*,std::uint32_t,foundation::FileSearch&);
    bool (*next)(void*,foundation::FileSearch&);
    void (*close)(void*,foundation::FileSearch&);
};
// The optional language DLL exports are opaque here. Shutdown clears them
// only when it releases the module, exactly as the original globals do.
struct CatalogLanguageModule {
    void* handle = nullptr;             // 009A1D0C
    std::uintptr_t firstExport = 0;     // 009A1D1C
    std::uintptr_t secondExport = 0;    // 009A1D20
};
struct CatalogModuleApi {
    void* context;
    void (*freeLibrary)(void*,void*);
};

void ParseCatalogNames(Catalog&,parsing::ParserRecord&,parsing::ParserContext&,
    std::int32_t file); // 006DE7AC
void ParseCatalogText(Catalog&,parsing::ParserRecord&,parsing::ParserContext&,
    StringFile&,CatalogFileDiagnostics); // 006DE058
void RegisterStringFile(Catalog&,parsing::ParserContext&,CatalogFileIo,
    CatalogFileDiagnostics,const char* filename); // 006DEF00
void ReloadStringFile(Catalog&,parsing::ParserContext&,CatalogFileIo,
    CatalogFileDiagnostics,std::int32_t file); // 006DDEAC

void DeleteDirectory(Catalog&,parsing::ParserContext&,Directory&,
    std::uint32_t flags); // 006DC51C
void InitializeCatalog(Catalog&,parsing::ParserContext&,CatalogFileIo,
    CatalogSearchIo,CatalogFileDiagnostics,const char* directoryPrefix); // 006DED04
void ShutdownCatalog(Catalog&,parsing::ParserContext&,
    CatalogLanguageModule&,CatalogModuleApi); // 006DC7FC
void ShutdownCatalogModule(Catalog&,parsing::ParserContext&,
    CatalogLanguageModule&,CatalogModuleApi); // 006DC7F4
}
