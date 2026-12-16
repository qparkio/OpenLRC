#include "GameDataBlockFiles.h"
#include "GameFoundationBridge.h"
#include <cstdio>
#include <cstring>

namespace lrc::game {
namespace {
void writeText(foundation::ByteOutput& output, const char* text) {
    if (text && *text) output.Write(text, static_cast<std::int32_t>(std::strlen(text)));
}
void indent(foundation::ByteOutput& output, std::int32_t spaces) {
    while (spaces >= 8) { output.Write("        ", 8); spaces -= 8; }
    while (spaces >= 2) { output.Write("  ", 2); spaces -= 2; }
    while (spaces > 0) { output.Write(" ", 1); --spaces; }
}
// The original calls the linked CRT sprintf for these scalar conversions.
// Preserve its format strings and float-to-double argument promotion rather
// than using the unrelated Dagor String::printf implementation.
template<class... Arguments>
void number(foundation::ByteOutput& output, const char* format, Arguments... arguments) {
    char text[256];
    std::sprintf(text, format, arguments...);
    writeText(output, text);
}
void quoted(foundation::ByteOutput& output, const char* text) {
    output.Write("\"", 1);
    if (!text) text = "";
    for (; *text; ++text) {
        switch (*text) {
        case '~': output.Write("~~", 2); break;
        case '"': output.Write("~\"", 2); break;
        case '\r': output.Write("~r", 2); break;
        case '\n': output.Write("~n", 2); break;
        case '\t': output.Write("~t", 2); break;
        default: output.Write(text, 1); break;
        }
    }
    output.Write("\"", 1);
}
struct FileLease {
    foundation::FileSystemRegistry& files;
    foundation::FileHandle* handle;
    ~FileLease() { if (handle) files.Close(handle); }
    void Close() { if (handle) { files.Close(handle); handle = nullptr; } }
};
}

const char* GameFileExtension(const char* path) noexcept {
    if (!path) return nullptr;
    auto at = static_cast<std::int32_t>(std::strlen(path)) - 1;
    for (; at >= 0; --at) {
        if (path[at] == '.') return path + at;
        if (path[at] == '\\' || path[at] == '/' || path[at] == ':') break;
    }
    return nullptr;
}
void WriteGameDataBlockText(const foundation::DataBlock& block,
    foundation::ByteOutput& output, std::int32_t depth) {
    const auto spaces = static_cast<std::int32_t>(static_cast<std::uint32_t>(depth) * 2u);
    for (std::int32_t index = 0; index < block.ParamCount(); ++index) {
        indent(output, spaces);
        writeText(output, block.ParamName(index));
        switch (block.GetParamType(index)) {
        case foundation::ParamType::String:
            output.Write(":t=", 3); quoted(output, block.GetStr(index)); break;
        case foundation::ParamType::Int:
            output.Write(":i=", 3); number(output, "%d", block.GetInt(index)); break;
        case foundation::ParamType::Real:
            output.Write(":r=", 3); number(output, "%g", static_cast<double>(block.GetReal(index))); break;
        case foundation::ParamType::Point2: {
            output.Write(":p2=", 4); const auto value = block.GetPoint2(index);
            number(output, "%g, %g", static_cast<double>(value.x), static_cast<double>(value.y)); break;
        }
        case foundation::ParamType::Point3: {
            output.Write(":p3=", 4); const auto value = block.GetPoint3(index);
            number(output, "%g, %g, %g", static_cast<double>(value.x), static_cast<double>(value.y),
                   static_cast<double>(value.z)); break;
        }
        case foundation::ParamType::Point4: {
            output.Write(":p4=", 4); const auto value = block.GetPoint4(index);
            number(output, "%g, %g, %g, %g", static_cast<double>(value.x), static_cast<double>(value.y),
                   static_cast<double>(value.z), static_cast<double>(value.w)); break;
        }
        case foundation::ParamType::IPoint2: {
            output.Write(":ip2=", 5); const auto value = block.GetIPoint2(index);
            number(output, "%d, %d", value.x, value.y); break;
        }
        case foundation::ParamType::IPoint3: {
            output.Write(":ip3=", 5); const auto value = block.GetIPoint3(index);
            number(output, "%d, %d, %d", value.x, value.y, value.z); break;
        }
        case foundation::ParamType::Bool:
            output.Write(":b=", 3); number(output, "%s", block.GetBool(index) ? "yes" : "no"); break;
        case foundation::ParamType::Color: {
            output.Write(":c=", 3); const auto value = block.GetColor(index);
            number(output, "%d, %d, %d, %d", static_cast<int>(value.r), static_cast<int>(value.g),
                   static_cast<int>(value.b), static_cast<int>(value.a)); break;
        }
        case foundation::ParamType::Matrix: {
            output.Write(":m=", 3); const auto value = block.GetMatrix(index);
            number(output, "[[%g, %g, %g] [%g, %g, %g] [%g, %g, %g] [%g, %g, %g]]",
                static_cast<double>(value.m[0]), static_cast<double>(value.m[1]), static_cast<double>(value.m[2]),
                static_cast<double>(value.m[3]), static_cast<double>(value.m[4]), static_cast<double>(value.m[5]),
                static_cast<double>(value.m[6]), static_cast<double>(value.m[7]), static_cast<double>(value.m[8]),
                static_cast<double>(value.m[9]), static_cast<double>(value.m[10]), static_cast<double>(value.m[11]));
            break;
        }
        default: break;
        }
        output.Write("\r\n", 2);
    }
    if (block.ParamCount() && block.BlockCount()) {
        indent(output, spaces);
        output.Write("\r\n", 2);
    }
    for (std::int32_t index = 0; index < block.BlockCount(); ++index) {
        const auto* child = block.GetBlock(index);
        if (!child) continue;
        indent(output, spaces);
        writeText(output, child->BlockName());
        output.Write("{\r\n", 3);
        WriteGameDataBlockText(*child, output, static_cast<std::int32_t>(static_cast<std::uint32_t>(depth) + 1u));
        indent(output, spaces);
        output.Write("}\r\n", 3);
        if (index != block.BlockCount() - 1) output.Write("\r\n", 2);
    }
}
bool SaveGameDataBlockText(const foundation::DataBlock& block, const char* path) {
    auto& files = GameFoundationBridge::Required().Files();
    FileLease lease{files, files.Open(path, 0x16)};
    if (!lease.handle) return false;
    foundation::FileOutput output(lease.handle);
    WriteGameDataBlockText(block, output, 0);
    lease.Close(); //0068581c closes before the stream's borrowed-handle dtor.
    return true;
}
bool SaveGameDataBlockBinary(const foundation::DataBlock& block, const char* path) {
    auto& files = GameFoundationBridge::Required().Files();
    foundation::FileHandle descriptor{nullptr, 0};
    foundation::FileOutput output(&descriptor);
    FileLease lease{files, files.Open(path, 0x16)};
    if (!lease.handle) return false;
    descriptor = *lease.handle;
    block.SaveBinary(output);
    lease.Close();
    return true;
}
}
