// ============================================================================
// Lada Racing Club - GameTraffic.dll
// Exported C API Implementation
// ============================================================================

#ifndef GAMETRAFFIC_EXPORTS
#define GAMETRAFFIC_EXPORTS
#endif
#include "GameTrafficExport.h"
#include "AIRoot.h"

// Version check: Dagor Engine requires version 8
int __cdecl get_traffic_version(void) {
    return 8;
}

// Initialize city traffic system
void __cdecl init_traffic(void* pHost, int raceMode, const char* pConfigBlk) {
    if (!g_pAIRoot) {
        g_pAIRoot = new AIRoot();
    }
    g_pAIRoot->Initialize(pHost, raceMode, pConfigBlk);
}

// Advance simulation tick
void __cdecl act_traffic(float dt) {
    if (g_pAIRoot) {
        g_pAIRoot->Update(dt);
    }
}

// Render traffic
void __cdecl render_traffic(void) {
    if (g_pAIRoot) {
        g_pAIRoot->Render();
    }
}

// Shutdown and release memory
void __cdecl close_traffic(void) {
    if (g_pAIRoot) {
        g_pAIRoot->Shutdown();
        delete g_pAIRoot;
        g_pAIRoot = nullptr;
    }
}

// Handle engine events
int __cdecl traffic_on_game_event(int eventId, void* pEventData) {
    if (g_pAIRoot) {
        return g_pAIRoot->OnGameEvent(eventId, pEventData);
    }
    return 0;
}

// Handle in-game console commands
bool __cdecl traffic_process_console_command(int argc, const char* const* argv) {
    if (g_pAIRoot) {
        return g_pAIRoot->ProcessConsoleCommand(argc, argv);
    }
    return false;
}

// DLL Entry Point
BOOL WINAPI DllMain(HINSTANCE hinstDLL, DWORD fdwReason, LPVOID lpvReserved) {
    switch (fdwReason) {
    case DLL_PROCESS_ATTACH:
        DisableThreadLibraryCalls(hinstDLL);
        break;
    case DLL_PROCESS_DETACH:
        close_traffic();
        break;
    }
    return TRUE;
}
