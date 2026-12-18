#include "VideoDialog.h"
#include <cstring>

namespace launcher {

VideoDialog::~VideoDialog() {
    if (window_ && IsWindow(window_)) DestroyWindow(window_);
}
HWND VideoDialog::Create(HWND parent, Resources resources, const char* iniPath) {
    resources_ = resources;
    iniPath_ = iniPath;
    return CreateDialogParamW(resources.instance, MAKEINTRESOURCEW(IDD_VIDEO_DIALOG), parent,
        Procedure, reinterpret_cast<LPARAM>(this));
}
void VideoDialog::Show(bool visible) {
    if (window_) ShowWindow(window_, visible ? SW_SHOW : SW_HIDE);
}
BOOL VideoDialog::Initialize() {
    HardwareCapabilities capabilities{};
    HardwareProbe::Detect(window_, capabilities);
    IniReader settings;
    settings.Load(iniPath_.c_str());
    settings.SelectSection("!start");
    const bool inited = settings.GetBool("INITED", false);

    settings.SelectSection("video");
    const char* resolutions[] = {
        "640 x 480", "800 x 600", "1024 x 768", "1280 x 720", "1280 x 960", "1280 x 1024",
        "1366 x 768", "1600 x 900", "1600 x 1200", "1920 x 1080", "1920 x 1200", "2560 x 1440",
        "3440 x 1440", "3840 x 2160"
    };
    for (const char* text : resolutions) ComboAdd(window_, IDC_COMBO_RESOLUTION, text);
    ComboSelect(window_, IDC_COMBO_RESOLUTION, settings.GetString("resolution", "800 x 600"));
    CheckDlgButton(window_, IDC_CHECK_WINDOWED, settings.GetBool("windowed", false));
    CheckDlgButton(window_, IDC_CHECK_HDR,
        settings.GetBool("hdr", capabilities.defaultHdr != 0) && capabilities.supportsHdrFormat
            ? BST_CHECKED : BST_UNCHECKED);
    EnableWindow(GetDlgItem(window_, IDC_CHECK_HDR), capabilities.supportsHdrFormat);

    settings.SelectSection("graphics");
    SendDlgItemMessageA(window_, IDC_SLIDER_TEXTURE, TBM_SETRANGE, FALSE, MAKELONG(0, 2));
    const char* texture = settings.GetString("texquality", "medium");
    const int texturePosition = _stricmp(texture, "low") == 0 ? 0 : (_stricmp(texture, "high") == 0 ? 2 : 1);
    SendDlgItemMessageA(window_, IDC_SLIDER_TEXTURE, TBM_SETPOS, TRUE, texturePosition);
    SendDlgItemMessageA(window_, IDC_SLIDER_CAR_TEXTURE, TBM_SETRANGE, FALSE, MAKELONG(0, 1));
    SendDlgItemMessageA(window_, IDC_SLIDER_CAR_TEXTURE, TBM_SETPOS, TRUE,
        std::strcmp(settings.GetString("cartexquality", "normal"), "low") == 0 ? 0 : 1);
    SendDlgItemMessageA(window_, IDC_SLIDER_CAR_DETAIL, TBM_SETRANGE, FALSE, MAKELONG(0, 1));
    SendDlgItemMessageA(window_, IDC_SLIDER_CAR_DETAIL, TBM_SETPOS, TRUE, settings.GetInt("cardetail", 0));

    const auto automatic = resources_.String(IDS_AUTOMATIC);
    SendDlgItemMessageW(window_, IDC_COMBO_ANISOTROPY, CB_ADDSTRING, 0, reinterpret_cast<LPARAM>(automatic.c_str()));
    ComboAdd(window_, IDC_COMBO_ANISOTROPY, "0");
    for (unsigned value = 1; value <= 16 && value <= capabilities.maxAnisotropy; value *= 2)
        ComboAdd(window_, IDC_COMBO_ANISOTROPY, std::to_string(value).c_str());
    if (settings.GetInt("anisotropy", -1) < 0)
        SendDlgItemMessageW(window_, IDC_COMBO_ANISOTROPY, CB_SETCURSEL, 0, 0);
    else ComboSelect(window_, IDC_COMBO_ANISOTROPY, settings.GetString("anisotropy", "1"));
    settings.Clear();
    if (!inited) ApplyDetected(capabilities);
    const int tooltipIds[] = {IDC_COMBO_RESOLUTION, IDC_SLIDER_TEXTURE, IDC_SLIDER_CAR_DETAIL,
                              IDC_COMBO_ANISOTROPY, IDC_SLIDER_CAR_TEXTURE, IDC_BTN_AUTODETECT};
    tooltips_.Create(window_, resources_, tooltipIds, sizeof(tooltipIds) / sizeof(tooltipIds[0]));
    return TRUE;
}
void VideoDialog::ApplyDetected(const HardwareCapabilities& capabilities) {
    if (!capabilities.available) return;
    const bool largeMemory = static_cast<int>(capabilities.textureMemoryMiB) > 119;
    ComboSelect(window_, IDC_COMBO_RESOLUTION, largeMemory ? "1024 x 768" : "800 x 600");
    SendDlgItemMessageA(window_, IDC_SLIDER_CAR_TEXTURE, TBM_SETPOS, TRUE, largeMemory ? 1 : 0);
    SendDlgItemMessageA(window_, IDC_SLIDER_TEXTURE, TBM_SETPOS, TRUE,
        static_cast<int>(capabilities.textureMemoryMiB) / 100);
    EnableWindow(GetDlgItem(window_, IDC_CHECK_HDR), capabilities.supportsHdrFormat);
    CheckDlgButton(window_, IDC_CHECK_HDR, capabilities.defaultHdr ? BST_CHECKED : BST_UNCHECKED);
}
void VideoDialog::AutoDetect() {
    HardwareCapabilities capabilities{};
    if (HardwareProbe::Detect(window_, capabilities)) ApplyDetected(capabilities);
}
void VideoDialog::WriteSettings(IniDocument& document, bool windowed) const {
    document.SelectSection("video");
    document.SetString("resolution", ControlText(window_, IDC_COMBO_RESOLUTION).c_str());
    if (GetDlgItem(window_, IDC_CHECK_WINDOWED))
        windowed = IsDlgButtonChecked(window_, IDC_CHECK_WINDOWED) == BST_CHECKED;
    document.SetBool("windowed", windowed);
    document.SetBool("hdr", IsDlgButtonChecked(window_, IDC_CHECK_HDR) != 0);
    document.SelectSection("graphics");
    if (SendDlgItemMessageA(window_, IDC_COMBO_ANISOTROPY, CB_GETCURSEL, 0, 0) == 0)
        document.SetInt("anisotropy", -1);
    else document.SetString("anisotropy", ControlText(window_, IDC_COMBO_ANISOTROPY).c_str());
    const char* textures[] = {"low", "medium", "high"};
    const auto texturePosition = SendDlgItemMessageA(window_, IDC_SLIDER_TEXTURE, TBM_GETPOS, 0, 0);
    document.SetString("texquality", textures[texturePosition >= 0 && texturePosition <= 2 ? texturePosition : 1]);
    document.SetString("cartexquality",
        SendDlgItemMessageA(window_, IDC_SLIDER_CAR_TEXTURE, TBM_GETPOS, 0, 0) == 0 ? "low" : "normal");
    document.SetInt("cardetail", static_cast<int>(
        SendDlgItemMessageA(window_, IDC_SLIDER_CAR_DETAIL, TBM_GETPOS, 0, 0)));
}
INT_PTR CALLBACK VideoDialog::Procedure(HWND window, UINT message, WPARAM wParam, LPARAM lParam) {
    auto* dialog = reinterpret_cast<VideoDialog*>(GetWindowLongPtrA(window, GWLP_USERDATA));
    if (message == WM_INITDIALOG) {
        dialog = reinterpret_cast<VideoDialog*>(lParam);
        dialog->window_ = window; // WM_INITDIALOG precedes CreateDialogParam's return.
        SetWindowLongPtrA(window, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(dialog));
        return dialog->Initialize();
    }
    if (!dialog) return FALSE;
    if (message == WM_COMMAND && LOWORD(wParam) == IDC_BTN_AUTODETECT && HIWORD(wParam) == BN_CLICKED) {
        dialog->AutoDetect();
        return TRUE;
    }
    if (message == WM_NOTIFY && dialog->tooltips_.Notify(reinterpret_cast<NMHDR*>(lParam))) {
        SetWindowLongPtrA(window, DWLP_MSGRESULT, 0);
        return TRUE;
    }
    if (message == WM_DESTROY) dialog->tooltips_.Destroy();
    if (message == WM_NCDESTROY) {
        dialog->window_ = nullptr;
        SetWindowLongPtrA(window, GWLP_USERDATA, 0);
    }
    return FALSE;
}

} // namespace launcher
