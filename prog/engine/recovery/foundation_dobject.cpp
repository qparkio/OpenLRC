#include "foundation_dobject.h"
#include <cstring>
#include <limits>
#include <new>

namespace lrc::foundation {
DObjectRegistry::DObjectRegistry(ObjectRegistryAllocator& allocator)
    : allocator_(&allocator), requestedAllocator_(&allocator) {}
DObjectRegistry::~DObjectRegistry() {
    if (objects_) allocator_->release(allocator_->context, objects_);
}
void DObjectRegistry::Register(DObject* object) {
    // Each native constructor asks for the current temporary allocator. If
    // it changed, migrate only the occupied slot range, including holes.
    if (requestedAllocator_ != allocator_) {
        if (!objects_) allocator_ = requestedAllocator_;
        else {
            auto* replacement = static_cast<DObject**>(requestedAllocator_->allocate(
                requestedAllocator_->context, count_ * sizeof(DObject*)));
            const auto bytes = requestedAllocator_->size(requestedAllocator_->context, replacement);
            if (replacement) {
                std::memcpy(replacement, objects_, count_ * sizeof(DObject*));
                allocator_->release(allocator_->context, objects_);
                objects_ = replacement;
                capacity_ = bytes / sizeof(DObject*);
                allocator_ = requestedAllocator_;
            }
            // Native failed migration keeps using the previous allocator.
        }
    }
    for (std::size_t slot = 0; slot < count_; ++slot) {
        if (!objects_[slot]) { objects_[slot] = object; return; }
    }
    if (count_ == capacity_) {
        if (count_ > std::numeric_limits<std::size_t>::max() / sizeof(DObject*) - 1000)
            throw std::length_error("DObject registry size overflow");
        const auto requested = (count_ / 1000 + 1) * 1000;
        auto* replacement = static_cast<DObject**>(allocator_->reallocate(
            allocator_->context, objects_, requested * sizeof(DObject*)));
        const auto bytes = allocator_->size(allocator_->context, replacement);
        if (replacement) {
            objects_ = replacement;
            capacity_ = bytes / sizeof(DObject*);
        } else {
            // 00796D70 fallback after the first +20 realloc fails: allocate,
            // preserve the existing prefix, then release old storage.
            replacement = static_cast<DObject**>(allocator_->allocate(
                allocator_->context, requested * sizeof(DObject*)));
            const auto allocated = allocator_->size(allocator_->context, replacement);
            // Native Tab fallback returns -1; this constructor ignores that
            // return and leaves the object alive but absent from the registry.
            if (!replacement) return;
            if (count_) std::memcpy(replacement, objects_, count_ * sizeof(DObject*));
            if (objects_) allocator_->release(allocator_->context, objects_);
            objects_ = replacement;
            capacity_ = allocated / sizeof(DObject*);
        }
    }
    objects_[count_++] = object;
}
void DObjectRegistry::Unregister(DObject* object) {
    for (std::size_t slot = 0; slot < count_; ++slot) {
        if (objects_[slot] == object) { objects_[slot] = nullptr; break; }
    }
}
DObject::DObject(DObjectRegistry& registry) : registry_(registry) { registry_.Register(this); }
DObject::~DObject() noexcept(false) {
    registry_.Unregister(this);
    if (references_ != 0) throw DObjectError("Attempt to destroy DObject with nonzero ref_count");
}
void DObject::AddRef() {
    if (flags_ & 1) ClassName();
    references_ = static_cast<std::int32_t>(static_cast<std::uint32_t>(references_) + 1);
}
void DObject::Release() {
    if (references_ == 0) {
        ClassName();
        throw DObjectError("ref_count already 0");
    }
    if (flags_ & 1) ClassName();
    references_ = static_cast<std::int32_t>(static_cast<std::uint32_t>(references_) - 1);
    if (references_ <= 0) {
        if (flags_ & 1) ClassName();
        DeleteThis();
    }
}
void DObject::EnableReferenceTrace() {
    if (!(flags_ & 1)) ClassName();
    flags_ |= 1;
}
void DObject::DisableReferenceTrace() {
    if (flags_ & 1) ClassName();
    flags_ &= ~std::uint32_t(1);
}
bool DObject::IsClass(std::uint32_t id) const noexcept { return id == 1; }
const char* DObject::ClassName() const { return "DObject"; }
void DObject::DeleteThis() { delete this; }
}
