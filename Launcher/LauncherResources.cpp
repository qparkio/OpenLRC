#include "LauncherResources.h"

namespace launcher {

std::wstring Resources::String(unsigned id) const {
    const wchar_t* text = nullptr;
    const auto length = LoadStringW(instance, id, reinterpret_cast<LPWSTR>(&text), 0);
    if (!length && instance != GetModuleHandleW(nullptr))
        return Resources{GetModuleHandleW(nullptr)}.String(id);
    return length ? std::wstring(text, length) : std::wstring{};
}

std::string ControlText(HWND dialog, int id) {
    const auto control = GetDlgItem(dialog, id);
    const int size = GetWindowTextLengthA(control);
    std::string text(static_cast<std::size_t>(size) + 1, '\0');
    const int written = GetWindowTextA(control, text.data(), size + 1);
    text.resize(static_cast<std::size_t>(written));
    return text;
}

void ComboAdd(HWND dialog, int id, const char* text) {
    SendDlgItemMessageA(dialog, id, CB_ADDSTRING, 0, reinterpret_cast<LPARAM>(text));
}

void ComboSelect(HWND dialog, int id, const char* text) {
    const auto index = SendDlgItemMessageA(dialog, id, CB_FINDSTRINGEXACT, -1, reinterpret_cast<LPARAM>(text));
    // Keep an existing custom setting even if it is missing from this machine's presets.
    const auto choice = index == CB_ERR && *text
        ? SendDlgItemMessageA(dialog, id, CB_ADDSTRING, 0, reinterpret_cast<LPARAM>(text))
        : index;
    SendDlgItemMessageW(dialog, id, CB_SETCURSEL, choice < 0 ? 0 : choice, 0);
}

DialogTooltips::~DialogTooltips() { Destroy(); }

void DialogTooltips::Create(HWND parent, const Resources& resources, const int* ids, std::size_t count) {
    Destroy();
    for (std::size_t index = 0; index < count; ++index) {
        auto text = resources.String(ids[index]);
        if (!text.empty()) texts_[ids[index]] = std::move(text);
    }
    window_ = CreateWindowExW(WS_EX_TOPMOST, TOOLTIPS_CLASSW, nullptr, WS_POPUP,
        CW_USEDEFAULT, CW_USEDEFAULT, CW_USEDEFAULT, CW_USEDEFAULT, parent, nullptr, resources.instance, nullptr);
    if (!window_) return;
    for (const auto& text : texts_) {
        const HWND control = GetDlgItem(parent, text.first);
        if (!control) continue;
        TOOLINFOW tool{};
        tool.cbSize = sizeof(tool);
        tool.uFlags = TTF_IDISHWND | TTF_SUBCLASS;
        tool.hwnd = parent;
        tool.uId = reinterpret_cast<UINT_PTR>(control);
        tool.lpszText = LPSTR_TEXTCALLBACKW;
        SendMessageW(window_, TTM_ADDTOOLW, 0, reinterpret_cast<LPARAM>(&tool));
    }
}

bool DialogTooltips::Notify(NMHDR* notification) {
    if (notification->code != TTN_NEEDTEXTW) return false;
    auto* info = reinterpret_cast<NMTTDISPINFOW*>(notification);
    if (!(info->uFlags & TTF_IDISHWND)) return false;
    const int id = GetDlgCtrlID(reinterpret_cast<HWND>(info->hdr.idFrom));
    const auto text = texts_.find(id);
    if (id == 0 || text == texts_.end()) return false;
    SendMessageW(info->hdr.hwndFrom, TTM_SETMAXTIPWIDTH, 0, 300);
    info->lpszText = text->second.data();
    info->hinst = nullptr;
    return true;
}

void DialogTooltips::Destroy() {
    if (window_ && IsWindow(window_)) DestroyWindow(window_);
    window_ = nullptr;
    texts_.clear();
}

} // namespace launcher
