#pragma once

#include <windows.h>
#include <commctrl.h>
#include <cstddef>
#include <map>
#include <string>

namespace launcher {

// Resource DLL selected by -loc, or the executable's resources.
struct Resources {
    HINSTANCE instance;
    std::wstring String(unsigned id) const;
};

std::string ControlText(HWND dialog, int id);
void ComboAdd(HWND dialog, int id, const char* text);
void ComboSelect(HWND dialog, int id, const char* text);

// Win32 owner for the tooltip text map used by both original MFC dialogs.
class DialogTooltips final {
public:
    ~DialogTooltips();
    DialogTooltips() = default;
    DialogTooltips(const DialogTooltips&) = delete;
    DialogTooltips& operator=(const DialogTooltips&) = delete;
    void Create(HWND parent, const Resources& resources, const int* ids, std::size_t count);
    bool Notify(NMHDR* notification); // 00404360/00405840.
    void Destroy();
private:
    HWND window_ = nullptr;
    std::map<int, std::wstring> texts_;
};

} // namespace launcher
