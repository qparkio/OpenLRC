#include "dtx_files.h"
#include "foundation_string_replace.h"
#include "resource_paths.h"
#include <cstring>

namespace lrc::textures {
namespace {
namespace paths = foundation::paths;
bool TagEnd(char c) { return c == '_' || c == '.'; }
std::uint32_t AddressMode(char c) {
    switch(c) {
    case 'm': case 'M': return 2;
    case 'c': case 'C': return 3;
    case 'b': case 'B': return 4;
    default: return 1;
    }
}
void Report(DtxFileRuntime& runtime, DtxFileFailure failure, const char* name,
        std::uint32_t bytes = 0, const char* error = nullptr) {
    if(runtime.report) runtime.report(runtime.diagnosticContext, failure, name, bytes, error);
}
const char* LastError(DtxFileRuntime& runtime) {
    auto* driver = runtime.textures.hdr.driver;
    return driver->methods->LastError(driver);
}
void ReleaseBuffer(DtxFileRuntime& runtime, void* buffer) {
    auto& allocator = runtime.textures.hdr.temporaryAllocator;
    allocator.release(allocator.context, buffer);
}
}

std::string CanonicalDdsFilename(const char* name) {
    const auto parts = paths::Split(name);
    auto delimiter = parts.second.find('@');
    if(delimiter == std::string::npos) delimiter = parts.second.find('.');
    if(delimiter == std::string::npos) return name ? name : "";
    const auto filename = parts.second.substr(0, delimiter) + ".dds";
    return paths::Join(parts.first.c_str(), filename.c_str());
}
std::uint16_t DtxFilenameHexDigit(std::uint8_t c) noexcept {
    if(c >= '0' && c <= '9') return c - '0';
    if(c >= 'A' && c <= 'F') return c - 'A' + 10;
    if(c >= 'a' && c <= 'f') return c - 'a' + 10;
    return 0;
}
bool ReadDtxFilenameMetadata(DtxMetadata& metadata, const char* name) {
    const auto filename = paths::Split(name).second;
    const auto tag = filename.find('@');
    if(tag == std::string::npos) return false;
    std::size_t cursor = tag + 1;
    const auto current = [&]() {
        // The native parser can read beyond NUL in an unfinished tag. That
        // undefined memory domain has no portable filename interpretation.
        if(cursor > filename.size()) throw foundation::StreamError("DTX filename tag reads beyond its terminator");
        return filename[cursor];
    };
    metadata.addressU = metadata.addressV = 1;
    if(current() == 'a' || current() == 'A') {
        ++cursor;
        if(!TagEnd(current())) {
            metadata.addressU = metadata.addressV = AddressMode(current());
            ++cursor;
        }
        if(!TagEnd(current())) { metadata.addressV = AddressMode(current()); ++cursor; }
    }
    if(current() == '_') ++cursor;
    metadata.highQualitySkip = 0;
    metadata.mediumQualitySkip = 1;
    metadata.lowQualitySkip = 2;
    if(current() == 'q' || current() == 'Q') {
        ++cursor;
        std::uint16_t* fields[] = {&metadata.highQualitySkip, &metadata.mediumQualitySkip, &metadata.lowQualitySkip};
        for(auto* field : fields) {
            if(TagEnd(current())) break;
            *field = DtxFilenameHexDigit(static_cast<std::uint8_t>(current()));
            ++cursor;
        }
    }
    return true;
}
std::string ResolveDtxFilename(const char* name, foundation::FileSystemRegistry& files,
        foundation::ContainerAllocator& allocator) {
    foundation::StringBuffer candidate(allocator);
    candidate.Assign(name);
    if(!candidate.Length() || (!candidate.EndsWith(".dds", allocator) && !candidate.EndsWith(".dtx", allocator)))
        return candidate.CStr();
    if(files.Exists(candidate.CStr(), 0x10)) return candidate.CStr();
    candidate.Assign(CanonicalDdsFilename(name).c_str());
    if(files.Exists(candidate.CStr(), 0x10)) return candidate.CStr();
    foundation::StringBuffer dds(allocator), dtx(allocator);
    dds.Assign(".dds"); dtx.Assign(".dtx");
    foundation::ReplaceAll(candidate, dds, dtx, allocator);
    if(files.Exists(candidate.CStr(), 0x10)) return candidate.CStr();
    const auto directory = paths::Directory(candidate.CStr());
    const auto pattern = paths::Join(directory.c_str(), (paths::FileStem(candidate.CStr()) + "@*.dds").c_str());
    foundation::FileSearch search;
    std::string result;
    if(files.FindFirst(pattern.c_str(), 0, &search))
        result = paths::Join(directory.c_str(), reinterpret_cast<const char*>(search.backendData.data() + 4));
    files.FindClose(search);
    return result;
}

dx9::TextureResourceRecord* ReadDdsFile(DtxLoadResult& out, DtxFileRuntime& runtime, const char* name) {
    out.texture = nullptr;
    auto* handle = runtime.files.Open(ResolveDtxFilename(name, runtime.files, runtime.strings).c_str(), 0x11);
    if(!handle) {
        if(out.fatalOnError) Report(runtime, DtxFileFailure::Open, name);
        return nullptr;
    }
    const auto bytes = runtime.files.GetSize(*handle);
    auto& allocator = runtime.textures.hdr.temporaryAllocator;
    void* buffer = allocator.allocate(allocator.context, static_cast<std::uint32_t>(bytes));
    if(!buffer) {
        runtime.files.Close(handle);
        if(out.fatalOnError) Report(runtime, DtxFileFailure::Allocation, name, static_cast<std::uint32_t>(bytes));
        return nullptr;
    }
    const auto read = foundation::ReadFile(*handle, buffer, bytes);
    runtime.files.Close(handle);
    if(read != bytes) {
        ReleaseBuffer(runtime, buffer);
        if(out.fatalOnError) Report(runtime, DtxFileFailure::ShortRead, name);
        return nullptr;
    }
    auto* driver = runtime.textures.hdr.driver;
    out.texture = driver->methods->CreateDds(driver, buffer, static_cast<std::uint32_t>(bytes), out.flags, out.levels, out.quality);
    ReleaseBuffer(runtime, buffer);
    if(!out.texture) {
        LastError(runtime);
        if(out.fatalOnError) Report(runtime, DtxFileFailure::CreateTexture, name, 0, LastError(runtime));
    }
    return out.texture;
}
void LoadDdsFile(DtxLoadResult& out, DtxFileRuntime& runtime, const char* name,
        std::uint32_t flags, std::int32_t levels, std::int32_t quality, std::uint8_t fatal) {
    out.texture = nullptr; InitializeDtxMetadata(out.metadata);
    out.flags = flags; out.levels = levels; out.quality = quality; out.fatalOnError = fatal; out.software = 0;
    ReadDdsFile(out, runtime, name);
}
void LoadDtxFile(DtxLoadResult& out, DtxFileRuntime& runtime, const char* name,
        std::uint32_t flags, std::int32_t levels, std::uint8_t fatal) {
    out.texture = nullptr; InitializeDtxMetadata(out.metadata);
    out.flags = flags; out.levels = levels; out.quality = 0; out.fatalOnError = fatal; out.software = 0;
    auto resolved = ResolveDtxFilename(name, runtime.files, runtime.strings);
    DtxMetadata metadata; InitializeDtxMetadata(metadata);
    std::uint32_t fourCc = 0;
    auto* handle = runtime.files.Open(resolved.c_str(), 1);
    resources::SetResourceLoadingSource(runtime.textures.loading, "../..\\prog/engine/core\\dtx_load.cpp", 0x43c);
    if(handle) {
        foundation::SeekFile(*handle, 0x54, 0);
        foundation::ReadFile(*handle, &fourCc, 4);
        for(auto& c : resolved) if(c >= 'A' && c <= 'Z') c += 'a' - 'A';
        foundation::StringBuffer lowercase(runtime.strings); lowercase.Assign(resolved.c_str());
        if(lowercase.EndsWith(".dds", runtime.strings)) ReadDtxFilenameMetadata(metadata, resolved.c_str());
        else {
            foundation::SeekFile(*handle, -36, 2);
            foundation::ReadFile(*handle, &metadata, 32);
        }
        runtime.files.Close(handle);
    }
    if(!(metadata.addressU & 7)) metadata.addressU = 1;
    if(!(metadata.addressV & 7)) metadata.addressV = metadata.addressU;
    const auto quality = runtime.textures.defaultQuality;
    const auto skip = quality == 2 ? metadata.lowQualitySkip : quality == 1 ? metadata.mediumQualitySkip : metadata.highQualitySkip;
    DtxLoadResult nested;
    // Preserve the original caller's ordering. It supplies the selected skip
    // as DDS flags, the outer flags as levels, and the outer levels as skip.
    LoadDdsFile(nested, runtime, resolved.c_str(), skip, static_cast<std::int32_t>(out.flags), out.levels, out.fatalOnError);
    out.texture = nested.texture;
    if(out.texture) {
        if(fourCc == 0x74) Report(runtime, DtxFileFailure::HighPrecisionDds, name);
        auto* methods = static_cast<const DtxTextureMethods*>(out.texture->methods);
        methods->SetAddressU(out.texture, metadata.addressU);
        methods = static_cast<const DtxTextureMethods*>(out.texture->methods);
        methods->SetAddressV(out.texture, metadata.addressV);
    } else if(out.fatalOnError) Report(runtime, DtxFileFailure::Load, name);
}

} // namespace lrc::textures
