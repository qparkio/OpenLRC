#include "GuiShortcutCreation.h"
#include "../recovery/foundation.h"
#include <cstring>
#include <limits>

namespace lrc::input {
namespace {
constexpr const char* Source="../..\\prog/engine/core\\shortcuts.cpp";
std::uint32_t Bytes(std::int32_t count,std::uint32_t stride){
    if(count<0||static_cast<std::uint32_t>(count)>std::numeric_limits<std::uint32_t>::max()/stride)
        throw UnsafeGuiShortcutStorage("native shortcut byte-count overflow");
    return static_cast<std::uint32_t>(count)*stride;
}
GuiShortcutDefinition* Definitions(GuiShortcutRegistry& registry){return reinterpret_cast<GuiShortcutDefinition*>(registry.definitions.data);}
void* AllocateString(void* p,std::size_t bytes){auto* a=static_cast<foundation::ContainerAllocator*>(p);return a->allocate(a->context,static_cast<std::uint32_t>(bytes));}
void ResizeClassBuffer(GuiShortcutSet& set,std::uint32_t bytes,GuiShortcutCreationBindings& bindings){
    auto* a=set.allocator;auto* block=set.classes.data;
    bindings.resizeInPlace(bindings.context,*a,block,bytes);
    const auto size=a->getSize(a->context,block);
    set.classes.capacity=static_cast<std::int32_t>(size>>2);
}
void AppendRegisteredSet(GuiShortcutSet* set,GuiShortcutRegistry& registry){
    auto& list=registry.sets;
    if(list.count+1<=list.capacity){reinterpret_cast<GuiShortcutSet**>(list.data)[list.count++]=set;return;}
    const auto bytes=Bytes(((list.count+50)/50)*50,4);
    auto* a=registry.setAllocator;auto* block=a->reallocate(a->context,list.data,bytes);const auto size=a->getSize(a->context,block);
    if(block){list.capacity=static_cast<std::int32_t>(size>>2);list.data=static_cast<unsigned char*>(block);reinterpret_cast<GuiShortcutSet**>(list.data)[list.count++]=set;return;}
    foundation::InsertRecords(list,*registry.setAllocator,list.count,1,4,&set,50);
}
}
void RetainGuiShortcutDefinition(std::int32_t id,GuiShortcutCreationContext& context){
    if(id<0)return;
    auto& registry=context.runtime.registry;
    if(id>=registry.definitions.count){
        if(id==std::numeric_limits<std::int32_t>::max())throw UnsafeGuiShortcutStorage("native shortcut definition count wrap");
        const auto wanted=id+1;auto& storage=registry.definitions;
        if(wanted>storage.capacity){
            auto* a=registry.definitionAllocator;auto* block=a->reallocate(a->context,storage.data,Bytes(wanted,24));
            const auto size=a->getSize(a->context,block);
            if(!block)throw UnsafeGuiShortcutStorage("native shortcut definition growth retains old out-of-bounds refcount destination");
            storage.capacity=static_cast<std::int32_t>(size/24);storage.data=static_cast<unsigned char*>(block);
        }
        for(auto i=storage.count;i<wanted;++i){auto& definition=Definitions(registry)[i];
            definition.references=0;definition.chords={};definition.allocator=context.objects;
            definition.untouched14=0xffffffff; // native initializes an owned ClassId at +14
        }
        storage.count=wanted;
    }
    auto& count=Definitions(registry)[id].references;
    count=static_cast<std::int32_t>(static_cast<std::uint32_t>(count)+1u);
}
GuiShortcutSet* CreateGuiShortcutSet(const char* name,const std::int32_t* classes,std::int32_t classIdCount,GuiShortcutCreationContext& context){
    auto& runtime=context.runtime;auto& registry=runtime.registry;auto& api=context.bindings;
    GuiShortcutSet* existing=nullptr;
    if(name){auto* sets=reinterpret_cast<GuiShortcutSet**>(registry.sets.data);
        for(std::int32_t i=0;i<registry.sets.count;++i)if(sets[i]&&std::strcmp(sets[i]->name,name)==0){existing=sets[i];break;}
    }
    if(existing){api.setDiagnosticContext(api.context,Source,0x226);api.diagnostic(api.context,"Shortcut group '%s' is already registered!",name);}
    auto* objects=context.objects;
    auto* set=static_cast<GuiShortcutSet*>(objects->allocate(objects->context,20));
    if(set){
        set->name=nullptr;set->classes={};set->allocator=api.classAllocator(api.context);
        set->name=foundation::DuplicateString(name,{context.objects,AllocateString});
        if(classIdCount>0){
            // The first reserve is sized by the input count even though -1
            // entries are subsequently skipped; allocation failure falls back
            // to the independently recovered insertion route below.
            auto* a=set->allocator;auto* block=a->reallocate(a->context,set->classes.data,Bytes(classIdCount,4));const auto size=a->getSize(a->context,block);
            if(block){set->classes.capacity=static_cast<std::int32_t>(size>>2);set->classes.data=static_cast<unsigned char*>(block);}
        }
        for(std::int32_t i=0;i<classIdCount;++i){
            const auto id=classes[i];if(id==-1)continue;
            auto position=set->classes.count;
            if(position+1<=set->classes.capacity)++set->classes.count;
            else{
                const auto wanted=set->classes.count+1;
                const auto capacity=wanted>set->classes.capacity+8?wanted:set->classes.capacity+8;
                auto* a=set->allocator;
                const bool fits=api.allocationHasCapacity(api.context,*a,set->classes.data,Bytes(capacity,4));
                a->getSize(a->context,set->classes.data);
                if(fits)throw UnsafeGuiShortcutStorage("native shortcut class growth stores allocator bool 1 as data pointer");
                position=foundation::InsertRecords(set->classes,*set->allocator,set->classes.count,1,4,classes+i,8);
                if(position<0)continue;
            }
            reinterpret_cast<std::int32_t*>(set->classes.data)[position]=id;
            runtime.names->AddRef(id);
        }
        // Allocator +18 receives the original block. Its return is ignored;
        // getSize then observes that same block and only capacity is updated.
        ResizeClassBuffer(*set,Bytes(set->classes.count,4),context.bindings);
        for(std::int32_t i=0;i<set->classes.count;++i)RetainGuiShortcutDefinition(reinterpret_cast<std::int32_t*>(set->classes.data)[i],context);
    }
    AppendRegisteredSet(set,registry);
    return set;
}
}
