#pragma once

#include "D3DEnumerator.h"
#include "IniParser.h"
#include "LauncherResources.h"
#include "resource.h"

namespace launcher {

class VideoDialog final {
public:
    VideoDialog() = default;
    ~VideoDialog();
    VideoDialog(const VideoDialog&) = delete;
    VideoDialog& operator=(const VideoDialog&) = delete;
    HWND Create(HWND parent, Resources resources, const char* iniPath);
    HWND Window() const { return window_; }
    void Show(bool visible);
    void WriteSettings(IniDocument& document, bool windowed) const; // Video part of 00403a60.
private:
    static INT_PTR CALLBACK Procedure(HWND window, UINT message, WPARAM wParam, LPARAM lParam);
    BOOL Initialize(); // 00405aa0.
    void ApplyDetected(const HardwareCapabilities& capabilities); // 00405750.
    void AutoDetect(); // 00405810.
    HWND window_ = nullptr;
    Resources resources_{};
    std::string iniPath_;
    DialogTooltips tooltips_;
};

} // namespace launcher
