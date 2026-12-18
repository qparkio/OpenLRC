option(OPENLRC_CLASSIC_LAUNCHER "Use the classic Win32 launcher instead of WPF" OFF)
if(OPENLRC_CLASSIC_LAUNCHER)
    include("${CMAKE_CURRENT_SOURCE_DIR}/Classic.cmake")
    return()
endif()

find_program(LAUNCHER_POWERSHELL NAMES powershell.exe REQUIRED)
set(launcher_sources
    OpenLRCLauncher.cs Settings.cs RainScene.cs Launcher.xaml build_launcher.ps1
    Artwork/Moscow.png Artwork/logo.png Artwork/OpenLRC.ico
    Fonts/Exo2-SemiBold.ttf Fonts/Oxanium-SemiBold.ttf
    Fonts/Exo2-OFL.txt Fonts/Oxanium-OFL.txt
)
if(CMAKE_CONFIGURATION_TYPES)
    set(launcher_dir "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/$<CONFIG>")
else()
    set(launcher_dir "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}")
endif()
set(launcher_output "${launcher_dir}/Launcher.exe")
add_custom_command(OUTPUT "${launcher_output}"
    COMMAND "${LAUNCHER_POWERSHELL}" -NoProfile -NonInteractive -ExecutionPolicy Bypass
        -File "${CMAKE_CURRENT_SOURCE_DIR}/build_launcher.ps1"
        -OutDir "${launcher_dir}" -ObjDir "${CMAKE_CURRENT_BINARY_DIR}/wpf/$<CONFIG>"
    DEPENDS ${launcher_sources}
    COMMENT "Building OpenLRC Launcher (WPF, x86)"
    VERBATIM)
add_custom_target(Launcher ALL DEPENDS "${launcher_output}" SOURCES ${launcher_sources})
