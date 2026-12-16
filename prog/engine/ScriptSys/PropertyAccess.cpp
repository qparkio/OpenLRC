#include "PropertyAccess.h"
#include "../recovery/foundation_dobject.h"
#include "../recovery/foundation_datablock.h"
#include <cstring>

namespace dagor::script {
PropertyCache::~PropertyCache() noexcept(false) { reset(nullptr, nullptr); }
void PropertyCache::reset(PropertyAccess* property, lrc::foundation::DObject* owner) {
    if (owner) owner->AddRef();
    auto* previous = owner_;
    property_ = property; owner_ = owner;
    if (previous) previous->Release();
}
int PropertyAccess::find(const char* wanted) const {
    if (!wanted) return -1;
    const int size=count();
    for(int i=0;i<size;++i) {
        const char* candidate=name(i);
        if(candidate && std::strcmp(candidate,wanted)==0) return i;
    }
    return -1;
}
void PropertyAccess::load(const lrc::foundation::DataBlock& block) {
    using lrc::foundation::ParamType;
    const int parameters = block.ParamCount();
    for (int parameter = 0; parameter < parameters; ++parameter) {
        const int index = find(block.ParamName(parameter));
        if (index < 0) continue;
        // Native dispatch is on the stored DataBlock type, not type(index).
        // Setters may reject the value; their return values are ignored here.
        switch (block.GetParamType(parameter)) {
        case ParamType::String: (void)setString(index, block.GetStr(parameter)); break;
        case ParamType::Int: (void)setInteger(index, block.GetInt(parameter)); break;
        case ParamType::Real: (void)setReal(index, block.GetReal(parameter)); break;
        case ParamType::Bool: (void)setBoolean(index, block.GetBool(parameter) != 0); break;
        case ParamType::Point3: {
            const auto value = block.GetPoint3(parameter);
            (void)setVector(index, {value.x, value.y, value.z}); break;
        }
        case ParamType::Color: {
            const auto c = block.GetColor(parameter);
            const std::uint32_t packed = std::uint32_t(c.b) | (std::uint32_t(c.g) << 8) |
                (std::uint32_t(c.r) << 16) | (std::uint32_t(c.a) << 24);
            (void)setColor(index, packed); break;
        }
        default: break;
        }
    }
    // The original snapshots this count after the parameter setters ran.
    const int children = block.BlockCount();
    for (int index = 0; index < children; ++index)
        if (const auto* child = block.GetBlock(index)) (void)loadChild(*child);
}
bool PropertyAccess::loadChild(const lrc::foundation::DataBlock& block) {
    const int index = find(block.BlockName());
    if (index < 0 || type(index) != PropertyType::Object) return false;
    auto* child = getObject(index);
    if (!child) return false;
    child->load(block);
    return true;
}
} // namespace dagor::script
