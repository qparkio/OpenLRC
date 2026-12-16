#include "GuiShortcuts.h"
#include <cstring>

namespace lrc::input {
namespace {
GuiShortcutSet** Sets(foundation::RawStorage& storage){return reinterpret_cast<GuiShortcutSet**>(storage.data);}
GuiShortcutSet* const* Sets(const foundation::RawStorage& storage){return reinterpret_cast<GuiShortcutSet* const*>(storage.data);}
GuiShortcutDefinition* Definitions(GuiShortcutRegistry& registry){return reinterpret_cast<GuiShortcutDefinition*>(registry.definitions.data);}
std::int32_t* Classes(GuiShortcutSet& set){return reinterpret_cast<std::int32_t*>(set.classes.data);}
GuiShortcutChord* Chords(GuiShortcutDefinition& definition){return reinterpret_cast<GuiShortcutChord*>(definition.chords.data);}
void Erase(foundation::RawStorage& storage,std::int32_t index){
    const auto trailing=storage.count-index-1;
    if(trailing>0)std::memmove(Sets(storage)+index,Sets(storage)+index+1,static_cast<std::size_t>(trailing)*4);
    --storage.count;
}
bool Valid(const GuiShortcutRegistry& registry,std::int32_t id){return id>=0&&id<registry.definitions.count;}
}
std::int32_t FindGuiShortcut(const InputEvent& event,GuiShortcutRuntime& runtime){
    std::int32_t device,code;
    if(ClassifyInputButton(event,runtime.types,*runtime.names,device,code)||!device)return -1;
    // A queued key release keeps the modifier state at the time of the chord.
    auto* keyboardSnapshot = device == 2 ? event.data.pc.keyboard : nullptr;
    auto& registry=runtime.registry;
    for(auto priority=registry.enabled.count-1;priority>=0;--priority){
        auto* set=Sets(registry.enabled)[priority];
        std::int32_t found=-1;
        for(std::int32_t index=0;index<set->classes.count;++index){
            const auto id=Classes(*set)[index];
            if(!Valid(registry,id))continue;
            auto* definitions=Definitions(registry);auto& definition=definitions[id];
            if(!definition.references)continue;
            bool match=false;
            for(std::int32_t chordIndex=0;chordIndex<definition.chords.count;++chordIndex){
                auto* chord=&Chords(definition)[chordIndex];
                bool contains=false;
                for(const auto& button:chord->buttons)
                    if(button.device && button.device==device && button.code==code){contains=true;break;}
                if(!contains)continue;
                bool othersPressed=true;
                for(const auto& button:chord->buttons){
                    if(!button.device||(button.device==device&&button.code==code))continue;
                    const auto pressed = keyboardSnapshot && button.device == 2
                        ? keyboardSnapshot->Button(button.code)
                        : ReadInputButton(runtime.devices,button.device,button.code);
                    if (!static_cast<std::uint8_t>(pressed)) {othersPressed=false;break;}
                }
                if(othersPressed){match=true;break;}
            }
            if(match){found=Classes(*set)[index];runtime.names->AddRef(found);break;}
        }
        if(found!=-1){
            runtime.names->AddRef(found);
            runtime.names->Release(found);
            return found;
        }
    }
    return -1;
}
bool IsGuiShortcutPressed(std::int32_t id,GuiShortcutRuntime& runtime){
    auto& registry=runtime.registry;
    if(!Valid(registry,id))return false;
    auto* definitions=Definitions(registry);auto& definition=definitions[id];
    if(!definition.references)return false;
    for(std::int32_t i=0;i<definition.chords.count;++i){
        auto* chord=&Chords(definition)[i];bool pressed=true;
        for(const auto& button:chord->buttons){
            if(button.device&&!static_cast<std::uint8_t>(ReadInputButton(runtime.devices,button.device,button.code))){pressed=false;break;}
        }
        if(pressed)return true;
    }
    return false;
}
void DisableGuiShortcutSet(GuiShortcutSet* set,GuiShortcutRegistry& registry){
    if(!set)return;
    for(auto i=registry.enabled.count-1;i>=0;--i)if(Sets(registry.enabled)[i]==set)Erase(registry.enabled,i);
}
void EnableGuiShortcutSet(GuiShortcutSet* set,GuiShortcutRuntime& runtime){
    if(!set)return;
    auto& registry=runtime.registry;DisableGuiShortcutSet(set,registry);
    auto& list=registry.enabled;const auto wanted=list.count+1;
    if(wanted<=list.capacity){Sets(list)[list.count++]=set;return;}
    const auto bytes=static_cast<std::uint32_t>(((wanted+49)/50)*50)*4;
    auto* allocator=registry.enabledAllocator;
    auto* data=allocator->reallocate(allocator->context,list.data,bytes);
    const auto size=allocator->getSize(allocator->context,data);
    if(data){list.capacity=static_cast<std::int32_t>(size>>2);list.data=static_cast<unsigned char*>(data);Sets(list)[list.count++]=set;return;}
    foundation::InsertRecords(list,*registry.enabledAllocator,list.count,1,4,&set,50);
}
void DestroyGuiShortcutSet(GuiShortcutSet& set,std::uint32_t flags,GuiShortcutRuntime& runtime){
    auto& registry=runtime.registry;
    for(std::int32_t i=0;i<set.classes.count;++i){
        const auto id=Classes(set)[i];
        if(Valid(registry,id)){
            auto& refs=Definitions(registry)[id].references;
            refs=static_cast<std::int32_t>(static_cast<std::uint32_t>(refs)-1u);
        }
    }
    auto* allocator=runtime.nameAllocator;
    allocator->release(allocator->context,set.name);
    for(std::int32_t i=0;i<set.classes.count;++i){const auto id=Classes(set)[i];if(id!=-1)runtime.names->Release(id);}
    if(set.classes.data)set.allocator->release(set.allocator->context,set.classes.data);
    if(flags&1)runtime.deleteObject(runtime.deletionContext,&set);
}
void RemoveGuiShortcutSet(GuiShortcutSet* set,GuiShortcutRuntime& runtime){
    if(!set)return;
    auto& registry=runtime.registry;DisableGuiShortcutSet(set,registry);
    for(std::int32_t i=0;i<registry.sets.count;++i)if(Sets(registry.sets)[i]==set){Erase(registry.sets,i);break;}
    DestroyGuiShortcutSet(*set,1,runtime);
}
std::int32_t GuiShortcutSetCount(const GuiShortcutRegistry& registry){return registry.sets.count;}
const char* GuiShortcutSetName(const GuiShortcutRegistry& registry,std::int32_t index){return Sets(registry.sets)[index]->name;}
std::int32_t GuiShortcutSetClassCount(const GuiShortcutRegistry& registry,std::int32_t index){return Sets(registry.sets)[index]->classes.count;}
}
