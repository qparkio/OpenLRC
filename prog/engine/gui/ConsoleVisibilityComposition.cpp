#include "ConsoleVisibilityComposition.h"
namespace lrc::gui {
ConsoleRendererDisplayTarget::ConsoleRendererDisplayTarget(ConsoleRendererRecord& s,ConsoleRendererBindings h,WidgetVisibilityContext& w,void* c,std::uint32_t (*f)(void*,ConsoleWidgetRecord*)):state(s),host(h),widgets(w),focusContext(c),setFocusResult(f){}
void ConsoleRendererDisplayTarget::AppendText(const char* text){AppendConsoleRendererText(state,text,host);}
std::uint32_t ConsoleRendererDisplayTarget::Visible(void* p,ConsoleRendererRecord& state){auto& self=*static_cast<ConsoleRendererDisplayTarget*>(p);return self.tailResult=IsConsoleRendererVisible(state);}
void ConsoleRendererDisplayTarget::Activate(void* p,ConsoleWidgetRecord* parent,ConsoleWidgetRecord* child){auto& self=*static_cast<ConsoleRendererDisplayTarget*>(p);self.host.activateChild(self.host.context,parent,child);}
void ConsoleRendererDisplayTarget::SetVisible(void* p,ConsoleWidgetRecord* widget,std::uint32_t value){auto& self=*static_cast<ConsoleRendererDisplayTarget*>(p);
    static_assert(offsetof(ConsoleWidgetRecord,flagsF8)==offsetof(WidgetVisibilityRecord,flagsF8));
    // These are two documented views of the same native widget storage. The
    // object identity is preserved for event-handler registration/dispatch.
    SetWidgetVisible(*reinterpret_cast<WidgetVisibilityRecord*>(widget),value,self.widgets);
}
ConsoleWidgetRecord* ConsoleRendererDisplayTarget::Focus(void* p){auto& self=*static_cast<ConsoleRendererDisplayTarget*>(p);return self.host.focusedWidget(self.host.context);}
void ConsoleRendererDisplayTarget::SetFocus(void* p,ConsoleWidgetRecord* widget){auto& self=*static_cast<ConsoleRendererDisplayTarget*>(p);self.tailResult=self.setFocusResult(self.focusContext,widget);}
ConsoleRendererBindings ConsoleRendererDisplayTarget::VisibilityBindings(){ConsoleRendererBindings bindings{};bindings.context=this;bindings.visibility=Visible;bindings.activateChild=Activate;bindings.setWidgetVisible=SetVisible;bindings.focusedWidget=Focus;bindings.setFocusedWidget=SetFocus;return bindings;}
std::uint32_t ConsoleRendererDisplayTarget::Show(){ShowConsoleRenderer(state,VisibilityBindings());return tailResult;}
std::uint32_t ConsoleRendererDisplayTarget::Hide(){HideConsoleRenderer(state,VisibilityBindings());return tailResult;}
std::uint32_t ConsoleRendererDisplayTarget::IsVisible()const{return IsConsoleRendererVisible(state);}
console::ConsoleVisibilityApi ConsoleRendererDisplayTarget::ControlsApi(){return {nullptr,
    [](void*,console::ConsoleDisplayTarget* target){return static_cast<ConsoleRendererDisplayTarget*>(target)->Show();},
    [](void*,console::ConsoleDisplayTarget* target){return static_cast<ConsoleRendererDisplayTarget*>(target)->Hide();},
    [](void*,console::ConsoleDisplayTarget* target){return static_cast<ConsoleRendererDisplayTarget*>(target)->IsVisible();}};}
std::uint32_t ConsoleEventControlsComposition::Show(void* p){return console::ShowConsole(static_cast<ConsoleEventControlsComposition*>(p)->controls);}
std::uint32_t ConsoleEventControlsComposition::Hide(void* p){return console::SaveHistoryAndHideConsole(static_cast<ConsoleEventControlsComposition*>(p)->controls);}
std::uint32_t ConsoleEventControlsComposition::Visible(void* p){return console::IsConsoleVisible(static_cast<ConsoleEventControlsComposition*>(p)->controls);}
float ConsoleEventControlsComposition::SlideSpeed(void* p){return console::ConsoleSlideSpeed(static_cast<ConsoleEventControlsComposition*>(p)->controls);}
}
