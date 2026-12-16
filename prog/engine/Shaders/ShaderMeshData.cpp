#include "ShaderMeshData.h"

namespace dagor_native::shaders {
namespace {
void DestroyMeshEntryTable(ShaderValueTable<ShaderMeshDataEntry>& table){
    for(std::int32_t i=0;i<table.storage.count;++i){
        auto* vertices=table[i].vertexData;table[i].vertexData=nullptr;
        if(vertices)vertices->Release();
        auto* material=table[i].material;table[i].material=nullptr;
        if(material)material->Release();
    }
    if(table.storage.data)table.allocator->release(table.allocator->context,table.storage.data);
}
}
ShaderMeshData::ShaderMeshData(lrc::foundation::ContainerAllocator*& temporaryArrays){
    entries00.storage={};entries00.allocator=temporaryArrays;
    entries10.storage={};entries10.allocator=temporaryArrays;
}
ShaderMeshData::~ShaderMeshData() noexcept(false){DestroyMeshEntryTable(entries10);DestroyMeshEntryTable(entries00);}
}
