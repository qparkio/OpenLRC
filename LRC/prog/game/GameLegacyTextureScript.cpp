#include "GameLegacyTextureScript.h"
#include "GameVehicleNativeException.h"
#include "integration/GameDataBlockFiles.h"
#include "recovery/foundation_file_streams.h"
#include "recovery/foundation_legacy_numeric.h"
#include <cstdarg>
#include <cstdlib>
#include <cstring>
#include <typeinfo>

//The original RTTI name is .?AUStopParser@TexAnimParser@@. This empty, one-byte
//marker is the only exception object thrown by the native texture interpreter.
struct TexAnimParser { struct StopParser {}; };
static_assert(sizeof(TexAnimParser::StopParser) == 1);

namespace {
using namespace lrc;
using namespace lrc::game;
struct NativeScriptCatchHandler32 {
    std::uint32_t adjectives;
    const std::type_info* type;
    std::int32_t displacement;
    void (__cdecl* handler)();
};
struct NativeScriptTryBlock32 {
    std::int32_t low, high, catchHigh, handlerCount;
    const NativeScriptCatchHandler32* handlers;
};
struct NativeScriptCatchableType32 {
    std::uint32_t properties;
    const std::type_info* type;
    std::int32_t memberDisplacement, virtualBaseDisplacement, virtualDisplacement;
    std::int32_t size;
    void (__cdecl* copy)();
};
struct NativeScriptCatchableTypeArray32 {
    std::int32_t count;
    const NativeScriptCatchableType32* type;
};
struct NativeScriptThrowInfo32 {
    std::uint32_t attributes;
    void (__cdecl* destroy)();
    void (__cdecl* forward)();
    const NativeScriptCatchableTypeArray32* types;
};
struct NativeScriptLexerState {
    std::int32_t characterClass;
    std::uint32_t next;
    const std::uint8_t* transitions;
    std::uint32_t action;
};
struct NativeScriptFormatOutput;
struct NativeScriptFormatMethods {
    std::int32_t (__thiscall* write)(NativeScriptFormatOutput*, const char*, std::int32_t);
    std::int32_t (__thiscall* repeat)(NativeScriptFormatOutput*, std::uint8_t, std::int32_t);
};
struct NativeScriptFormatOutput {
    const NativeScriptFormatMethods* methods;
    NativeScoreString* text;
    std::int32_t start, position, inserted;
};
static_assert(sizeof(NativeScriptCatchHandler32) == 0x10);
static_assert(sizeof(NativeScriptTryBlock32) == 0x14);
static_assert(sizeof(NativeScriptCatchableType32) == 0x1c);
static_assert(sizeof(NativeScriptThrowInfo32) == 0x10);
static_assert(sizeof(NativeScriptLexerState) == 0x10);
static_assert(sizeof(NativeScriptFormatOutput) == 0x14);
static_assert(offsetof(NativeScriptFormatOutput, inserted) == 0x10);

extern const NativeLegacyParserBaseMethods scriptBaseMethods;
extern const NativeLegacyBParserMethods scriptBMethods, scriptTextureMethods;
extern const NativeLegacyParserInputMethods scriptInputMethods;
extern const NativeScriptFormatMethods scriptFormatMethods;
const NativeScriptCatchableType32 scriptStopCatchable = {
    0, &typeid(TexAnimParser::StopParser), 0, -1, 0, 1, nullptr};
const NativeScriptCatchableTypeArray32 scriptStopTypes = {1, &scriptStopCatchable};
const NativeScriptThrowInfo32 scriptStopThrowInfo = {0, nullptr, nullptr, &scriptStopTypes};

#include "GameLegacyTextureScriptConstants.inc"
#include "GameLegacyTextureScriptDeclarations.inc"

__declspec(naked) void __cdecl scriptCatchThunk00711c20() {
    __asm JMP dword ptr [scriptCatchEntry00711c20]
}
__declspec(naked) void __cdecl scriptCatchThunk00710a58() {
    __asm JMP dword ptr [scriptCatchEntry00710a58]
}

//Use the linked compiler's C++ throw boundary for the original empty marker.
//The source ownership maps retain the exact native try ranges and catch code.
//The native object byte has no field, destructor or reader in either handler.
__declspec(noreturn) void __stdcall scriptThrowStop(void*, const NativeScriptThrowInfo32*) {
    throw TexAnimParser::StopParser{};
}
void __fastcall scriptLoadingSource(const char* path, std::int32_t line) {
    resources::SetResourceLoadingSource(
        GameLegacyMaterialTextureServices::Required().dtx.textures.loading, path, line);
}
void __fastcall scriptDiagnosticContext(const char* path, std::int32_t line) {
    GameLegacyMaterialTextureServices::Required().foundation.Diagnostics().SetContext(path, line);
}
void __cdecl scriptDiagnosticFatal(const char* format, ...) {
    va_list arguments;
    va_start(arguments, format);
    try {
        GameLegacyMaterialTextureServices::Required().foundation.Diagnostics().VFatal(1, format,
            reinterpret_cast<const unsigned char*>(arguments));
    } catch (...) { va_end(arguments); throw; }
    va_end(arguments);
}
void* __cdecl scriptCopyBytes(void* destination, const void* source, std::uint32_t count) {
    return std::memmove(destination, source, count);
}
void* __cdecl scriptSetBytes(void* destination, std::int32_t value, std::uint32_t count) {
    return std::memset(destination, value, count);
}
std::uint32_t __cdecl scriptLength(const char* text) {
    return static_cast<std::uint32_t>(std::strlen(text));
}
std::int32_t __cdecl scriptCompareInsensitive(const char* left, const char* right) {
    return _stricmp(left, right);
}
double __cdecl scriptParseDouble(const char* text, char**) {
    //Both native callers push end=null. The existing Engine scalar conversion
    //retains the linked CRT's decimal rounding, before BParser stores float32.
    return foundation::detail::LegacyScalarDouble(text);
}
std::int32_t __cdecl scriptParseInteger(const char* text, char** end, std::int32_t radix) {
    //Native callers pass end=null, radix10 or16. Win32 CRT long remains32 bits.
    static_assert(sizeof(long) == 4);
    return static_cast<std::int32_t>(std::strtol(text, end, radix));
}
void __fastcall scriptReleaseMemory(void* pointer) { lrc_score_host::releaseAnyMemory(pointer); }
void __fastcall scriptRawTableRelease(const NativeScoreString* table) {
    if (table->characters)
        table->allocator->methods->release(table->allocator, table->characters);
    //00402470/0044301c deliberately do not clear the four table words.
}
NativeScoreAllocator* __fastcall scriptDefaultAllocator() {
    return GameLegacyMaterialTextureServices::Required().foundation.RequiredDefaultAllocator();
}
NativeScoreAllocator* __fastcall scriptScoreAllocator() {
    return GameLegacyMaterialTextureServices::Required().foundation.RequiredScoreAllocator();
}
NativeScoreAllocator* __fastcall scriptStringAllocator() {
    return GameLegacyMaterialTextureServices::Required().foundation.RequiredStringAllocator();
}
void __fastcall scriptDestroyAnimation(NativeLegacyTextureAnimation* animation, void*,
    std::uint32_t flags) {
    DestroyLegacyTextureAnimation(animation, flags);
}
std::int32_t __fastcall scriptInsertArray(void** entries, std::int32_t* capacity,
    std::int32_t* count, NativeScoreAllocator* allocator, std::int32_t at, std::int32_t added,
    std::int32_t stride, const void* source, std::int32_t growth) {
    return lrc_score_host::insertArray(entries, capacity, count, allocator, at, added, stride, source, growth);
}
std::int32_t __fastcall scriptFormatTo(NativeScriptFormatOutput* out, const char* format,
    const unsigned char* arguments) {
    const foundation::FormatSink sink{out,
        [](void* context, const char* text, std::int32_t count) {
            auto* writer = static_cast<NativeScriptFormatOutput*>(context);
            return writer->methods->write(writer, text, count);
        },
        [](void* context, unsigned char value, std::int32_t count) {
            auto* writer = static_cast<NativeScriptFormatOutput*>(context);
            return writer->methods->repeat(writer, value, count);
        }};
    return foundation::FormatTo(sink, format, {arguments},
        GameLegacyMaterialTextureServices::Required().foundation.FormatWorkspace());
}
NativeScoreFile* __fastcall scriptFileOpen(const char* path, std::int32_t flags) {
    return reinterpret_cast<NativeScoreFile*>(
        GameLegacyMaterialTextureServices::Required().foundation.Files().Open(path, flags));
}
std::int32_t __fastcall scriptFileClose(NativeScoreFile* file) {
    return GameLegacyMaterialTextureServices::Required().foundation.Files().Close(
        reinterpret_cast<foundation::FileHandle*>(file)) ? 1 : 0;
}
std::int32_t __fastcall scriptFileRead(NativeScoreFile* file, void* destination, std::int32_t count) {
    return foundation::ReadFile(*reinterpret_cast<foundation::FileHandle*>(file), destination, count);
}
std::int32_t __fastcall scriptFileSize(NativeScoreFile* file) {
    return GameLegacyMaterialTextureServices::Required().foundation.Files().GetSize(
        *reinterpret_cast<foundation::FileHandle*>(file));
}
std::uint8_t __fastcall scriptFileExists(const char* path, std::int32_t flags) {
    return GameLegacyMaterialTextureServices::Required().foundation.Files().Exists(path, flags);
}
const char* __fastcall scriptFileExtension(const char* path) { return GameFileExtension(path); }

#include "GameLegacyTextureScriptUnwindActions.inc"
}

