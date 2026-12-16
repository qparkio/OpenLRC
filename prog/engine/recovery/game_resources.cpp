#include "game_resources.h"
#include <cstdio>
#include <utility>

namespace lrc::resources {
void GameResources::RegisterFactory(GameResourceFactory* factory) {
    if(!factory)return;
    for(std::size_t i=0;i<factories_.size();++i) {
        if(factories_[i]==factory) { (void)factory->ClassName(); return; }
        const auto existingClass=factories_[i]->ClassId();
        const auto newClass=factory->ClassId();
        if(existingClass==newClass) {
            const auto conflictingClass=factory->ClassId();
            const char* existingName=factories_[i]->ClassName();
            const char* newName=factory->ClassName();
            char id[16];std::snprintf(id,sizeof id,"0x%X",conflictingClass);
            throw ResourceError("Conflicting GameResourceFactory id "+std::string(id)+" for "+
                (existingName?existingName:"(null)")+" and "+(newName?newName:"(null)"));
        }
    }
    factories_.push_back(factory);
}
std::int32_t GameResources::ResourceId(const char* name) {
    return name && *name ? names_.AddCaseInsensitive(name) : -1;
}
std::string GameResources::ResourceName(std::int32_t id) const {
    if(id==-1)return "<null>";
    if(const char* name=names_.Name(id))return name;
    return "<id="+std::to_string(id)+">";
}
const ResourceRecord* GameResources::FindRecord(std::int32_t id) const {
    for(const auto& record:records_)if(record.id==id)return &record;
    return nullptr;
}
GameResourceFactory* GameResources::FindFactory(std::uint32_t classId) {
    for(std::size_t i=0;i<factories_.size();++i)
        if(factories_[i]->ClassId()==classId)return factories_[i];
    return nullptr;
}
ResourceHandle GameResources::Acquire(std::int32_t id) {
    if(id==-1)return 0;
    const auto* record=FindRecord(id);
    if(!record) { (void)ResourceName(id); return 0; }
    const auto classId=types_[record->typeIndex].classId;
    if(auto* factory=FindFactory(classId))return factory->Acquire(id);
    if(fatalOnMissingFactory_) {
        char idText[16];std::snprintf(idText,sizeof idText,"0x%X",classId);
        throw ResourceError("No GameResourceFactory for classId "+std::string(idText));
    }
    return 0;
}
ResourceHandle GameResources::Acquire(const char* name,bool fatalOnMissingFactory) {
    // The original leaves this global policy changed for subsequent ID calls.
    fatalOnMissingFactory_=fatalOnMissingFactory;
    return Acquire(ResourceId(name));
}
void GameResources::Release(ResourceHandle handle) {
    for(std::size_t i=0;i<factories_.size();++i)factories_[i]->Release(handle);
}
void GameResources::ReleaseId(std::int32_t id) {
    if(auto* factory=FindFactory(ClassId(id)))factory->ReleaseId(id);
}
void GameResources::FreeUnused() {
    for(std::size_t i=0;i<factories_.size();++i)factories_[i]->FreeUnused();
}
std::uint32_t GameResources::ClassId(std::int32_t id) const {
    const auto* record=FindRecord(id);return record?types_[record->typeIndex].classId:0;
}
std::uint32_t GameResources::ClassId(const char* name) {return ClassId(ResourceId(name));}
std::int32_t GameResources::CanonicalId(std::int32_t id) const {
    const auto* record=FindRecord(id);return record?types_[record->typeIndex].canonicalResourceId:-1;
}
std::string GameResources::CanonicalName(const char* name) const {
    const std::string query=name?name:"";
    for(const auto& record:records_)if(ResourceName(record.id)==query) {
        const auto parent=CanonicalId(record.id);
        return parent==-1?std::string{}:ResourceName(parent);
    }
    return {};
}
std::string GameResources::ClassName(std::uint32_t classId) {
    if (auto* factory = FindFactory(classId)) {
        const char* name = factory->ClassName();
        return name ? name : "";
    }
    char text[40];
    std::snprintf(text, sizeof text, "<classId=0x%X>", classId);
    return text;
}
void GameResources::AppendResourceNames(std::vector<std::string>& destination) const {
    for (const auto& record : records_)
        destination.push_back(ResourceName(record.id));
}
void GameResources::SetCatalog(std::vector<ResourceRecord> records,std::vector<ResourceTypeRecord> types) {
    for(const auto& record:records)
        if(record.typeIndex<0 || static_cast<std::size_t>(record.typeIndex)>=types.size())
            throw std::invalid_argument("Resource record has an invalid type index");
    records_=std::move(records);types_=std::move(types);
}
}
