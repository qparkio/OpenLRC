// ============================================================================
// Lada Racing Club - GameTraffic.dll (City Traffic & ODE Physics Subsystem)
// Public C API Export Interface
// ============================================================================

#pragma once

#ifdef GAMETRAFFIC_EXPORTS
#define GAMETRAFFIC_API __declspec(dllexport)
#else
#define GAMETRAFFIC_API __declspec(dllimport)
#endif

#ifdef __cplusplus
extern "C" {
#endif

// Version check: Dagor Engine requires get_traffic_version() == 8
GAMETRAFFIC_API int __cdecl get_traffic_version(void);

// Initialize city traffic system passing host bridge, race mode, and track config
GAMETRAFFIC_API void __cdecl init_traffic(void* pHost, int raceMode, const char* pConfigBlk);

// Advance traffic simulation by delta time (seconds)
GAMETRAFFIC_API void __cdecl act_traffic(float dt);

// Render traffic vehicles, wheels, headlights, and debug spline lines
GAMETRAFFIC_API void __cdecl render_traffic(void);

// Shutdown and release all traffic vehicles, ODE spaces, and spline maps
GAMETRAFFIC_API void __cdecl close_traffic(void);

// Original 1003AB90: event 0 carries a native object identity, not an event struct.
GAMETRAFFIC_API int __cdecl traffic_on_game_event(int eventId, void* pEventData);

// Original 1003ABD0: argc/argv, cdecl, handled flag returned in AL.
GAMETRAFFIC_API bool __cdecl traffic_process_console_command(int argc, const char* const* argv);

#ifdef __cplusplus
}
#endif
