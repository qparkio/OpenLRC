#include "SettingsDlg.h"
#include <cstdlib>
#include <filesystem>

namespace {

bool StartGame(const std::filesystem::path& directory) {
    const auto executable = directory / L"lada.exe";
    STARTUPINFOW startup{};
    startup.cb = sizeof(startup);
    PROCESS_INFORMATION process{};
    if (!CreateProcessW(executable.c_str(), nullptr, nullptr, nullptr, FALSE, 0,
                        nullptr, directory.c_str(), &startup, &process))
        return false;
    CloseHandle(process.hThread);
    CloseHandle(process.hProcess);
    return true;
}

HMODULE LoadDialogs() {
    for (int i = 1; i + 1 < __argc; ++i) {
        if (_wcsicmp(__wargv[i], L"-loc") != 0) continue;
        // A translation supplies data only. Never run its entry point.
        auto module = LoadLibraryExW(__wargv[i + 1], nullptr,
                                     LOAD_LIBRARY_AS_DATAFILE | LOAD_LIBRARY_AS_IMAGE_RESOURCE);
        if (!module) return nullptr;
        for (int id : {IDD_SETTINGS_DIALOG, IDD_VIDEO_DIALOG, IDD_SOUND_DIALOG}) {
            if (!FindResourceW(module, MAKEINTRESOURCEW(id), RT_DIALOG)) {
                FreeLibrary(module);
                return nullptr;
            }
        }
        return module;
    }
    return nullptr;
}

} // namespace

int WINAPI wWinMain(HINSTANCE instance, HINSTANCE, PWSTR, int) {
    wchar_t path[32768];
    const auto length = GetModuleFileNameW(nullptr, path, ARRAYSIZE(path));
    if (!length || length == ARRAYSIZE(path)) return 1;
    const auto directory = std::filesystem::path(path).parent_path();
    // Shortcuts and Explorer can give the launcher a different working directory.
    if (!SetCurrentDirectoryW(directory.c_str())) {
        MessageBoxW(nullptr, L"Не удалось открыть папку игры.", L"OpenLRC", MB_ICONERROR);
        return 1;
    }
    INITCOMMONCONTROLSEX init{sizeof(init), ICC_WIN95_CLASSES};
    if (!InitCommonControlsEx(&init)) return 1;
    const auto localization = LoadDialogs();
    const launcher::Resources resources{localization ? localization : instance};
    const auto result = launcher::SettingsDialog(resources).DoModal();
    if (localization) FreeLibrary(localization);
    if (result == IDCANCEL) return 0;
    if (result != IDOK) {
        MessageBoxW(nullptr, L"Не удалось открыть настройки игры.", L"OpenLRC", MB_ICONERROR);
        return 1;
    }
    if (StartGame(directory)) return 0;
    const auto error = GetLastError();
    const auto text = L"Не удалось запустить lada.exe. Проверьте, что файл лежит рядом с Launcher.exe.\n\nКод ошибки Windows — "
        + std::to_wstring(error);
    MessageBoxW(nullptr, text.c_str(), L"OpenLRC", MB_ICONERROR);
    return 1;
}
