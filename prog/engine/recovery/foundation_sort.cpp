#include "foundation_sort.h"
#include <cstring>
#include <vector>

namespace lrc::foundation {
namespace {
class NativePartition {
public:
    NativePartition(std::uint32_t stride, RecordCompare compare, void* context)
        : stride_(stride), compare_(compare), context_(context), temporary_(stride) {}
    void Sort(std::uint8_t* data, std::int32_t count) {
        while (count > 1) {
            Swap(data, data + std::size_t(count / 2) * stride_);
            std::int32_t left = 1, right = count;
            while (left < right) {
                if (compare_(context_, data + std::size_t(left) * stride_, data) <= 0) ++left;
                else {
                    --right;
                    while (left < right && compare_(context_, data + std::size_t(right) * stride_, data) >= 0)
                        --right;
                    // Even left==right follows the native three-copy swap.
                    Swap(data + std::size_t(left) * stride_, data + std::size_t(right) * stride_);
                }
            }
            --left;
            Swap(data, data + std::size_t(left) * stride_);
            const auto rightCount = count - right;
            if (left < 2) { data += std::size_t(right) * stride_; count = rightCount; }
            else if (rightCount < 2) count = left;
            else {
                Sort(data, left);
                data += std::size_t(right) * stride_;
                count = rightCount;
            }
        }
    }
private:
    void Swap(std::uint8_t* a, std::uint8_t* b) {
        std::memcpy(temporary_.data(), a, stride_);
        std::memmove(a, b, stride_);
        std::memcpy(b, temporary_.data(), stride_);
    }
    std::uint32_t stride_;
    RecordCompare compare_;
    void* context_;
    std::vector<std::uint8_t> temporary_;
};
}
void SortRecords(void* records, std::int32_t count, std::uint32_t stride,
                 RecordCompare compare, void* context) {
    if (!records || count < 2 || !stride || !compare) return;
    // Native scratch storage is global and allocator-backed. A local owning
    // scratch vector makes that storage boundary explicit; partition and
    // comparator-call order still match the original instructions.
    NativePartition(stride, compare, context).Sort(static_cast<std::uint8_t*>(records), count);
}
const void* FindRecord(const void* key, const void* records, std::int32_t count,
                      std::uint32_t stride, RecordCompare compare, void* context) {
    if (!key || !records || count <= 0) return nullptr;
    const auto* data = static_cast<const std::uint8_t*>(records);
    if (!compare) {
        for (std::int32_t i = 0; i < count; ++i)
            if (!std::memcmp(key, data + std::size_t(i) * stride, stride)) return data + std::size_t(i) * stride;
        return nullptr;
    }
    std::int32_t low = 0, high = count - 1;
    int order = compare(context, key, data);
    if (!order) return data;
    if (order < 0) return nullptr;
    const auto* end = data + std::size_t(high) * stride;
    order = compare(context, key, end);
    if (!order) return end;
    if (order > 0) return nullptr;
    while (low <= high) {
        const auto middle = low + (high - low) / 2;
        const auto* candidate = data + std::size_t(middle) * stride;
        order = compare(context, key, candidate);
        if (!order) return candidate;
        if (middle == low) return nullptr;
        if (order < 0) high = middle;
        else low = middle;
    }
    return nullptr;
}
}
