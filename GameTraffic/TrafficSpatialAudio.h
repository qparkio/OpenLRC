#pragma once
#define NOMINMAX
#include <windows.h>
#include <mmsystem.h>
#include <dsound.h>
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <mutex>
#include <unordered_map>
#include "TrafficDrivingGeometry.h"

namespace TrafficSpatialAudio {

typedef HRESULT (WINAPI *Fn_DirectSoundCreate8)(LPCGUID, LPDIRECTSOUND8*, LPUNKNOWN);

struct AudioState {
    bool initialized = false;
    bool available = false;
    HMODULE hDsound = nullptr;
    IDirectSound8* pDS = nullptr;
    IDirectSoundBuffer8* buffers[4] = { nullptr, nullptr, nullptr, nullptr };
    std::unordered_map<void*, IDirectSoundBuffer8*> activeBuffers;
    std::mutex mtx;
};

inline AudioState& State() {
    static AudioState s;
    return s;
}

inline bool LoadWavBuffer(IDirectSound8* pDS, const char* path, IDirectSoundBuffer8*& outBuf) {
    if (!pDS || !path) return false;
    HANDLE hFile = CreateFileA(path, GENERIC_READ, FILE_SHARE_READ, nullptr, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (hFile == INVALID_HANDLE_VALUE) return false;

    DWORD fileSize = GetFileSize(hFile, nullptr);
    if (fileSize < 44 || fileSize > 1024 * 1024) {
        CloseHandle(hFile);
        return false;
    }

    std::vector<BYTE> fileData(fileSize);
    DWORD bytesRead = 0;
    if (!ReadFile(hFile, fileData.data(), fileSize, &bytesRead, nullptr) || bytesRead != fileSize) {
        CloseHandle(hFile);
        return false;
    }
    CloseHandle(hFile);

    // Verify RIFF WAVE fmt data
    if (std::memcmp(fileData.data(), "RIFF", 4) != 0 || std::memcmp(fileData.data() + 8, "WAVE", 4) != 0) {
        return false;
    }

    // Find "fmt " and "data" chunks
    const BYTE* ptr = fileData.data() + 12;
    const BYTE* end = fileData.data() + fileSize;
    const WAVEFORMATEX* pFmt = nullptr;
    const BYTE* pPcm = nullptr;
    DWORD pcmSize = 0;

    while (ptr + 8 <= end) {
        char chunkId[5] = {};
        std::memcpy(chunkId, ptr, 4);
        DWORD chunkSize = *reinterpret_cast<const DWORD*>(ptr + 4);
        const BYTE* chunkPayload = ptr + 8;
        if (chunkPayload + chunkSize > end) break;

        if (std::strcmp(chunkId, "fmt ") == 0 && chunkSize >= sizeof(PCMWAVEFORMAT)) {
            pFmt = reinterpret_cast<const WAVEFORMATEX*>(chunkPayload);
        } else if (std::strcmp(chunkId, "data") == 0) {
            pPcm = chunkPayload;
            pcmSize = chunkSize;
        }
        ptr = chunkPayload + ((chunkSize + 1) & ~1); // 2-byte alignment
    }

    if (!pFmt || !pPcm || pcmSize == 0) return false;

    WAVEFORMATEX wfx = *pFmt;
    wfx.cbSize = 0;

    DSBUFFERDESC desc{};
    desc.dwSize = sizeof(desc);
    desc.dwFlags = DSBCAPS_CTRLPAN | DSBCAPS_CTRLVOLUME | DSBCAPS_GLOBALFOCUS;
    desc.dwBufferBytes = pcmSize;
    desc.lpwfxFormat = &wfx;

    IDirectSoundBuffer* pPrimaryBuf = nullptr;
    if (FAILED(pDS->CreateSoundBuffer(&desc, &pPrimaryBuf, nullptr)) || !pPrimaryBuf) {
        return false;
    }

    // {6825a449-7524-4d82-923f-50e621dab549}
    static const GUID kIID_IDirectSoundBuffer8 = {
        0x6825a449, 0x7524, 0x4d82, { 0x92, 0x3f, 0x50, 0xe6, 0x21, 0xda, 0xb5, 0x49 }
    };

    IDirectSoundBuffer8* pBuf8 = nullptr;
    HRESULT hr = pPrimaryBuf->QueryInterface(kIID_IDirectSoundBuffer8, reinterpret_cast<void**>(&pBuf8));
    pPrimaryBuf->Release();
    if (FAILED(hr) || !pBuf8) return false;

    void* lockPtr1 = nullptr;
    void* lockPtr2 = nullptr;
    DWORD lockBytes1 = 0;
    DWORD lockBytes2 = 0;
    if (FAILED(pBuf8->Lock(0, pcmSize, &lockPtr1, &lockBytes1, &lockPtr2, &lockBytes2, 0))) {
        pBuf8->Release();
        return false;
    }

    if (lockPtr1 && lockBytes1 > 0) std::memcpy(lockPtr1, pPcm, lockBytes1);
    if (lockPtr2 && lockBytes2 > 0) std::memcpy(lockPtr2, pPcm + lockBytes1, lockBytes2);
    pBuf8->Unlock(lockPtr1, lockBytes1, lockPtr2, lockBytes2);

    outBuf = pBuf8;
    return true;
}

inline bool Initialize() {
    AudioState& s = State();
    std::lock_guard<std::mutex> lock(s.mtx);
    if (s.initialized) return s.available;
    s.initialized = true;

    s.hDsound = LoadLibraryA("dsound.dll");
    if (!s.hDsound) return false;

    Fn_DirectSoundCreate8 fnCreate = reinterpret_cast<Fn_DirectSoundCreate8>(GetProcAddress(s.hDsound, "DirectSoundCreate8"));
    if (!fnCreate) return false;

    if (FAILED(fnCreate(nullptr, &s.pDS, nullptr)) || !s.pDS) return false;

    HWND hWnd = nullptr;
    HMODULE hUser = GetModuleHandleA("user32.dll");
    if (hUser) {
        typedef HWND (WINAPI *Fn_GetDesktopWindow)();
        Fn_GetDesktopWindow fnGet = reinterpret_cast<Fn_GetDesktopWindow>(GetProcAddress(hUser, "GetDesktopWindow"));
        if (fnGet) hWnd = fnGet();
    }
    s.pDS->SetCooperativeLevel(hWnd, DSSCL_NORMAL);

    static const char* const kHorns[4] = {
        "resources/sfx/car/horn/horn_1.wav",
        "resources/sfx/car/horn/horn_2.wav",
        "resources/sfx/car/horn/horn_3.wav",
        "resources/sfx/car/horn/horn_4.wav"
    };

    bool any = false;
    for (int i = 0; i < 4; ++i) {
        if (LoadWavBuffer(s.pDS, kHorns[i], s.buffers[i])) any = true;
    }

    s.available = any;
    return s.available;
}

inline void ComputeSpatialAudio(const Vector3D& pos, const TrafficPlayerState& player, LONG& outVol_mB, LONG& outPan_mB, float& outDist) {
    float dx = pos.x - player.position.x;
    float dz = pos.z - player.position.z;
    outDist = std::hypot(dx, dz);
    if (outDist >= 55.0f) {
        outVol_mB = -10000L;
        outPan_mB = 0L;
        return;
    }

    // Quadratic distance attenuation: full volume at <= 4m, smoothly fading to -32 dB at 55m
    float volFrac = std::clamp(1.0f - outDist / 55.0f, 0.02f, 1.0f);
    float volDb = 20.0f * std::log10(volFrac); // e.g. -6 dB at half distance
    outVol_mB = static_cast<LONG>(volDb * 100.0f);
    outVol_mB = std::clamp(outVol_mB, -3500L, 0L);

    // Lateral pan: perpendicular to player forward in LRC world coordinates
    // player.forward is (fwd.x, 0, fwd.z). Right vector is (-fwd.z, 0, fwd.x).
    float rightDot = -dx * player.forward.z + dz * player.forward.x;
    float panFrac = std::clamp(rightDot / (outDist + 0.001f), -1.0f, 1.0f);
    outPan_mB = static_cast<LONG>(panFrac * 3500.0f); // -3500 mB (left) to +3500 mB (right)
    outPan_mB = std::clamp(outPan_mB, -7000L, 7000L);

    // Head-shadow attenuation for sound coming from behind
    float fwdDot = dx * player.forward.x + dz * player.forward.z;
    if (fwdDot < 0.0f) {
        outVol_mB = std::max(outVol_mB - 250L, -4000L);
    }
}

inline bool StartHorn(void* vehicleKey, int hornType, const Vector3D& pos, const TrafficPlayerState& player) {
    if (!vehicleKey || !Initialize()) return false;
    AudioState& s = State();
    std::lock_guard<std::mutex> lock(s.mtx);

    LONG vol_mB = 0, pan_mB = 0;
    float dist = 0;
    ComputeSpatialAudio(pos, player, vol_mB, pan_mB, dist);
    if (dist >= 55.0f) return false;

    int idx = std::clamp(hornType, 0, 3);
    IDirectSoundBuffer8* pBuf = s.buffers[idx];
    if (!pBuf) {
        for (int i = 0; i < 4; ++i) {
            if (s.buffers[i]) { pBuf = s.buffers[i]; break; }
        }
    }
    if (!pBuf) return false;

    pBuf->Stop();
    pBuf->SetCurrentPosition(0);
    pBuf->SetVolume(vol_mB);
    pBuf->SetPan(pan_mB);
    pBuf->Play(0, 0, 0);

    s.activeBuffers[vehicleKey] = pBuf;
    return true;
}

inline void UpdateHorn(void* vehicleKey, const Vector3D& pos, const TrafficPlayerState& player) {
    if (!vehicleKey) return;
    AudioState& s = State();
    std::lock_guard<std::mutex> lock(s.mtx);
    if (!s.available) return;

    auto it = s.activeBuffers.find(vehicleKey);
    if (it == s.activeBuffers.end()) return;

    IDirectSoundBuffer8* pBuf = it->second;
    DWORD status = 0;
    if (FAILED(pBuf->GetStatus(&status)) || !(status & DSBSTATUS_PLAYING)) {
        s.activeBuffers.erase(it);
        return;
    }

    LONG vol_mB = 0, pan_mB = 0;
    float dist = 0;
    ComputeSpatialAudio(pos, player, vol_mB, pan_mB, dist);
    pBuf->SetVolume(vol_mB);
    pBuf->SetPan(pan_mB);
}

inline void StopHorn(void* vehicleKey) {
    if (!vehicleKey) return;
    AudioState& s = State();
    std::lock_guard<std::mutex> lock(s.mtx);
    if (!s.available) return;

    auto it = s.activeBuffers.find(vehicleKey);
    if (it != s.activeBuffers.end()) {
        it->second->Stop();
        s.activeBuffers.erase(it);
    }
}

inline void Shutdown() {
    AudioState& s = State();
    std::lock_guard<std::mutex> lock(s.mtx);
    for (auto& pair : s.activeBuffers) {
        if (pair.second) pair.second->Stop();
    }
    s.activeBuffers.clear();
    for (int i = 0; i < 4; ++i) {
        if (s.buffers[i]) {
            s.buffers[i]->Release();
            s.buffers[i] = nullptr;
        }
    }
    if (s.pDS) {
        s.pDS->Release();
        s.pDS = nullptr;
    }
    if (s.hDsound) {
        FreeLibrary(s.hDsound);
        s.hDsound = nullptr;
    }
    s.available = false;
    s.initialized = false;
}

} // namespace TrafficSpatialAudio
