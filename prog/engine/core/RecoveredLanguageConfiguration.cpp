#include "RecoveredLanguageConfiguration.h"
#include "../recovery/foundation.h"
#include <cstring>

namespace lrc::localization {
namespace {
void Report(LanguageConfiguration& configuration,std::int32_t line,
        LanguageDiagnostic kind,const char* language){
    auto& diagnostics=configuration.diagnostics;
    diagnostics.sourceContext(diagnostics.context,line);
    diagnostics.fatal(diagnostics.context,kind,language);
}
constexpr std::array<std::uint8_t,512> KeyboardCharacters{{
#include "RecoveredKeyboardCharacters.inc"
}};
}

const char* LanguageModuleName(){return "language";}
const char* FontModuleName(){return "font";}

void SelectLanguage(LanguageConfiguration& configuration,const char* language){
    if(!language)language="ru";
    const auto length=std::strlen(language);
    if(length!=2)Report(configuration,422,LanguageDiagnostic::InvalidLanguageId,nullptr);
    foundation::IniReader settings;
    settings.LoadFileAndSelect("ui/lang.cfg",language,configuration.iniFiles);
    const auto* text=settings.GetString("text","");
    if(!text)Report(configuration,427,LanguageDiagnostic::MissingText,language);
    if(!text)throw foundation::StreamError("native language null text after resumed diagnostic");
    // Original sprintf writes fixed globals. This semantic representation
    // covers their ordinary, non-overflowing string domain.
    configuration.paths.interfacePrefix=std::string(text)+"\\ui\\";
    configuration.paths.stringsPrefix=std::string(text)+"\\";
    if(length<2)throw foundation::StreamError("native language two-byte read beyond short id boundary");
    configuration.paths.languageCode=std::uint16_t(static_cast<unsigned char>(language[0]))|
        (std::uint16_t(static_cast<unsigned char>(language[1]))<<8);
    if(!settings.GetString("keybdrv","n/a"))
        Report(configuration,437,LanguageDiagnostic::MissingKeyboardDriver,language);
    // These are the original export identities, not callable host pointers.
    // The file path in keybdrv is checked but is not loaded by this body.
    configuration.module.firstExport=0x007FD9CC;
    configuration.module.secondExport=0x007FDA4C;
    InitializeCatalog(configuration.catalog,configuration.parser,configuration.files,
        configuration.search,configuration.fileDiagnostics,configuration.paths.stringsPrefix.c_str());
}

void InitializeLanguageFromGameConfig(LanguageConfiguration& configuration){
    foundation::IniReader game;
    game.LoadFileAndSelect("game.cfg","ui",configuration.iniFiles);
    SelectLanguage(configuration,game.GetString("lang",nullptr));
}

void InitializeLanguageFontsFromGameConfig(LanguageConfiguration& configuration){
    foundation::IniReader settings;
    settings.LoadFileAndSelect("game.cfg","ui",configuration.iniFiles);
    const auto* selected=settings.GetString("lang",nullptr);
    // The native temporary String must outlive reloading the same IniReader.
    // A missing pointer does not call Assign and therefore allocates nothing.
    foundation::StringBuffer language(*configuration.catalog.temporary);
    if(selected)language.Assign(selected);
    settings.LoadFileAndSelect("ui/lang.cfg",language.CStr(),configuration.iniFiles);
    if(!settings.GetString("font",nullptr))
        Report(configuration,502,LanguageDiagnostic::MissingFont,language.CStr());
    const auto* codepage=settings.GetString("codepage",nullptr);
    if(!codepage)Report(configuration,504,LanguageDiagnostic::MissingCodepage,language.CStr());
    configuration.fonts.initialize(configuration.fonts.context,settings,codepage);
}

void ShutdownLanguageFonts(LanguageConfiguration& configuration){
    configuration.fonts.shutdown(configuration.fonts.context);
}

std::uint32_t ScanKeyboardCharacter(KeyboardTextState& state,std::uint32_t scanCode,
        const std::array<std::uint8_t,256>& held){
    if(scanCode==0x2A||scanCode==0x36){
        if(held[0x2A]&&held[0x36])state.layout=state.layout==0?1:0;
        return 0;
    }
    if(scanCode==0xB5)return '/';
    if(state.layout<0||state.layout>1)
        throw foundation::StreamError("native keyboard character table outside known layout range");
    const auto shift=held[0x2A]||held[0x36];
    return KeyboardCharacters[std::uint32_t(state.layout)*256+(shift?128:0)+(scanCode&0x7F)];
}
std::int32_t KeyboardTextLayout(const KeyboardTextState& state){return state.layout;}
}
