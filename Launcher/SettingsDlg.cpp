#include "SettingsDlg.h"
#include <cstring>

namespace launcher {
namespace {

bool CheckAutoCenter(const Resources& resources) {
    // CDialog::CheckAutoCenter, 00415299. Extended and standard templates have
    // different offsets. Explicit alignment/centering or nonzero x/y opts out.
    const auto resource = FindResourceW(resources.instance,
        MAKEINTRESOURCEW(IDD_SETTINGS_DIALOG), RT_DIALOG);
    if (!resource) return true;
    const auto loaded = LoadResource(resources.instance, resource);
    const auto* bytes = static_cast<const unsigned char*>(LockResource(loaded));
    const auto size = SizeofResource(resources.instance, resource);
    if (!bytes || size < 18) return true;
    WORD signature = 0;
    std::memcpy(&signature, bytes + 2, sizeof(signature));
    const bool extended = signature == 0xffff;
    if (extended && size < 26) return true;
    DWORD style = 0;
    short x = 0, y = 0;
    std::memcpy(&style, bytes + (extended ? 12 : 0), sizeof(style));
    std::memcpy(&x, bytes + (extended ? 18 : 10), sizeof(x));
    std::memcpy(&y, bytes + (extended ? 20 : 12), sizeof(y));
    return (style & 0x1801) == 0 && x == 0 && y == 0;
}

void CenterMainWindow(HWND window) {
    // CWnd::CenterWindow, 0041685d, for this application's top-level dialog.
    HWND owner = GetWindow(window, GW_OWNER);
    if (owner) {
        const HWND alternate = reinterpret_cast<HWND>(SendMessageW(owner, 0x036b, 0, 0));
        if (alternate) owner = alternate;
        const auto ownerStyle = static_cast<DWORD>(GetWindowLongA(owner, GWL_STYLE));
        if (!(ownerStyle & WS_VISIBLE) || (ownerStyle & WS_MINIMIZE)) owner = nullptr;
    }
    MONITORINFO monitor{};
    monitor.cbSize = sizeof(monitor);
    GetMonitorInfoA(MonitorFromWindow(owner ? owner : window,
        owner ? MONITOR_DEFAULTTONEAREST : MONITOR_DEFAULTTOPRIMARY), &monitor);
    RECT center = monitor.rcWork;
    if (owner) GetWindowRect(owner, &center);
    RECT current{};
    GetWindowRect(window, &current);
    const int width = current.right - current.left;
    const int height = current.bottom - current.top;
    int x = (center.left + center.right) / 2 - width / 2;
    int y = (center.top + center.bottom) / 2 - height / 2;
    if (x < monitor.rcWork.left) x = monitor.rcWork.left;
    else if (x + width > monitor.rcWork.right) x = monitor.rcWork.right - width;
    if (y < monitor.rcWork.top) y = monitor.rcWork.top;
    else if (y + height > monitor.rcWork.bottom) y = monitor.rcWork.bottom - height;
    SetWindowPos(window, nullptr, x, y, -1, -1, SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE);
}

} // namespace

SettingsDialog::SettingsDialog(Resources resources, const char* iniPath)
    : resources_(resources), iniPath_(iniPath) {
    icon_ = LoadIconW(resources_.instance, MAKEINTRESOURCEW(IDI_LAUNCHER_ICON));
    if (!icon_) icon_ = LoadIconW(nullptr, IDI_APPLICATION);
}
INT_PTR SettingsDialog::DoModal() {
    return DialogBoxParamW(resources_.instance, MAKEINTRESOURCEW(IDD_SETTINGS_DIALOG), nullptr,
        Procedure, reinterpret_cast<LPARAM>(this));
}
BOOL SettingsDialog::Initialize() {
    SendMessageW(window_, WM_SETICON, ICON_BIG, reinterpret_cast<LPARAM>(icon_));
    SendMessageW(window_, WM_SETICON, ICON_SMALL, reinterpret_cast<LPARAM>(icon_));
    const HWND tab = GetDlgItem(window_, IDC_TAB_MAIN);
    auto videoText = resources_.String(IDS_VIDEO_TAB);
    auto soundText = resources_.String(IDS_SOUND_TAB);
    TCITEMW item{};
    item.mask = TCIF_TEXT;
    item.pszText = videoText.data();
    SendMessageW(tab, TCM_INSERTITEMW, 0, reinterpret_cast<LPARAM>(&item));
    item.pszText = soundText.data();
    SendMessageW(tab, TCM_INSERTITEMW, 1, reinterpret_cast<LPARAM>(&item));

    // Original creates both child dialogs as children of the tab control.
    if (!video_.Create(tab, resources_, iniPath_.c_str()) ||
        !sound_.Create(tab, resources_, iniPath_.c_str())) {
        EndDialog(window_, -1);
        return FALSE;
    }
    RECT area{};
    GetClientRect(tab, &area);
    SendMessageW(tab, TCM_ADJUSTRECT, FALSE, reinterpret_cast<LPARAM>(&area));
    SetWindowPos(video_.Window(), nullptr, area.left, area.top,
        area.right - area.left, area.bottom - area.top, SWP_NOZORDER);
    SetWindowPos(sound_.Window(), nullptr, area.left, area.top,
        area.right - area.left, area.bottom - area.top, SWP_NOZORDER);
    sound_.Show(false);
    video_.Show(true);
    return TRUE;
}
void SettingsDialog::PostInitialize(const RECT& initialRect, DWORD initialStyle) {
    // 004174d7 runs after the application WM_INITDIALOG callback. The apparent
    // GetExStyle label in the decompilation is 00418f6b: GetWindowLong(...,-16).
    if (initialStyle & WS_VISIBLE) return;
    if (static_cast<DWORD>(GetWindowLongA(window_, GWL_STYLE)) & (WS_VISIBLE | WS_CHILD)) return;
    RECT current{};
    GetWindowRect(window_, &current);
    if (current.left != initialRect.left || current.top != initialRect.top) return;
    const HWND owner = GetWindow(window_, GW_OWNER);
    if (owner && IsWindowEnabled(owner)) return;
    if (CheckAutoCenter(resources_)) CenterMainWindow(window_);
}
void SettingsDialog::SelectTab() {
    const bool first = SendDlgItemMessageA(window_, IDC_TAB_MAIN, TCM_GETCURSEL, 0, 0) == 0;
    video_.Show(first);
    sound_.Show(!first);
}
void SettingsDialog::Accept() {
    IniReader previous;
    previous.Load(iniPath_.c_str());
    previous.SelectSection("general");
    const std::string scene = previous.GetString("scene", "Moscow");
    const std::string startMode = previous.GetString("start_mode", "MainMenu");
    previous.SelectSection("video");
    const bool windowed = previous.GetBool("windowed", false);

    IniDocument document;
    const auto reportFailure = [this] {
        MessageBoxW(window_, L"Не удалось сохранить settings.ini. Проверьте права на запись в папку игры.",
                    L"OpenLRC", MB_ICONERROR);
    };
    if (!document.Open(iniPath_.c_str())) {
        reportFailure();
        return;
    }
    sound_.WriteSettings(document);
    video_.WriteSettings(document, windowed);
    document.SelectSection("!start");
    document.SetBool("INITED", true);
    document.SelectSection("general");
    document.SetString("scene", scene.c_str());
    document.SetString("start_mode", startMode.c_str());
    if (!document.Close(true)) {
        reportFailure();
        return;
    }
    EndDialog(window_, IDOK);
}
bool SettingsDialog::PaintIcon() {
    if (!IsIconic(window_)) return false;
    PAINTSTRUCT paint{};
    const auto dc = BeginPaint(window_, &paint);
    SendMessageW(window_, WM_ICONERASEBKGND, reinterpret_cast<WPARAM>(dc), 0);
    RECT client{};
    GetClientRect(window_, &client);
    const int x = (client.right - client.left - GetSystemMetrics(SM_CXICON) + 1) / 2;
    const int y = (client.bottom - client.top - GetSystemMetrics(SM_CYICON) + 1) / 2;
    DrawIcon(dc, x, y, icon_);
    EndPaint(window_, &paint);
    return true;
}
INT_PTR CALLBACK SettingsDialog::Procedure(HWND window, UINT message, WPARAM wParam, LPARAM lParam) {
    auto* dialog = reinterpret_cast<SettingsDialog*>(GetWindowLongPtrA(window, GWLP_USERDATA));
    if (message == WM_INITDIALOG) {
        dialog = reinterpret_cast<SettingsDialog*>(lParam);
        dialog->window_ = window;
        SetWindowLongPtrA(window, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(dialog));
        RECT initialRect{};
        GetWindowRect(window, &initialRect); // _AfxPreInitDialog, 004165dc.
        const auto initialStyle = static_cast<DWORD>(GetWindowLongA(window, GWL_STYLE));
        const BOOL initialized = dialog->Initialize();
        dialog->PostInitialize(initialRect, initialStyle);
        return initialized;
    }
    if (!dialog) return FALSE;
    switch (message) {
    case WM_PAINT:
        return dialog->PaintIcon() ? TRUE : FALSE;
    case WM_QUERYDRAGICON:
        SetWindowLongPtrA(window, DWLP_MSGRESULT, reinterpret_cast<LONG_PTR>(dialog->icon_));
        return TRUE;
    case WM_NOTIFY: {
        const auto* notification = reinterpret_cast<const NMHDR*>(lParam);
        if (notification->idFrom == IDC_TAB_MAIN && notification->code == TCN_SELCHANGE) {
            dialog->SelectTab();
            SetWindowLongPtrA(window, DWLP_MSGRESULT, 0);
            return TRUE;
        }
        break;
    }
    case WM_COMMAND:
        if (HIWORD(wParam) != BN_CLICKED) break;
        if (LOWORD(wParam) == IDOK) { dialog->Accept(); return TRUE; }
        if (LOWORD(wParam) == IDCANCEL) { EndDialog(window, IDCANCEL); return TRUE; }
        break;
    case WM_CLOSE:
        EndDialog(window, IDCANCEL);
        return TRUE;
    case WM_NCDESTROY:
        dialog->window_ = nullptr;
        SetWindowLongPtrA(window, GWLP_USERDATA, 0);
        break;
    }
    return FALSE;
}

} // namespace launcher
