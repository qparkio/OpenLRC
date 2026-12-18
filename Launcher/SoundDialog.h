#pragma once

#include "IniParser.h"
#include "LauncherResources.h"
#include "resource.h"

namespace launcher {

class SoundDialog final {
public:
    SoundDialog() = default;
    ~SoundDialog();
    SoundDialog(const SoundDialog&) = delete;
    SoundDialog& operator=(const SoundDialog&) = delete;
    HWND Create(HWND parent, Resources resources, const char* iniPath);
    HWND Window() const { return window_; }
    void Show(bool visible);
    void WriteSettings(IniDocument& document) const; // Sound part of 00403a60.
private:
    static INT_PTR CALLBACK Procedure(HWND window, UINT message, WPARAM wParam, LPARAM lParam);
    BOOL Initialize(); // 00404ad0.
    void UpdateControlStates(); // 00404200.
    HWND window_ = nullptr;
    Resources resources_{};
    std::string iniPath_;
    DialogTooltips tooltips_;
};

} // namespace launcher
