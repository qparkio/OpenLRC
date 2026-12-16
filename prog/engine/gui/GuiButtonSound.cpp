#include "GuiButtonSound.h"
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <stdexcept>

namespace lrc::gui {
namespace {
foundation::GlobalNameMap& Names(GuiButtonSoundPlaybackContext& context) {
    if(!context.names)throw std::invalid_argument("GUI sound name provider is absent");
    return *context.names;
}
GuiButtonSoundEntry& Entry(GuiButtonSoundPlaybackContext& context,std::int32_t index) {
    auto** entries=reinterpret_cast<GuiButtonSoundEntry**>(context.entries.data);
    if(!entries||!entries[index])throw std::invalid_argument("invalid GUI sound entry storage");
    return *entries[index];
}
void ReleaseConsumed(GuiButtonSoundPlaybackContext& context,std::int32_t id) {
    if(id!=-1)Names(context).Release(id);
}
void PlayBody(std::int32_t id,GuiButtonSoundPlaybackContext& context) {
    for(std::int32_t index=0;index<context.entries.count;++index) {
        const auto* entryName=Names(context).Name(Entry(context,index).nameId);
        if(entryName!=Names(context).Name(id))continue;
        if(!context.play||!context.setVolume||!context.setPriority)
            throw std::logic_error("GUI sound backend operations are not bound");
        void* channel; // only a successful backend writes the native output
        const auto result=context.play(context.services,-1,Entry(context,index).sound,false,channel);
        if(result==0) {
            // Native reloads data/entry after play, without rechecking count.
            const float volume=Entry(context,index).volume;
            (void)context.setVolume(context.services,channel,volume);
            (void)context.setPriority(context.services,channel,0);
        }
        return; // matched even when play failed; never try a second sound
    }
    (void)Names(context).Name(id); // actual release-build no-match lookup
}
GuiButtonSoundAudioAdapter& Audio(void* services) {
    if(!services)throw std::invalid_argument("GUI sound audio adapter is absent");
    return *static_cast<GuiButtonSoundAudioAdapter*>(services);
}
int AudioPlay(void* services,std::int32_t index,void* sound,bool paused,void*& output) {
    // Existing FmodPhysicalAudio::Play reads its input output word. Do not
    // read the uninitialized native caller local while adapting that API.
    physics::ChannelHandle channel=0;
    const auto result=Audio(services).audio.Play(
        reinterpret_cast<physics::SoundHandle>(sound),index,paused,channel);
    output=reinterpret_cast<void*>(channel);
    return result;
}
int AudioVolume(void* services,void* channel,float volume) {
    return Audio(services).audio.SetVolume(reinterpret_cast<physics::ChannelHandle>(channel),volume);
}
int AudioPriority(void* services,void* channel,std::int32_t priority) {
    auto& adapter=Audio(services);
    if(!adapter.setPriority)throw std::logic_error("GUI sound priority operation is not bound");
    return adapter.setPriority(adapter.priorityServices,channel,priority);
}
}
void PlayGuiButtonSound(std::int32_t consumedId,GuiButtonSoundPlaybackContext& context) {
    // No AddRef: the caller transferred one retained argument. Host C++
    // exception cleanup is explicit, not a claim of old-CRT EH ABI parity.
    try {PlayBody(consumedId,context);}
    catch(...) {ReleaseConsumed(context,consumedId);throw;}
    ReleaseConsumed(context,consumedId);
}
void GuiButtonSoundCallback(void* services,std::int32_t consumedId) {
    if(!services)throw std::invalid_argument("GUI sound playback context is absent");
    PlayGuiButtonSound(consumedId,*static_cast<GuiButtonSoundPlaybackContext*>(services));
}
GuiButtonSoundPlaybackContext MakeGuiButtonSoundPlaybackContext(
    foundation::RawStorage& entries,foundation::GlobalNameMap*& names,
    GuiButtonSoundAudioAdapter& adapter) {
    if(!adapter.setPriority)throw std::invalid_argument("GUI sound needs a real priority operation");
    return {entries,names,&adapter,AudioPlay,AudioVolume,AudioPriority};
}
GuiButtonSoundFmodPriorityApi GuiButtonSoundFmodPriorityApi::FromLoadedModule(void* module) {
    if(!module)throw std::invalid_argument("A loaded FMOD module is required");
    const auto address=GetProcAddress(static_cast<HMODULE>(module),
        "?setPriority@Channel@FMOD@@QAG?AW4FMOD_RESULT@@H@Z");
    if(!address)throw std::runtime_error("Missing original FMOD Channel::setPriority export");
    GuiButtonSoundFmodPriorityApi api;
    api.setPriority=reinterpret_cast<decltype(api.setPriority)>(address);
    return api;
}
int GuiButtonSoundFmodPriorityApi::SetPriorityCallback(void* services,void* channel,std::int32_t priority) {
    if(!services)throw std::invalid_argument("GUI sound FMOD priority API is absent");
    auto& api=*static_cast<GuiButtonSoundFmodPriorityApi*>(services);
    if(!api.setPriority)throw std::logic_error("GUI sound FMOD priority export is not bound");
    return api.setPriority(channel,priority);
}
}
