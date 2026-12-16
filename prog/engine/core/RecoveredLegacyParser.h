#pragma once
#include "../recovery/foundation_containers.h"
#include "../recovery/foundation_string_format.h"
#include <cstddef>
#include <cstdint>

namespace lrc::parsing {
using foundation::ContainerAllocator;
using foundation::RawStorage;

// Original Parser/TSParser state, including the three values intentionally
// untouched by the constructor. nativeType records the original vtable VA;
// it is evidence, not a vtable callable by the host C++ implementation.
struct ParserRecord {
    std::uint32_t nativeType;
    RawStorage input;
    ContainerAllocator* inputAllocator;
    RawStorage token;
    ContainerAllocator* tokenAllocator;
    std::int32_t position, savedPosition, tokenType, tokenDetail, integer;
    float real;
    RawStorage filenames;
    ContainerAllocator* filenameAllocator;
};
static_assert(sizeof(ParserRecord)==76 && offsetof(ParserRecord,position)==0x24);
static_assert(offsetof(ParserRecord,filenames)==0x3C);

enum class Diagnostic { OutOfMemory, UnclosedQuote, FormattedError };
struct ParserContext {
    ContainerAllocator* temporary; // current native 009B6A34
    ContainerAllocator* main;      // current native 009B6A28
    void* context;
    ContainerAllocator& (*defaultTemporary)(void*); // 007A7E50
    void (*diagnosticContext)(void*,const char* source,std::int32_t line);
    void (*fatal)(void*,Diagnostic,const char* className);
    foundation::FormatWorkspace* format = nullptr;
    void (*globalRelease)(void*,void* object) = nullptr; // canonical 007A792C boundary
};
struct ParserDialect {
    bool (*whitespace)(std::uint32_t);
    std::int32_t (*metadataLength)(const unsigned char*);
    std::int32_t (*commentLength)(const unsigned char*,const ParserDialect&);
    std::int32_t (*symbol)(const unsigned char*,std::int32_t& length);
    std::int32_t (*literal)(ParserRecord&,ParserContext&,const ParserDialect&,
        const unsigned char*,std::int32_t& length,std::int32_t& detail);
    std::int32_t (*identifier)(ParserRecord&,ParserContext&,const ParserDialect&,
        const unsigned char*,std::int32_t& length,std::int32_t& detail);
    std::int32_t (*classifyName)(const char*,std::int32_t& detail);
    const char* (*className)();
    void (*error)(ParserRecord&,ParserContext&,const ParserDialect&,const char* message);
    void (*reportText)(ParserContext&,const char* message);
};
// Native abstract virtual slots are explicit typed dispatch. This is not an
// invented native ABI. The recovered TS dialect supplies all lexical slots.
const ParserDialect& TranslatedStringDialect();
const char* ParserClassName(); // 00755AF8
const char* TranslatedStringClassName(); // 006DC768
std::int32_t ClassifyTranslatedStringName(const char*,std::int32_t&); // 006DC770
std::int32_t RejectUnclassifiedName(const char*,std::int32_t&); // 00756C74

void ConstructParser(ParserRecord&,ParserContext&); // 00754D3C
void DestroyParser(ParserRecord&,ParserContext&); // 00754F84; does not clear released records
void DeleteParser(ParserRecord&,ParserContext&,std::uint32_t flags); // 00754C34
void DeleteTranslatedStringParser(ParserRecord&,ParserContext&,std::uint32_t flags); // 006DC624
void ReportNoMemory(ParserRecord&,ParserContext&,const ParserDialect&); // 00754F58
std::int32_t NextToken(ParserRecord&,ParserContext&,const ParserDialect&); // 00755080
bool SkipSpaceAndComments(ParserRecord&,const ParserDialect&); // 007553D0
void Backtrack(ParserRecord&); // 00755460

bool InsertMemory(ParserRecord&,ParserContext&,const ParserDialect&,
    const void* source,std::int32_t bytes,const char* filename); // 00755470
struct ParserFileInput {
    void* context;
    std::int32_t (*size)(void*,void* handle); // 0079D02C boundary
    std::int32_t (*read)(void*,void* handle,void* destination,std::int32_t bytes); // 0079CF68
};
bool InsertFile(ParserRecord&,ParserContext&,const ParserDialect&,
    ParserFileInput,void* handle,const char* filename); // 00755708
std::int32_t CopySourceRange(const ParserRecord&,const ParserDialect&,
    std::int32_t start,std::int32_t end,void* destination); // 00755A1C; no terminator
bool IsWhitespace(std::uint32_t); // 00755AA4; only the low byte is examined
std::int32_t MetadataLength(const unsigned char*); // 00755AD4
std::int32_t SourceLine(const ParserRecord&,std::int32_t offset); // 00755B00
std::int32_t SourceFileIndex(const ParserRecord&,std::int32_t offset); // 00755BBC
std::int32_t CommentLength(const unsigned char*,const ParserDialect&); // 00755C5C
std::int32_t BracketSymbol(const unsigned char*,std::int32_t& length); // 00755D84
std::int32_t ReadLiteral(ParserRecord&,ParserContext&,const ParserDialect&,
    const unsigned char*,std::int32_t& length,std::int32_t& detail); // 00755E1C
std::int32_t ReadIdentifier(ParserRecord&,ParserContext&,const ParserDialect&,
    const unsigned char*,std::int32_t& length,std::int32_t& detail); // 00756A2C
void ReportError(ParserRecord&,ParserContext&,const ParserDialect&,const char* message); // 00756C7C
float ReadReal(ParserRecord&,ParserContext&,const ParserDialect&); // 00756EA4
std::int32_t ReadInteger(ParserRecord&,ParserContext&,const ParserDialect&); // 00756EC4
void SkipCurlyBlock(ParserRecord&,ParserContext&,const ParserDialect&); // 00756EF8
void ReportErrorText(ParserContext&,const char* message); // 00756F5C
}
