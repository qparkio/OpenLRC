enable_language(RC)

add_executable(Launcher WIN32
    LauncherApp.cpp
    SettingsDlg.cpp
    VideoDialog.cpp
    SoundDialog.cpp
    IniParser.cpp
    D3DEnumerator.cpp
    LauncherResources.cpp
    Launcher.rc
)
target_compile_definitions(Launcher PRIVATE
    UNICODE _UNICODE WIN32_LEAN_AND_MEAN NOMINMAX _CRT_SECURE_NO_WARNINGS)
target_link_libraries(Launcher PRIVATE comctl32 d3d9)
target_link_options(Launcher PRIVATE
    "/MANIFESTDEPENDENCY:type='win32' name='Microsoft.Windows.Common-Controls' version='6.0.0.0' processorArchitecture='x86' publicKeyToken='6595b64144ccf1df' language='*'")