#include "GameLegacyTextureScriptUnwindInfo.inc"

namespace {
#include "GameLegacyTextureScriptBodies.inc"
#include "GameLegacyTextureScriptTables.inc"

__declspec(naked) NativeLegacyTextureAnimation* __fastcall scriptLoadAnimation(const char*,
    NativeLegacyTextureFactory*, std::uint8_t) {
    __asm JMP scriptNative00710194
}
}

namespace lrc::game {
void BindLegacyTextureScriptState(GameLegacyMaterialTextureServices& services) noexcept {
    scriptGlobal0092d178 = &services.video.anisotropy;
    scriptGlobal009a11ec = &services.video.textureQuality.Storage().count;
    scriptGlobal009a11f0 = &services.video.textureQuality.Storage().data;
    scriptGlobal009b24c0 = &services.state.factoryField04;
    scriptGlobal009b24c4 = &services.state.factoryField08;
    scriptGlobal009b2f4c = &services.state.parserAllocator;
    scriptGlobal009b6a28 = &lrc_score_host::defaultAllocator;
    scriptGlobal009b6a30 = &lrc_score_host::scoreAllocator;
    scriptGlobal009b6a34 = &lrc_score_host::stringAllocator;
    scriptDdsMethods = &LegacyDdsTextureFactoryMethods();
}
const NativeLegacyParserBaseMethods& LegacyParserBaseMethods() noexcept { return scriptBaseMethods; }
const NativeLegacyBParserMethods& LegacyBParserMethods() noexcept { return scriptBMethods; }
const NativeLegacyBParserMethods& LegacyTextureScriptParserMethods() noexcept { return scriptTextureMethods; }
const NativeLegacyParserInputMethods& LegacyParserInputMethods() noexcept { return scriptInputMethods; }
__declspec(naked) NativeLegacyBParser* __fastcall ConstructLegacyBParser(NativeLegacyBParser*, void*,
    NativeLegacyParserInput*) {
    __asm JMP scriptNative0071d388
}
__declspec(naked) NativeLegacyParserInput* __fastcall ConstructLegacyParserInput(NativeLegacyParserInput*,
    void*, NativeLegacyParser*) {
    __asm JMP scriptNative0071c008
}
__declspec(naked) NativeLegacyTextureScriptParser* __fastcall ConstructLegacyTextureScriptParser(
    NativeLegacyTextureScriptParser*) {
    __asm JMP scriptNative00711754
}
__declspec(naked) void __fastcall DestroyLegacyTextureScriptParserMembers(NativeLegacyTextureScriptParser*) {
    __asm JMP scriptNative00711a8c
}
NativeLegacyTextureAnimation* LoadLegacyTextureAnimation(const char* path,
    NativeLegacyTextureFactory* factory, std::uint8_t required) {
    (void)GameLegacyMaterialTextureServices::Required();
    return scriptLoadAnimation(path, factory, required);
}
}
#include "GameLegacyTextureScript.lifted_thunks.inc"
