#include "D3DEnumerator.h"
#include <d3d9.h>

namespace launcher {

bool HardwareProbe::Detect(HWND focusWindow, HardwareCapabilities& output) {
    output.available = 0;
    output.textureMemoryMiB = 0;
    output.maxAnisotropy = 0;
    output.pixelShaderVersion = 0;
    output.defaultHdr = 0;
    output.supportsHdrFormat = 0;
    IDirect3D9* d3d = Direct3DCreate9(32);
    if (!d3d) return false;

    D3DCAPS9 caps;
    D3DADAPTER_IDENTIFIER9 adapter;
    bool success = SUCCEEDED(d3d->GetDeviceCaps(0, D3DDEVTYPE_HAL, &caps));
    if (FAILED(d3d->GetAdapterIdentifier(0, 0, &adapter))) success = false;

    IDirect3DDevice9* device = nullptr;
    if (success) {
        D3DPRESENT_PARAMETERS parameters{};
        parameters.Windowed = TRUE;
        parameters.SwapEffect = D3DSWAPEFFECT_DISCARD;
        HRESULT result = d3d->CreateDevice(0, D3DDEVTYPE_HAL, focusWindow,
            D3DCREATE_HARDWARE_VERTEXPROCESSING, &parameters, &device);
        if (FAILED(result))
            result = d3d->CreateDevice(0, D3DDEVTYPE_HAL, focusWindow,
                D3DCREATE_SOFTWARE_VERTEXPROCESSING, &parameters, &device);
        success = SUCCEEDED(result);
        if (success) {
            output.available = 1;
            output.pixelShaderVersion = static_cast<std::uint16_t>(caps.PixelShaderVersion);
            output.maxAnisotropy = caps.MaxAnisotropy;
            output.textureMemoryMiB = device->GetAvailableTextureMem() >> 20;
            output.supportsHdrFormat = SUCCEEDED(d3d->CheckDeviceFormat(0, D3DDEVTYPE_HAL,
                D3DFMT_X8R8G8B8, D3DUSAGE_RENDERTARGET, D3DRTYPE_TEXTURE, D3DFMT_A16B16G16R16F));
            // Original compares the complete DWORD to 200, not the shader major version.
            output.defaultHdr = caps.PixelShaderVersion >= 200 && output.supportsHdrFormat;
        }
    }
    if (device) device->Release();
    d3d->Release();
    return success;
}

} // namespace launcher
