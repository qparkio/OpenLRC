cmake_minimum_required(VERSION 3.24)
project(LadaRacingClub LANGUAGES C CXX)

if(NOT MSVC OR NOT CMAKE_SIZEOF_VOID_P EQUAL 4)
    message(FATAL_ERROR "Use the 32-bit MSVC toolchain (-A Win32).")
endif()
enable_language(ASM_MASM)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded")
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin")
add_compile_options("$<$<COMPILE_LANGUAGE:C,CXX>:/utf-8>"
                    "$<$<COMPILE_LANGUAGE:C,CXX>:/MP4>")

# The traffic DLL has its own SSE2 build. Only the game and engine use x87.
add_subdirectory(GameTraffic)
add_subdirectory(Launcher)
add_compile_options("$<$<COMPILE_LANGUAGE:C,CXX>:/arch:IA32>"
                    "$<$<COMPILE_LANGUAGE:C,CXX>:/fp:strict>")
add_subdirectory(prog/engine)
add_subdirectory(LRC/prog)

add_executable(lada WIN32
    LRC/prog/main.cpp
    LRC/prog/integration/GameEditorEnvironmentBoundary.cpp
)
target_include_directories(lada BEFORE PRIVATE LRC/prog/integration/codec_compat)
# Keep registration units and the symbols used by the reconstructed x86 code.
target_link_libraries(lada PRIVATE "$<LINK_LIBRARY:WHOLE_ARCHIVE,LRC_Core>")
target_link_options(lada PRIVATE /MACHINE:X86
    "/MANIFESTDEPENDENCY:type='win32' name='Microsoft.Windows.Common-Controls' version='6.0.0.0' processorArchitecture='x86' publicKeyToken='6595b64144ccf1df' language='*'")
set_property(DIRECTORY PROPERTY VS_STARTUP_PROJECT lada)
