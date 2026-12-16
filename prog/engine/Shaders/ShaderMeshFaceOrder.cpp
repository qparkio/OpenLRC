#include "ShaderMeshFaceOrder.h"
#include <utility>
namespace dagor_native::shaders {
void SortShaderMeshFaceIndices(ShaderMeshFaceOrderRuntime& runtime,std::int32_t* indices,std::int32_t count) {
    while(count>1) {
        std::swap(indices[0],indices[count/2]);
        const auto pivot=runtime.faces[indices[0]].material;
        std::int32_t left=1,right=count;
        while(left<right) {
            if(runtime.faces[indices[left]].material<=pivot)++left;
            else {
                --right;
                while(left<right && runtime.faces[indices[right]].material>=pivot)--right;
                std::swap(indices[left],indices[right]);
            }
        }
        std::swap(indices[0],indices[left-1]);
        const auto lowerCount=left-1;
        const auto upperCount=count-right;
        if(lowerCount>1) {
            if(upperCount<=1){count=lowerCount;continue;}
            SortShaderMeshFaceIndices(runtime,indices,lowerCount);
        }
        indices+=right;count=upperCount;
    }
}
}
