// Source-owned process entry and exception reports from005452a8..00545e10.
// The existing recovered Engine owners supply memory, modules, video and input.
#include "GameApplicationProcess.h"
#include "memory/MathCpuDispatch.h"
#include "ScriptSys/ScriptRuntime.h"
#include <cstdio>
#include <cstring>
#include <eh.h>
#include <stdexcept>

namespace lrc::game {
namespace {
GameProcessBootstrapServices* activeProcess;

void initializeProcessMath(std::uint32_t& classification) { //007cff4c/007cff74
    while (!classification) math::InitializeMathCpu(classification);
    if (!(classification & 0xffffff80u)) return; //00453994 is a RET
    __declspec(align(16)) unsigned char floatingState[512]{};
    std::uint32_t control;
    __asm {
        lea eax,floatingState
        fxsave [eax]
        stmxcsr control
    }
    control |= 0x8000u;
    __asm { ldmxcsr control }
    std::uint32_t mask;
    std::memcpy(&mask,floatingState+0x1c,4);
    if (mask) {
        __asm { stmxcsr control }
        control |= 0x40u;
        __asm { ldmxcsr control }
    }
}

void saveAccessibilitySettings(GameProcessBootstrapState state) {
    if (state.accessibilitySaved) return;
    state.savedFilterKeys[0] = 0x18;
    if (!::SystemParametersInfoA(0x32,0x18,state.savedFilterKeys.data(),0)) return;
    state.savedStickyKeys[0] = 8;
    if (!::SystemParametersInfoA(0x3a,8,state.savedStickyKeys.data(),0)) return;
    state.savedToggleKeys[0] = 8;
    if (!::SystemParametersInfoA(0x34,8,state.savedToggleKeys.data(),0)) return;
    state.accessibilitySaved = 1;
    // These sizes and action codes are the actual Win32 calls, including the
    // original six-word FilterKeys value. Do not substitute named SDK defaults.
    std::array<std::uint32_t,6> filter{0x18,0,0,0,0,0};
    std::array<std::uint32_t,2> sticky{8,0}, toggle{8,0};
    ::SystemParametersInfoA(0x33,0x18,filter.data(),0);
    ::SystemParametersInfoA(0x3b,8,sticky.data(),0);
    ::SystemParametersInfoA(0x35,8,toggle.data(),0);
}

const char* describeHardware(std::uint32_t code) {
    switch (code) {
    case 0xc0000005: return "access violation";
    case 0x80000002: return "misaligned data access";
    case 0xc000008c: return "out of bounds access";
    case 0xc000008e: return "floating point /0";
    case 0xc0000090: return "floating point error";
    case 0xc0000091: return "floating point overflow";
    case 0xc0000092: return "floating point stack over/underflow";
    case 0xc0000093: return "floating point underflow";
    case 0xc0000094: return "integer /0";
    case 0xc0000095: return "integer overflow";
    case 0xc0000096: return "priv instruction";
    case 0xc0000006: return "page is inaccessible";
    case 0xc000001d: return "illegal opcode";
    case 0xc0000025: return "attempt to continue after noncontinuable exception";
    case 0xc00000fd: return "stack overflow";
    case 0xc0000026: return "invalid disposition";
    case 0xc0000008: return "invalid handle";
    default: return nullptr;
    }
}

void stopModuleMask(GameProcessBootstrapServices& services, std::uint32_t mask) {
    auto& owner = services.foundation;
    owner.Modules().Shutdown(mask,owner.Clock(),owner.Lifecycle());
}

void stopGraphics(GameProcessBootstrapServices& services) {
    dagor_native::dx9::ShutdownVideoDriver(services.video);
    services.ReleaseInputClasses();
}

struct CapturedEmptyStack {
    NativeScoreString string;
    explicit CapturedEmptyStack(GameFoundationBridge& foundation)
        : string{0,0,nullptr,foundation.StringAllocator()} {
        if (!string.allocator) string.allocator = foundation.RequiredStringAllocator();
        //00453994, invoked by each stack-report branch, is exactly RET.
    }
    ~CapturedEmptyStack() {
        if (string.characters)
            string.allocator->methods->release(string.allocator,string.characters);
    }
    const char* text() const { return string.characters && string.count >= 1 ? string.characters : ""; }
};

[[noreturn]] void hardwareReport(GameProcessBootstrapServices& services,
    const GameHardwareException& exception, std::uint8_t keepGraphics) { //005459d9
    auto& owner = services.foundation;
    stopModuleMask(services,0x40);
    owner.Diagnostics().FlushLog();
    diagnostics::FlushAuxiliaryExceptionLog(owner.ThreadExceptions());
    char report[4096];
    char* end = report;
    end += std::sprintf(end,"Exception %X at %08X",exception.record.ExceptionCode,
        reinterpret_cast<std::uintptr_t>(exception.record.ExceptionAddress));
    if (const auto* description = describeHardware(exception.record.ExceptionCode))
        end += std::sprintf(end,": %s\n",description);
    else end += std::sprintf(end,"\n");
    if (exception.record.ExceptionCode == 0xc0000005)
        end += std::sprintf(end,"  attempt to %s memory at %08X\n",
            exception.record.ExceptionInformation[0] ? "write to" : "read",
            exception.record.ExceptionInformation[1]);
    const auto& c = exception.context;
    end += std::sprintf(end,"  CS:%8X IP:%8X SS:%8X SP:%8X flags:%08X\n",
        c.SegCs,c.Eip,c.SegSs,c.Esp,c.EFlags);
    end += std::sprintf(end,"  AX:%8X BX:%8X CX:%8X DX:%8X SI:%8X DI:%8X\n",
        c.Eax,c.Ebx,c.Ecx,c.Edx,c.Esi,c.Edi);
    end += std::sprintf(end,"  BP:%8X DS:%8X ES:%8X FS:%8X GS:%8X\n",
        c.Ebp,c.SegDs,c.SegEs,c.SegFs,c.SegGs);
    //702ff4/702ffc return these driver-owned literal arrays directly, even
    // when the current Driver3d object is null.
    const char* driver = dagor_native::dx9::GetDriverName(services.video.strings);
    const char* build = dagor_native::dx9::GetDriverBuildDescription(services.video.strings);
    const char* module = services.CurrentModuleName();
    const char* moduleVersion = services.CurrentModuleVersion();
    end += std::sprintf(end,
        "\nCore version: %s\n3D driver: %s\n  version: %s\n\nCurrent mod: %s\n  version: %s",
        "RC v1.0 Mar 29 2006 14:00:48",driver,build,module,moduleVersion);
    if (FILE* file = std::fopen("except","wt")) {
        std::fputs(report,file);
        std::fclose(file);
    }
    stopModuleMask(services,0x40);
    owner.Diagnostics().FlushLog();
    if (!keepGraphics) stopGraphics(services);
    stopModuleMask(services,4);
    if (!owner.DiagnosticState().hideDialog)
        ::MessageBoxA(nullptr,report,"Exception",0x10);
    ::ExitProcess(2);
}

[[noreturn]] void luaReport(GameProcessBootstrapServices& services,
    const LuaException& exception) { //0054588f
    auto& owner = services.foundation;
    owner.Diagnostics().FlushLog();
    CapturedEmptyStack stack(owner.Bridge());
    owner.Diagnostics().SetContext("../../prog/engine/core/wmain.cpp",0x1a4);
    const char* message = nullptr;
    if (exception.status == LUA_ERRRUN || exception.status == LUA_ERRSYNTAX)
        message = lua_tostring(exception.state,-1);
    const char* description = dagor::script::errorDescription(exception.status,message);
    owner.Diagnostics().FatalWithShutdown("Error in Lua state %X:\n%s\n\nStack:\n%s",
        exception.state,description,stack.text());
    ::ExitProcess(2);
}

[[noreturn]] void generalReport(GameProcessBootstrapServices& services,
    std::uint8_t keepGraphics) { //00545705
    auto& owner = services.foundation;
    stopModuleMask(services,0x40);
    owner.Diagnostics().FlushLog();
    CapturedEmptyStack stack(owner.Bridge());
    if (!keepGraphics) stopGraphics(services);
    owner.Diagnostics().FlushLog();
    stopModuleMask(services,4);
    if (!owner.DiagnosticState().hideDialog)
        ::MessageBoxA(nullptr,"Unhandled exception: abnormal program termination",
            "Unhandled Exception",0x10);
    ::ExitProcess(2);
}

[[noreturn]] void handlingReport(GameProcessBootstrapServices& services) { //00545d86
    auto& owner = services.foundation;
    owner.Diagnostics().FlushLog();
    stopModuleMask(services,4);
    if (!owner.DiagnosticState().hideDialog)
        ::MessageBoxA(nullptr,"Possibly exception during exception handling",
            "Unhandled Exception",0x10);
    ::ExitProcess(2);
}

std::int32_t callApplication(NativeLrcApplicationEntry entry, void* instance,
    void* previous, const char* commandLine, std::int32_t show, std::uint8_t inputMode) {
    const std::uint32_t mode = inputMode;
    std::int32_t result;
    //004380f8 does not normally return. If it does,5452a8 retains its actual
    // EAX rather than inventing a return value for the typed void entry.
    __asm {
        push mode
        push show
        push commandLine
        mov ecx,instance
        mov edx,previous
        call entry
        mov result,eax
    }
    return result;
}
}

void __cdecl TranslateGameHardwareException(unsigned int code, EXCEPTION_POINTERS* pointers) {
    const bool supported = code == 0x80000002u ||
        (code >= 0xc0000005u && code <= 0xc0000006u) || code == 0xc0000008u ||
        code == 0xc000001du || (code >= 0xc0000025u && code <= 0xc0000026u) ||
        (code >= 0xc000008cu && code <= 0xc000008eu) ||
        (code >= 0xc0000090u && code <= 0xc0000096u) || code == 0xc00000fdu;
    if (!supported) return;
    GameHardwareException exception;
    std::memcpy(&exception.record,pointers->ExceptionRecord,0x50);
    std::memcpy(&exception.context,pointers->ContextRecord,0x2cc);
    throw exception;
}

GameProcessBootstrapServices::~GameProcessBootstrapServices() { Deactivate(); }
void GameProcessBootstrapServices::Activate() {
    if (activeProcess && activeProcess != this)
        throw std::logic_error("Process bootstrap owner is already active");
    activeProcess = this;
}
void GameProcessBootstrapServices::Deactivate() noexcept {
    if (activeProcess == this) activeProcess = nullptr;
}
GameProcessBootstrapServices& GameProcessBootstrapServices::Required() {
    if (!activeProcess) throw std::logic_error("Process bootstrap owner is required");
    return *activeProcess;
}
void GameProcessBootstrapServices::ReleaseInputClasses() { //00703094
    if (inputClasses.keyboard) inputLifetime.ShutdownKeyboard(*inputClasses.keyboard);
    if (inputClasses.mouse) inputLifetime.ShutdownMouse(*inputClasses.mouse);
    if (state.thirdInputClass) state.thirdInputClass->methods->shutdown(state.thirdInputClass);
    inputClasses.keyboard = nullptr;
    inputClasses.mouse = nullptr;
    state.thirdInputClass = nullptr;
}
const char* GameProcessBootstrapServices::CurrentModuleName() const { //0068e7b0
    if (!state.loadedModule) return "not loaded";
    const auto procedure = ::GetProcAddress(static_cast<HMODULE>(state.loadedModule),"GetModName");
    return procedure ? reinterpret_cast<const char* (__cdecl*)()>(procedure)() : "unknown";
}
const char* GameProcessBootstrapServices::CurrentModuleVersion() const { //0068e7d8
    if (!state.loadedModule) return "not loaded";
    const auto procedure = ::GetProcAddress(static_cast<HMODULE>(state.loadedModule),"GetModVersion");
    return procedure ? reinterpret_cast<const char* (__cdecl*)()>(procedure)() : "unknown";
}
std::int32_t GameProcessBootstrapServices::Bootstrap(void* instance, void* previousInstance,
    char* commandLine, std::int32_t showCommand, NativeLrcApplicationEntry entry) { //005452a8
    initializeProcessMath(foundation.MathCpuClassification());
    std::uint8_t skipTranslator = 0;
    std::uint8_t keepGraphics = 0;
    std::uint8_t inputMode = 0;
    try {
        foundation.Diagnostics().SetLogFilename("debug");
        ::SetPriorityClass(::GetCurrentProcess(),0x100);
        for (std::int32_t index = 1; index < foundation.ArgumentCount(); ++index) {
            const char* argument = foundation.Arguments()[index];
            if ((*argument == '/' || *argument == '-') && !_strnicmp(argument+1,"addpath:",8))
                foundation.AddSearchPath(argument+9);
        }
        foundation.InitializeRuntimeTables(); //00702fdc, same core/math owners
        try {
            foundation.SavedArgumentCount() = foundation.ArgumentCount();
            foundation.SavedArguments() = const_cast<const char**>(foundation.Arguments());
            for (std::int32_t index = 1; index < foundation.ArgumentCount(); ++index) {
                const char* argument = foundation.Arguments()[index];
                if (*argument != '/' && *argument != '-') continue;
                ++argument;
                if (!_stricmp(argument,"noeh")) skipTranslator = 1;
                else if (!_stricmp(argument,"debug")) { skipTranslator = 1; inputMode = 1; }
            }
            if (!skipTranslator) _set_se_translator(&TranslateGameHardwareException);
            //004010c0 is RET0c; it neither initializes a service nor changes globals.
            saveAccessibilitySettings(state);
            ::DeleteFileA("fatalerr");
            ::DeleteFileA("except");
            ::DeleteFileA("except_thread");
            ::DeleteFileA("debug");
            if (FILE* file = std::fopen("running","wt")) std::fclose(file);
            for (std::int32_t index = 1; index < foundation.ArgumentCount(); ++index) {
                const char* original = foundation.Arguments()[index];
                if (*original == '+' ) continue;
                if (*original != '/' && *original != '-') { state.firstPositionalArgument = original; break; }
                const char* argument = original+1;
                if (!_stricmp(argument,"log")) foundation.Diagnostics().SetLogSetting(3);
                else if (!_stricmp(argument,"logwarn")) foundation.Diagnostics().SetLogSetting(2);
                else if (!_stricmp(argument,"logerr")) foundation.Diagnostics().SetLogSetting(1);
                else if (!_stricmp(argument,"nolog")) foundation.Diagnostics().SetLogSetting(0);
                else if (!_strnicmp(argument,"splash:",7)) state.splashFilename = original+8;
                else if (!_stricmp(argument,"quiet")) foundation.DiagnosticState().hideDialog = 1;
            }
            const auto result = callApplication(entry,instance,previousInstance,commandLine,showCommand,inputMode);
            ::DeleteFileA("running");
            return result;
        } catch (const GameHardwareException& exception) {
            hardwareReport(*this,exception,keepGraphics);
        } catch (const LuaException& exception) {
            if (skipTranslator) throw;
            luaReport(*this,exception);
        } catch (...) {
            if (skipTranslator) throw;
            generalReport(*this,keepGraphics);
        }
    } catch (...) {
        if (skipTranslator) throw;
        handlingReport(*this);
    }
}
void SetGameMouseBounds(std::int32_t minimumX,std::int32_t minimumY,
    std::int32_t maximumX,std::int32_t maximumY) {
    auto& process=GameProcessBootstrapServices::Required();
    auto* device=input::MouseClassDevice(*process.inputClasses.mouse,0);
    input::SetMouseLimits(device->mouse,minimumX,minimumY,maximumX,maximumY,
        input::DirectInputMousePositionDispatch(process.sharedMouse));
}

}
