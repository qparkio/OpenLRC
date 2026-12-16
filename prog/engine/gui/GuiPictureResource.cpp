#include "GuiPictureResource.h"
namespace lrc::gui {
GuiPictureResourceSlot::~GuiPictureResourceSlot() { resources_.release(resource_.id); }
void GuiPictureResourceSlot::setPicture(const char* name) {
    // 005E9724: name storage first, then release OLD before acquiring NEW.
    // Same-name assignment is deliberately not optimized away.
    name_ = name ? name : "";
    resources_.release(resource_.id);
    resource_ = {}; // host exception safety: never release old reference twice
    resource_ = resources_.acquire(name);
}
bool GuiPictureResourceSlot::size(GuiPicturePoint& result) {
    result = {0,0};
    if(resource_.id == -1) return false;
    GuiPicturePoint texture{},extent{};
    if(!resources_.dimensions(resource_.id,texture,extent)) return false;
    // 005E8DDC: float stores precede scale callback; crop does not enter size.
    result = {texture.x * extent.x, texture.y * extent.y};
    if(scale_) result = scale_->apply(result);
    return true;
}
}
