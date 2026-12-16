#include "ShaderMeshFacePermutation.h"
#include <cstring>
namespace dagor_native::shaders {
namespace {
void* Allocate(ShaderMeshPermutationRuntime& runtime,std::uint32_t bytes){auto& allocator=*runtime.objects;return allocator.allocate(allocator.context,bytes);}
void Delete(ShaderMeshPermutationRuntime& runtime,void* pointer){runtime.deleteObject(runtime.deleteContext,pointer);}
void ReorderCorners(ShaderValueTable<ShaderMeshFaceCorners>& table,ShaderMeshFaceCorners* temporary,const std::int32_t* order,std::int32_t first,std::int32_t count){
    std::memcpy(temporary,&table[first],static_cast<std::uint32_t>(count)*12);
    for(std::int32_t i=0;i<count;++i)if(order[i]!=i)table[first+i]=temporary[order[i]];
}
}
bool PermuteShaderMeshFaces(ShaderMeshPermutationRuntime& runtime,ShaderMeshPermutationInput& input,const std::int32_t* permutation,std::int32_t firstFace,std::int32_t faceCount) {
    if(faceCount<0)faceCount=input.faces.storage.count-firstFace;
    input.property1b4=0;
    auto* faces=static_cast<ShaderMeshInputFace*>(Allocate(runtime,static_cast<std::uint32_t>(faceCount)*20));
    if(!faces)return false;
    std::memcpy(faces,&input.faces[firstFace],static_cast<std::uint32_t>(faceCount)*20);
    for(std::int32_t i=0;i<faceCount;++i)if(permutation[i]!=i){auto& target=input.faces[firstFace+i];const auto& source=faces[permutation[i]];
        std::memcpy(target.vertices,source.vertices,12);target.unattributed0c=source.unattributed0c;target.material=source.material;
        // Native explicitly leaves the destination word+12 in its old position.
    }
    Delete(runtime,faces);
    auto* temporary=static_cast<ShaderMeshFaceCorners*>(Allocate(runtime,static_cast<std::uint32_t>(faceCount)*12));
    if(!temporary)return false;
    if(input.faceFlags.storage.count){
        auto* bytes=reinterpret_cast<std::uint8_t*>(temporary);
        std::memcpy(bytes,&input.faceFlags[firstFace],static_cast<std::uint32_t>(faceCount));
        for(std::int32_t i=0;i<faceCount;++i)if(permutation[i]!=i)input.faceFlags[firstFace+i]=bytes[permutation[i]];
    }
    if(input.normalCorners.storage.count)ReorderCorners(input.normalCorners,temporary,permutation,firstFace,faceCount);
    for(auto& channel:input.channelCorners)if(channel.storage.count)ReorderCorners(channel,temporary,permutation,firstFace,faceCount);
    for(std::int32_t i=0;i<input.extraChannels.storage.count;++i)if(input.extraChannels[i].corners.storage.count)ReorderCorners(input.extraChannels[i].corners,temporary,permutation,firstFace,faceCount);
    Delete(runtime,temporary);
    if(input.otherCorners.storage.count==input.faces.storage.count){
        temporary=static_cast<ShaderMeshFaceCorners*>(Allocate(runtime,static_cast<std::uint32_t>(faceCount)*12));
        if(!temporary)return false;
        ReorderCorners(input.otherCorners,temporary,permutation,firstFace,faceCount);Delete(runtime,temporary);
    }
    if(faceCount!=input.faces.storage.count || !input.groupWordOffsets.storage.count)return true;
    auto& allocator=*runtime.temporaryArrays;
    std::int32_t* inverse=nullptr;
    if(faceCount>0){inverse=static_cast<std::int32_t*>(allocator.reallocate(allocator.context,nullptr,static_cast<std::uint32_t>(faceCount)*4));allocator.getSize(allocator.context,inverse);if(!inverse)return false;}
    for(std::int32_t i=0;i<faceCount;++i)inverse[permutation[i]]=i;
    for(std::int32_t group=0;group<input.groupWordOffsets.storage.count;++group){auto offset=input.groupWordOffsets[group];auto count=input.groupFaceWords[offset++];while(count){input.groupFaceWords[offset]=inverse[input.groupFaceWords[offset]];++offset;--count;}}
    if(inverse)allocator.release(allocator.context,inverse);
    return true;
}
}
