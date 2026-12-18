#pragma once

#include "SoundDialog.h"
#include "VideoDialog.h"

namespace launcher {

// Win32 owner replacing the original CSettingsDlg's MFC allocation and DDX.
// Original callbacks: 00403930, 00403a00, 00403a60, 00403ef0.
class SettingsDialog final {
public:
    explicit SettingsDialog(Resources resources, const char* iniPath = "settings.ini");
    INT_PTR DoModal();
    SettingsDialog(const SettingsDialog&) = delete;
    SettingsDialog& operator=(const SettingsDialog&) = delete;
private:
    static INT_PTR CALLBACK Procedure(HWND window, UINT message, WPARAM wParam, LPARAM lParam);
    BOOL Initialize();
    void PostInitialize(const RECT& initialRect, DWORD initialStyle); // 004174d7.
    void SelectTab();
    void Accept();
    bool PaintIcon();
    HWND window_ = nullptr;
    HICON icon_ = nullptr; // Shared LoadIcon resource, not owned.
    Resources resources_;
    std::string iniPath_;
    VideoDialog video_;
    SoundDialog sound_;
};

} // namespace launcher
