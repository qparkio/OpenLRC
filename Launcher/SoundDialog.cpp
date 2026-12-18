#include "SoundDialog.h"

namespace launcher {

SoundDialog::~SoundDialog() {
    if (window_ && IsWindow(window_)) DestroyWindow(window_);
}
HWND SoundDialog::Create(HWND parent, Resources resources, const char* iniPath) {
    resources_ = resources;
    iniPath_ = iniPath;
    return CreateDialogParamW(resources.instance, MAKEINTRESOURCEW(IDD_SOUND_DIALOG), parent,
        Procedure, reinterpret_cast<LPARAM>(this));
}
void SoundDialog::Show(bool visible) {
    if (window_) ShowWindow(window_, visible ? SW_SHOW : SW_HIDE);
}
BOOL SoundDialog::Initialize() {
    IniReader settings;
    settings.Load(iniPath_.c_str());
    settings.SelectSection("sound");
    CheckDlgButton(window_, IDC_CHECK_SOUND_ENABLE, settings.GetBool("sound_enable", true));
    CheckDlgButton(window_, IDC_CHECK_HARDWARE, settings.GetBool("use_hardware", false));
    CheckDlgButton(window_, IDC_CHECK_EAX, settings.GetBool("EAX", false));
    CheckDlgButton(window_, IDC_CHECK_STEREO, settings.GetBool("stereo", true));
    const char* rates[] = {"11025", "22050", "44100", "48000", "96000"};
    for (const char* rate : rates) ComboAdd(window_, IDC_COMBO_RATE, rate);
    ComboSelect(window_, IDC_COMBO_RATE, settings.GetString("rate", "44100"));
    ComboAdd(window_, IDC_COMBO_BITS, "8");
    ComboAdd(window_, IDC_COMBO_BITS, "16");
    ComboSelect(window_, IDC_COMBO_BITS, settings.GetString("bits", "16"));
    ComboAdd(window_, IDC_COMBO_SOUND_DRIVER, "Open AL");
    ComboAdd(window_, IDC_COMBO_SOUND_DRIVER, "Direct Sound");
    SendDlgItemMessageA(window_, IDC_COMBO_SOUND_DRIVER, CB_SETCURSEL,
        settings.GetBool("use_openal", false) ? 0 : 1, 0);
    const char* channels[] = {"8", "12", "16", "20", "24", "32", "40", "48", "56", "64"};
    for (const char* value : channels) ComboAdd(window_, IDC_COMBO_CHANNELS, value);
    ComboSelect(window_, IDC_COMBO_CHANNELS, settings.GetString("channels", "32"));
    const int tooltipIds[] = {1019, 1021, 1022, 1034, 1015, 1017, 1012};
    tooltips_.Create(window_, resources_, tooltipIds, sizeof(tooltipIds) / sizeof(tooltipIds[0]));
    UpdateControlStates();
    return TRUE;
}
void SoundDialog::UpdateControlStates() {
    const BOOL enabled = IsDlgButtonChecked(window_, IDC_CHECK_SOUND_ENABLE) != 0;
    const int ids[] = {IDC_CHECK_HARDWARE, IDC_CHECK_EAX, IDC_CHECK_STEREO,
        IDC_COMBO_CHANNELS, IDC_COMBO_RATE, IDC_COMBO_BITS, IDC_COMBO_SOUND_DRIVER};
    for (const int id : ids) EnableWindow(GetDlgItem(window_, id), enabled);
}
void SoundDialog::WriteSettings(IniDocument& document) const {
    document.SelectSection("sound");
    document.SetBool("sound_enable", IsDlgButtonChecked(window_, IDC_CHECK_SOUND_ENABLE) != 0);
    document.SetBool("use_hardware", IsDlgButtonChecked(window_, IDC_CHECK_HARDWARE) != 0);
    document.SetBool("EAX", IsDlgButtonChecked(window_, IDC_CHECK_EAX) != 0);
    document.SetBool("stereo", IsDlgButtonChecked(window_, IDC_CHECK_STEREO) != 0);
    document.SetString("channels", ControlText(window_, IDC_COMBO_CHANNELS).c_str());
    document.SetString("rate", ControlText(window_, IDC_COMBO_RATE).c_str());
    document.SetString("bits", ControlText(window_, IDC_COMBO_BITS).c_str());
    document.SetBool("use_openal", SendDlgItemMessageA(window_, IDC_COMBO_SOUND_DRIVER, CB_GETCURSEL, 0, 0) == 0);
}
INT_PTR CALLBACK SoundDialog::Procedure(HWND window, UINT message, WPARAM wParam, LPARAM lParam) {
    auto* dialog = reinterpret_cast<SoundDialog*>(GetWindowLongPtrA(window, GWLP_USERDATA));
    if (message == WM_INITDIALOG) {
        dialog = reinterpret_cast<SoundDialog*>(lParam);
        dialog->window_ = window;
        SetWindowLongPtrA(window, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(dialog));
        return dialog->Initialize();
    }
    if (!dialog) return FALSE;
    if (message == WM_COMMAND && LOWORD(wParam) == IDC_CHECK_SOUND_ENABLE && HIWORD(wParam) == BN_CLICKED) {
        dialog->UpdateControlStates();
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
