#include "../include/anim_v20/AnimGraphControllers.h"
#include "../include/anim_v20/AnimResourceCache.h"
#include <cstring>
#include <stdexcept>

namespace dagor::animation {
namespace {
bool named(const lrc::foundation::DataBlock& block,const char* name) {
    return block.BlockName() && std::strcmp(block.BlockName(),name)==0;
}
struct NodeMask {
    std::string name;
    lrc::foundation::NameMap nodes;
    std::shared_ptr<AnimResource> cached;
};
}
bool GraphControllerRegistry::loadGraph(const lrc::foundation::DataBlock& block,const char* directory,
    const std::vector<std::shared_ptr<AnimResource>>* table,AnimResourceCache* cache) {
    if(block.GetBool("dont_use_anim",0)) {setRoot(nullptr);return true;}
    parameters_.globalTimeParameter=parameters_.add("::GlobalTime",3);
    std::vector<std::unique_ptr<NodeMask>> masks;
    for(int i=0;i<block.BlockCount();++i) {
        const auto& definition=*block.GetBlock(i);if(!named(definition,"nodeMask"))continue;
        auto mask=std::make_unique<NodeMask>();const char* name=definition.GetStr("name","");mask->name=name ? name : "";
        for(int p=0;p<definition.ParamCount();++p) {
            if(definition.GetParamType(p)!=lrc::foundation::ParamType::String)continue;
            const char* key=definition.ParamName(p);
            if(key && std::strcmp(key,"node")==0)mask->nodes.Add(definition.GetStr(p));
        }
        masks.push_back(std::move(mask));
    }
    for(int i=0;i<block.BlockCount();++i) {
        const auto& group=*block.GetBlock(i);if(!named(group,"AnimBlendNodeLeaf"))continue;
        std::shared_ptr<AnimResource> source;std::string filename;
        if(table) {
            const int index=group.GetInt("a2d_id",-1);
            if(index<0 || static_cast<std::size_t>(index)>=table->size())continue;
            source=(*table)[index];
            if(!source)throw std::invalid_argument("native graph dereferences a null external A2D resource");
        } else {
            const char* value=group.GetStr("a2d","");filename=value ? value : "";
            if(filename.empty()) {
                // 005AF37E exits before the mask-object cleanup loop. Keep
                // their resource ownership effects; reclaim host memory when
                // the graph dies instead of leaking it for the whole process.
                for(auto& mask:masks)if(mask->cached)abandonedMaskResources_.push_back(std::move(mask->cached));
                return reject(("a2d not defined for block #"+std::to_string(i)).c_str());
            }
            if(filename.size()>=2 && filename[0]=='.' && filename[1]=='/')
                filename=std::string(directory ? directory : "")+filename.substr(2);
            if(!cache)throw std::invalid_argument("filename graph loading requires an animation resource cache");
            source=cache->load(filename.c_str());if(!source)continue;
        }
        // 005AE551 clears per-mask cached resources before the next valid
        // group's leaves. Invalid IDs or failed file loads skip this step.
        for(auto& mask:masks)mask->cached.reset();
        for(int j=0;j<group.BlockCount();++j) {
            const auto& leaf=*group.GetBlock(j);const char* maskName=leaf.GetStr("apply_node_mask");
            if(!maskName) {createLeaf(leaf,source);continue;}
            NodeMask* selected=nullptr;
            for(auto& mask:masks)if(mask->name==maskName) {selected=mask.get();break;}
            if(!selected)continue;
            if(!selected->cached) {
                if(table)selected->cached=std::make_shared<AnimResource>(source,selected->nodes);
                else selected->cached=cache->loadMasked(filename.c_str(),selected->nodes);
            }
            createLeaf(leaf,selected->cached);
        }
    }
    // All temporary masks and their resource references are gone before the
    // controller factories run or root resolution can fail.
    masks.clear();
    for(int i=0;i<block.BlockCount();++i) {
        const auto& group=*block.GetBlock(i);
        if(!named(group,"AnimBlendCtrl") || !group.GetBool("use",1))continue;
        for(int j=0;j<group.BlockCount();++j)createController(*group.GetBlock(j));
    }
    const char* rootName=block.GetStr("root");
    if(!rootName)return reject("'root' not defined!");
    auto root=find(rootName);
    if(!root)return reject((std::string("root node '")+rootName+"' not found!").c_str());
    setRoot(std::move(root));return true;
}
} // namespace dagor::animation
