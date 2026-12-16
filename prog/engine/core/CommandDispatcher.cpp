#include "CommandDispatcher.h"
#include "../recovery/foundation.h"
#include <cstring>

namespace lrc::console {
namespace {

// This local Tab<char*> owns only its pointer storage, not its tokens.
class Arguments {
public:
    explicit Arguments(foundation::ContainerAllocator& allocator) : allocator_(allocator) {}
    ~Arguments() {
        if (storage_.data) allocator_.release(allocator_.context, storage_.data);
    }

    void Append(char* token) {
        if (storage_.count + 1 > storage_.capacity) {
            const auto bytes = static_cast<std::uint32_t>((storage_.count + 8) / 8 * 8) * 4;
            auto* next = static_cast<unsigned char*>(
                allocator_.reallocate(allocator_.context, storage_.data, bytes));
            const auto size = allocator_.getSize(allocator_.context, next);
            if (!next) {
                foundation::InsertRecords(storage_, allocator_, storage_.count, 1, 4, &token, 8);
                return;
            }
            storage_.capacity = static_cast<std::int32_t>(size >> 2);
            storage_.data = next;
        }
        reinterpret_cast<char**>(storage_.data)[storage_.count++] = token;
    }

    std::int32_t Count() const noexcept { return storage_.count; }
    char* const* Data() const noexcept { return reinterpret_cast<char**>(storage_.data); }

private:
    foundation::RawStorage storage_;
    foundation::ContainerAllocator& allocator_;
};

void* AllocateString(void* context, std::size_t bytes) {
    auto& allocator = *static_cast<foundation::ContainerAllocator*>(context);
    return allocator.allocate(allocator.context, static_cast<std::uint32_t>(bytes));
}

} // namespace

CommandDispatcher::CommandDispatcher(ProcessorRegistry& processors,
    foundation::ContainerAllocator*& temporaryAllocator, Output output) noexcept
    : processors_(processors), temporaryAllocator_(temporaryAllocator), output_(output) {}

std::uint32_t CommandDispatcher::Execute(const char* command) {
    static_assert(sizeof(char*) == 4, "Native console arguments use x86 pointer slots");
    if (!command || !*command) return 0;
    char* copy = foundation::DuplicateString(command, {temporaryAllocator_, AllocateString});
    // Duplication may change the global allocator through its callback.
    Arguments arguments(*temporaryAllocator_);
    for (char* token = std::strtok(copy, " \t\r\n"); token;
         token = std::strtok(nullptr, " \t\r\n")) {
        arguments.Append(token);
    }
    arguments.Append(nullptr);
    // The native whitespace-only path leaks copy. Preserving it also covers
    // an argument table that failed to retain enough entries after allocation.
    if (arguments.Count() < 2) return 0;

    std::uint32_t result = 0;
    for (std::int32_t index = 0; index < processors_.Count(); ++index) {
        auto* processor = processors_.At(index);
        result = processor->command(*processor, arguments.Data(), arguments.Count() - 1);
        if (static_cast<std::uint8_t>(result)) break;
    }
    temporaryAllocator_->release(temporaryAllocator_->context, copy);
    if (!static_cast<std::uint8_t>(result))
        output_.formatString(output_.context, "\nunknown command: '%s'", command);
    return result;
}

} // namespace lrc::console
