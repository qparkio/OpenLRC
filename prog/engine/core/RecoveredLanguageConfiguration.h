#pragma once
#include "RecoveredLocalizationFiles.h"
#include "../recovery/foundation_ini.h"
#include <array>
#include <string>

namespace lrc::localization {
struct LanguagePaths {
    std::string interfacePrefix; // original 009A1B80, "%s\\ui\\"
    std::string stringsPrefix;   // original 009A1C40, "%s\\"
    std::uint16_t languageCode = 0; // 009A1D18, the first two input bytes
};
enum class LanguageDiagnostic { InvalidLanguageId, MissingText, MissingKeyboardDriver, MissingFont, MissingCodepage };
struct LanguageDiagnostics {
    void* context;
    void (*sourceContext)(void*,std::int32_t sourceLine);
    void (*fatal)(void*,LanguageDiagnostic,const char* language);
};
// The font loader consumes the selected section, not just the checked "font"
// string. The connected font recovery supplies these two native operations.
struct LanguageFontApi {
    void* context;
    void (*initialize)(void*,const foundation::IniReader&,const char* codepage); // 00696200
    void (*shutdown)(void*); // 00695F7C
};
struct LanguageConfiguration {
    Catalog& catalog;
    parsing::ParserContext& parser;
    CatalogFileIo files;
    CatalogSearchIo search;
    CatalogFileDiagnostics fileDiagnostics;
    foundation::IniFileReader& iniFiles;
    LanguagePaths& paths;
    CatalogLanguageModule& module;
    LanguageDiagnostics diagnostics;
    LanguageFontApi fonts;
};

const char* LanguageModuleName(); // 006DC778
const char* FontModuleName(); // 006DC954
void SelectLanguage(LanguageConfiguration&,const char* language); // 006DEB90
void InitializeLanguageFromGameConfig(LanguageConfiguration&); // 006DC780
void InitializeLanguageFontsFromGameConfig(LanguageConfiguration&); // 006DC95C
void ShutdownLanguageFonts(LanguageConfiguration&); // 006DCB64

struct KeyboardTextState { std::int32_t layout = 0; }; // original 009B85A8
std::uint32_t ScanKeyboardCharacter(KeyboardTextState&,std::uint32_t scanCode,
    const std::array<std::uint8_t,256>& held); // 007FD9CC
std::int32_t KeyboardTextLayout(const KeyboardTextState&); // 007FDA4C
}
