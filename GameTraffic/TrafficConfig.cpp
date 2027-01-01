#include "TrafficConfig.h"

#include <cerrno>
#include <cmath>
#include <cstdint>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <limits>
#include <set>
#include <stdexcept>
#include <utility>

namespace {
namespace fs = std::filesystem;

struct Param { std::string name, type, value; };
struct Block {
    std::string name;
    std::vector<Param> params;
    std::vector<Block> children;
};

enum class TokenKind { Word, String, Punctuation, Newline, End };
struct Token { TokenKind kind; std::string text; };

// Dagor paths use backslashes literally ("traffic\trace1_1.rff"). In
// particular, do not decode \t/\n as C string escapes when reading a BLK.
class Lexer {
    const std::string& source;
    size_t offset = 0;
public:
    explicit Lexer(const std::string& text) : source(text) {}
    Token Next() {
        while (offset < source.size()) {
            const char c = source[offset];
            if (c == ' ' || c == '\t' || c == '\r') { ++offset; continue; }
            if (c == '\n') { ++offset; return {TokenKind::Newline, "\n"}; }
            if (c == '/' && offset + 1 < source.size() && source[offset + 1] == '/') {
                offset += 2;
                while (offset < source.size() && source[offset] != '\n') ++offset;
                continue;
            }
            if (c == '/' && offset + 1 < source.size() && source[offset + 1] == '*') {
                const auto end = source.find("*/", offset + 2);
                if (end == std::string::npos) throw std::runtime_error("unterminated block comment");
                offset = end + 2;
                continue;
            }
            if (c == '"') {
                ++offset;
                std::string value;
                while (offset < source.size()) {
                    const char next = source[offset++];
                    if (next == '"') return {TokenKind::String, value};
                    if (next == '\\' && offset < source.size() && source[offset] == '"') {
                        value.push_back('"'); ++offset;
                    } else value.push_back(next);
                }
                throw std::runtime_error("unterminated quoted string");
            }
            if (c == '{' || c == '}' || c == ':' || c == '=' || c == ';' || c == ',') {
                ++offset; return {TokenKind::Punctuation, std::string(1, c)};
            }
            const auto begin = offset;
            while (offset < source.size()) {
                const char next = source[offset];
                if (next == ' ' || next == '\t' || next == '\r' || next == '\n' ||
                    next == '{' || next == '}' || next == ':' || next == '=' ||
                    next == ';' || next == ',' || next == '"' ||
                    (next == '/' && offset + 1 < source.size() &&
                        (source[offset + 1] == '/' || source[offset + 1] == '*'))) break;
                ++offset;
            }
            if (offset == begin) throw std::runtime_error("invalid DataBlock character");
            return {TokenKind::Word, source.substr(begin, offset - begin)};
        }
        return {TokenKind::End, ""};
    }
};

class Parser {
    Lexer lexer;
    Token token;
    void Next() { token = lexer.Next(); }
    void Expect(const char* value) {
        if (token.text != value) throw std::runtime_error(std::string("expected '") + value + "'");
        Next();
    }
    void Spacing() { while (token.kind == TokenKind::Newline || token.text == ";") Next(); }
    Block Body(bool nested, int depth) {
        if (depth > 32) throw std::runtime_error("DataBlock nesting limit");
        Block block;
        for (;;) {
            Spacing();
            if (token.kind == TokenKind::End) {
                if (nested) throw std::runtime_error("unterminated block");
                return block;
            }
            if (token.text == "}") {
                if (!nested) throw std::runtime_error("unexpected closing brace");
                Next(); return block;
            }
            if (token.kind != TokenKind::Word) throw std::runtime_error("expected field or block name");
            const std::string name = token.text;
            Next();
            while (token.kind == TokenKind::Newline) Next();
            if (token.text == "{") {
                Next();
                Block child = Body(true, depth + 1);
                child.name = name;
                block.children.push_back(std::move(child));
                continue;
            }
            Expect(":");
            if (token.kind != TokenKind::Word) throw std::runtime_error("expected field type");
            Param param{name, token.text, ""};
            Next(); Expect("=");
            while (token.kind != TokenKind::Newline && token.kind != TokenKind::End &&
                   token.text != ";" && token.text != "}") {
                if (token.text == "{" || token.text == "=" || token.text == ":")
                    throw std::runtime_error("invalid field value");
                if (!param.value.empty()) param.value += ' ';
                param.value += token.text;
                Next();
            }
            if (param.value.empty()) throw std::runtime_error("empty field value");
            block.params.push_back(std::move(param));
        }
    }
public:
    explicit Parser(const std::string& text) : lexer(text) { Next(); }
    Block Parse() { return Body(false, 0); }
};

std::string ReadText(const fs::path& path) {
    std::ifstream file(path, std::ios::binary | std::ios::ate);
    if (!file) throw std::runtime_error("cannot open " + path.string());
    const auto size = file.tellg();
    if (size < 0 || size > 4 * 1024 * 1024) throw std::runtime_error("DataBlock size limit");
    std::string text(static_cast<size_t>(size), '\0');
    file.seekg(0);
    if (size && !file.read(&text[0], size)) throw std::runtime_error("cannot read " + path.string());
    // An optional UTF-8 BOM is not part of the first block name.
    if (text.compare(0, 3, "\xEF\xBB\xBF") == 0) text.erase(0, 3);
    return text;
}

Block ReadBlock(const fs::path& path) {
    const std::string text = ReadText(path);
    return Parser(text).Parse();
}

const Block& Child(const Block& parent, const char* name) {
    const Block* match = nullptr;
    for (const auto& block : parent.children) if (block.name == name) {
        if (match) throw std::runtime_error(std::string("duplicate block ") + name);
        match = &block;
    }
    if (!match) throw std::runtime_error(std::string("missing block ") + name);
    return *match;
}

const Param& Field(const Block& block, const char* name, const char* type) {
    const Param* match = nullptr;
    for (const auto& param : block.params) if (param.name == name) {
        if (match) throw std::runtime_error(std::string("duplicate field ") + name);
        match = &param;
    }
    if (!match || match->type != type) throw std::runtime_error(std::string("missing or mistyped field ") + name);
    return *match;
}

float Real(const Param& value) {
    if (value.type != "r") throw std::runtime_error("expected real " + value.name);
    errno = 0;
    char* end = nullptr;
    const float number = std::strtof(value.value.c_str(), &end);
    if (errno == ERANGE || end == value.value.c_str() || *end || !std::isfinite(number))
        throw std::runtime_error("invalid real " + value.name);
    return number;
}
float Real(const Block& block, const char* name) { return Real(Field(block, name, "r")); }
int Integer(const Block& block, const char* name) {
    const Param& value = Field(block, name, "i");
    errno = 0;
    char* end = nullptr;
    const long number = std::strtol(value.value.c_str(), &end, 10);
    if (errno == ERANGE || end == value.value.c_str() || *end ||
        number < std::numeric_limits<int>::min() || number > std::numeric_limits<int>::max())
        throw std::runtime_error(std::string("invalid integer ") + name);
    return static_cast<int>(number);
}

const Param* OptionalField(const Block& block, const char* name) {
    const Param* found = nullptr;
    for (const auto& param : block.params) if (param.name == name) {
        if (found) throw std::runtime_error(std::string("duplicate field ") + name);
        found = &param;
    }
    return found;
}

TrafficRange Range(const Block& block, const char* name, TrafficRange fallback) {
    const Param* param = OptionalField(block, name);
    if (!param) return fallback;
    if (param->type != "p2") throw std::runtime_error(std::string("expected range ") + name);
    const auto comma = param->value.find(',');
    if (comma == std::string::npos || param->value.find(',', comma + 1) != std::string::npos)
        throw std::runtime_error(std::string("invalid range ") + name);
    auto parse = [&](std::string value) {
        const auto first = value.find_first_not_of(" \t\r");
        const auto last = value.find_last_not_of(" \t\r");
        if (first == std::string::npos) throw std::runtime_error(std::string("empty range ") + name);
        return Real(Param{name, "r", value.substr(first, last - first + 1)});
    };
    TrafficRange out{parse(param->value.substr(0, comma)), parse(param->value.substr(comma + 1))};
    if (out.minimum > out.maximum) throw std::runtime_error(std::string("reversed range ") + name);
    return out;
}

TrafficDriverConfig Driver(const Block& settings) {
    TrafficDriverConfig out;
    out.acceleration = Range(settings, "AccelRange", out.acceleration);
    out.deceleration = Range(settings, "DeAccelRange", out.deceleration);
    out.emergencyDeceleration = Range(settings, "SpecialDeAccelRange", out.emergencyDeceleration);
    out.speedVariation = Range(settings, "VelocityRndFactorRange", out.speedVariation);
    out.overtakePause = Range(settings, "TryOvertakePauseRange", out.overtakePause);
    out.waitingPause = Range(settings, "WaitingPauseRange", out.waitingPause);
    out.minimumGap = Range(settings, "MinDistRange", out.minimumGap);
    out.obstacleGap = Range(settings, "MinObstacleDistRange", out.obstacleGap);
    out.overtakePriority = Range(settings, "OvertakePriorityRange", out.overtakePriority);
    if (OptionalField(settings, "OvertakeType")) out.overtakeType = Integer(settings, "OvertakeType");
    if (OptionalField(settings, "ChangeLane")) {
        const int value = Integer(settings, "ChangeLane");
        if (value != 0 && value != 1) throw std::runtime_error("invalid ChangeLane");
        out.changeLane = value != 0;
    }
    if (out.acceleration.minimum <= 0 || out.acceleration.maximum > 50 ||
        out.deceleration.maximum >= 0 || out.deceleration.minimum < -100 ||
        out.emergencyDeceleration.maximum >= 0 || out.emergencyDeceleration.minimum < -100 ||
        out.speedVariation.minimum < -100 || out.speedVariation.maximum > 100 ||
        out.overtakePause.minimum < 0 || out.overtakePause.maximum > 3600 ||
        out.waitingPause.minimum < 0 || out.waitingPause.maximum > 3600 ||
        out.minimumGap.minimum < 0 || out.minimumGap.maximum > 100 ||
        out.obstacleGap.minimum < 0 || out.obstacleGap.maximum > 200 ||
        out.overtakePriority.minimum < 0 || out.overtakePriority.maximum > 1 ||
        out.overtakeType < 0 || out.overtakeType > 2)
        throw std::runtime_error("invalid traffic driver settings");
    return out;
}

fs::path Absolute(const char* path) {
    if (!path || !*path) throw std::runtime_error("empty configuration filename");
    return fs::absolute(fs::path(path)).lexically_normal();
}

TrafficPoliceSteering PoliceSteering(const Block& settings) {
    TrafficPoliceSteering out;
    auto number=[](const Block& block,const char* name,float fallback) {
        const auto* field=OptionalField(block,name);
        const float value=field ? Real(*field) : fallback;
        if (value<0 || value>10000) throw std::runtime_error(std::string("invalid police setting ")+name);
        return value;
    };
    out.mass=number(settings,"Mass",out.mass);
    out.maxForce=number(settings,"MaxForce",out.maxForce);
    out.maxAngularAcceleration=number(settings,"MaxAngularAccel",out.maxAngularAcceleration);
    out.radius=number(settings,"Radius",out.radius);
    if (out.mass<=0 || out.maxForce<=0 || out.radius<=0) throw std::runtime_error("invalid police steering limits");
    const std::pair<const char*,TrafficPoliceBehavior*> blocks[]={
        {"BhWander",&out.wander},{"BhSeparation",&out.separation},{"BhCohesion",&out.cohesion},
        {"BhAvoidObstacle",&out.avoid},{"BhThrust",&out.thrust},{"BhBrake",&out.brake},
        {"BhPath",&out.path},{"BhWall",&out.wall},{"BhFlee",&out.flee},
        {"BhPursuit",&out.pursuit},{"BhArrival",&out.arrival},{"BhHinder",&out.hinder}};
    for (const auto& entry : blocks) {
        const Block* found=nullptr;
        for (const auto& block : settings.children) if (block.name==entry.first) {
            if (found) throw std::runtime_error("duplicate police behavior");
            found=&block;
        }
        if (!found) { entry.second->scale=0; continue; }
        auto& b=*entry.second;
        b.scale=number(*found,"Scale",0);
        b.minDistance=number(*found,"MinDist",b.minDistance);
        b.decelTime=number(*found,"DecelTime",b.decelTime);
        b.distance=number(*found,"Dist",b.distance); b.rate=number(*found,"Rate",b.rate);
        b.pointZone=number(*found,"PointZone",b.pointZone);
        b.zoneWidth=number(*found,"ZoneWidth",b.zoneWidth);
        b.zoneHeight=number(*found,"ZoneHeight",b.zoneHeight);
        b.zonePosition=number(*found,"ZonePos",b.zonePosition);
        if (OptionalField(*found,"OpenPath")) {
            const int value=Integer(*found,"OpenPath");
            if (value!=0 && value!=1) throw std::runtime_error("invalid police OpenPath");
            b.openPath=value!=0;
        }
        if (b.decelTime<=0) throw std::runtime_error("invalid police DecelTime");
        if (found->name=="BhWall") {
            out.sensors.clear();
            const auto& sensors=Child(*found,"Sensors");
            if (sensors.params.empty() || sensors.params.size()%2 || sensors.params.size()>64)
                throw std::runtime_error("invalid police wall sensors");
            auto point=[](const Param& p) {
                if (p.type!="p2") throw std::runtime_error("invalid wall sensor type");
                const auto comma=p.value.find(',');
                if (comma==std::string::npos) throw std::runtime_error("invalid wall sensor point");
                auto value=[](std::string s) {
                    const auto first=s.find_first_not_of(" \t\r"),last=s.find_last_not_of(" \t\r");
                    if (first==std::string::npos) throw std::runtime_error("empty wall sensor coordinate");
                    return Real(Param{"sensor","r",s.substr(first,last-first+1)});
                };
                return std::pair<float,float>{value(p.value.substr(0,comma)),value(p.value.substr(comma+1))};
            };
            for (size_t i=0;i<sensors.params.size();i+=2) {
                const auto a=point(sensors.params[i]),z=point(sensors.params[i+1]);
                if (std::hypot(z.first-a.first,z.second-a.second)<0.001f ||
                    std::max(std::fabs(z.first),std::fabs(z.second))>1000)
                    throw std::runtime_error("invalid wall sensor length");
                out.sensors.push_back({a.first,a.second,z.first,z.second});
            }
        }
    }
    return out;
}

std::string Lower(std::string text) {
    for (auto& c : text) if (c >= 'A' && c <= 'Z') c += 'a' - 'A';
    return text;
}

fs::path ResourceRoot(const fs::path& configPath) {
    for (auto path = configPath.parent_path(); !path.empty(); path = path.parent_path()) {
        if (Lower(path.filename().string()) == "resources") return path.parent_path();
        if (path == path.parent_path()) break;
    }
    // Custom fixture/config files outside resources/ use their own directory.
    return configPath.parent_path();
}

fs::path Resolve(const fs::path& root, const std::string& name) {
    const fs::path path(name);
    return (path.is_absolute() ? path : root / path).lexically_normal();
}

std::uint32_t ReadU32(std::ifstream& file) {
    unsigned char data[4];
    if (!file.read(reinterpret_cast<char*>(data), 4)) throw std::runtime_error("truncated GRP0 directory");
    return std::uint32_t(data[0]) | std::uint32_t(data[1]) << 8 |
        std::uint32_t(data[2]) << 16 | std::uint32_t(data[3]) << 24;
}

// GRP0 directory: magic, count, repeated {classId:u32, name:string8, offset:u32}.
// Native traffic cars are resources of class 0x0B801831. Only directory entries
// count; arbitrary occurrences in dependency lists or binary payloads do not.
std::set<std::string> NativeCarScenes(const fs::path& root) {
    std::set<std::string> scenes;
    const auto directory = root / "resources" / "ResGroups" / "cars";
    if (!fs::is_directory(directory)) throw std::runtime_error("missing native cars resource directory");
    for (const auto& entry : fs::recursive_directory_iterator(directory)) {
        if (!entry.is_regular_file() || Lower(entry.path().extension().string()) != ".grp") continue;
        std::ifstream file(entry.path(), std::ios::binary);
        char magic[4];
        if (!file.read(magic, 4) || std::string(magic, 4) != "GRP0") continue;
        const auto count = ReadU32(file);
        if (count > 65536) throw std::runtime_error("GRP0 resource count limit");
        for (std::uint32_t i = 0; i < count; ++i) {
            const auto type = ReadU32(file);
            unsigned char length = 0;
            if (!file.read(reinterpret_cast<char*>(&length), 1)) throw std::runtime_error("truncated GRP0 name");
            std::string name(length, '\0');
            if (length && !file.read(&name[0], length)) throw std::runtime_error("truncated GRP0 name");
            ReadU32(file);
            if (type == 0x0B801831) scenes.insert(name);
        }
    }
    return scenes;
}

bool Police(const TrafficModelConfig& model) {
    // TuazMent is authored as SPECIAL (3), although its scene is police. The
    // user's ambient-only requirement excludes it alongside the GAI models.
    return model.aiType == 7 || model.scene == "traffic2105_gai" ||
        model.scene == "traffic2110_gai" || model.scene == "traffic_uazment";
}

TrafficPopulationConfig Load(const fs::path& path, const fs::path& root, bool excludePolice) {
    const Block block = ReadBlock(path);
    const Block& roads = Child(block, "roads");
    const Block& objects = Child(block, "objects");
    const Block& models = Child(objects, "models");
    TrafficPopulationConfig out;
    out.configPath = path.string();
    out.map = Resolve(root, Field(roads, "map", "t").value).string();
    out.radius = Real(roads, "Radius");
    out.density = Real(roads, "Density");
    out.lodLow = Real(roads, "AILod_LOW");
    out.lodMiddle = Real(roads, "AILod_MIDDLE");
    out.lodHigh = Real(roads, "AILod_HIGH");
    out.poolSize = Integer(objects, "PoolSize");
    out.minActivate = Integer(objects, "MinActivateObjNum");
    out.initialState = Integer(objects, "State");
    out.randomSeed = Integer(objects, "RandomSeed");
    out.objectType = Field(objects, "ObjectType", "t").value;
    if (out.radius <= 0 || out.density < 0 || out.density > 1 || out.poolSize < 0 ||
        out.poolSize > 65536 || out.minActivate < 0 || out.minActivate > out.poolSize ||
        out.initialState < 0 || out.initialState > 2 || out.lodLow < 0 ||
        out.lodMiddle < 0 || out.lodHigh < 0)
        throw std::runtime_error("invalid population settings in " + path.string());
    if (!fs::is_regular_file(out.map)) throw std::runtime_error("missing road map " + out.map);
    if (out.objectType != "TCar" && out.objectType != "TPedestrian")
        throw std::runtime_error("unsupported population object type " + out.objectType);
    if (models.params.empty() || models.params.size() % 2 || !models.children.empty())
        throw std::runtime_error("models must contain ordered name/p pairs");
    const std::set<std::string> scenes = out.objectType == "TCar" ? NativeCarScenes(root) : std::set<std::string>{};
    for (size_t i = 0; i < models.params.size(); i += 2) {
        const Param& name = models.params[i];
        const Param& weight = models.params[i + 1];
        if (name.name != "name" || name.type != "t" || weight.name != "p")
            throw std::runtime_error("invalid ordered model name/p pair");
        TrafficModelConfig model;
        model.weight = Real(weight);
        if (model.weight < 0) throw std::runtime_error("negative model probability");
        const fs::path modelPath = Resolve(root, name.value);
        model.configPath = modelPath.string();
        const Block modelBlock = ReadBlock(modelPath);
        const Block& settings = Child(modelBlock, "settings");
        model.scene = Field(settings, "scene", "t").value;
        if (out.objectType == "TCar") {
            model.aiType = Integer(settings, "AIType");
            if (model.aiType < 0 || model.aiType > 7) throw std::runtime_error("invalid model AIType");
            model.isPolice = Police(model);
            if (!scenes.count(model.scene)) throw std::runtime_error("missing native car scene " + model.scene);
            if (!model.isPolice) model.driver = Driver(settings);
        } else if (!fs::is_regular_file(Resolve(root, model.scene))) {
            throw std::runtime_error("missing pedestrian animation " + model.scene);
        }
        if (model.weight > 0 && !(excludePolice && model.isPolice)) out.models.push_back(std::move(model));
    }
    if (out.models.empty()) throw std::runtime_error("population has no eligible models");
    return out;
}
} // namespace

bool LoadTrafficPopulationFile(const char* populationPath, TrafficPopulationConfig& out,
    std::string* error, bool excludePolice) {
    out = TrafficPopulationConfig{};
    if (error) error->clear();
    try {
        const fs::path path = Absolute(populationPath);
        out = Load(path, ResourceRoot(path), excludePolice);
        return true;
    } catch (const std::exception& exception) {
        if (error) *error = exception.what();
        return false;
    }
}

bool LoadTrafficPopulationConfig(const char* rootConfigPath, const char* populationKey,
    TrafficPopulationConfig& out, std::string* error) {
    out = TrafficPopulationConfig{};
    if (error) error->clear();
    try {
        if (!populationKey || (std::string(populationKey) != "ACBubble" && std::string(populationKey) != "APBubble"))
            throw std::runtime_error("unsupported population key");
        const fs::path path = Absolute(rootConfigPath);
        const fs::path root = ResourceRoot(path);
        const Block block = ReadBlock(path);
        const std::string target = Field(Child(block, "settings"), populationKey, "t").value;
        out = Load(Resolve(root, target), root, true);
        return true;
    } catch (const std::exception& exception) {
        if (error) *error = exception.what();
        return false;
    }
}

namespace {
std::vector<std::string> StaticFiles(const Block& controller, const fs::path& root) {
    const Block& statics = Child(controller, "statics");
    if (statics.params.empty() || statics.params.size() > 64 || !statics.children.empty())
        throw std::runtime_error("invalid traffic static list");

    std::vector<std::string> files;
    for (const auto& entry : statics.params) {
        if (entry.name != "name" || entry.type != "t")
            throw std::runtime_error("invalid traffic static reference");
        files.push_back(Resolve(root, entry.value).string());
    }
    return files;
}
}

bool LoadTrafficStaticFiles(const char* rootConfigPath, std::vector<std::string>& out,
    std::string* error) {
    out.clear();
    if (error) error->clear();
    try {
        const auto path = Absolute(rootConfigPath);
        const auto root = ResourceRoot(path);
        const auto block = ReadBlock(path);
        const auto controller = ReadBlock(Resolve(root,
            Field(Child(block, "settings"), "CollizionControl", "t").value));
        out = StaticFiles(controller, root);
        return true;
    } catch (const std::exception& exception) {
        if (error) *error = exception.what();
        return false;
    }
}

bool LoadTrafficPoliceConfig(const char* rootConfigPath, TrafficPoliceConfig& out,
    std::string* error) {
    out = TrafficPoliceConfig{};
    if (error) error->clear();
    try {
        const fs::path path = Absolute(rootConfigPath);
        const fs::path root = ResourceRoot(path);
        const Block block = ReadBlock(path);
        const fs::path controllerPath = Resolve(root,
            Field(Child(block, "settings"), "CollizionControl", "t").value);
        const Block controller = ReadBlock(controllerPath);
        const Block& police = Child(controller, "police");
        const auto scenes = NativeCarScenes(root);
        TrafficPoliceConfig loaded;
        loaded.configPath = controllerPath.string();
        loaded.raceMode = Integer(Child(block, "settings"), "RaceMode");
        loaded.minImpulse = Real(Child(controller, "settings"), "MinImpulse");
        if (loaded.minImpulse < 0) throw std::runtime_error("invalid police collision threshold");
        if (const auto* walls = OptionalField(Child(controller, "settings"), "Walls")) {
            if (walls->type != "t") throw std::runtime_error("invalid police wall filename");
            if (!walls->value.empty()) loaded.wallFile = Resolve(root, walls->value).string();
        }
        loaded.zoneFiles = StaticFiles(controller, root);
        for (const auto& entry : police.params) {
            if (entry.name != "name" || entry.type != "t")
                throw std::runtime_error("invalid police model reference");
            TrafficPoliceModelConfig model;
            const fs::path modelPath = Resolve(root, entry.value);
            const Block modelBlock = ReadBlock(modelPath);
            const Block& settings = Child(modelBlock, "settings");
            model.configPath = modelPath.string();
            model.scene = Field(settings, "scene", "t").value;
            model.maxSpeed = Real(settings, "MaxSpeed");
            model.steering = PoliceSteering(settings);
            if (model.maxSpeed <= 0 || model.maxSpeed > 200 || !scenes.count(model.scene))
                throw std::runtime_error("invalid police model " + model.configPath);
            loaded.models.push_back(std::move(model));
        }
        if (loaded.models.empty() || loaded.models.size() > 64 || !police.children.empty())
            throw std::runtime_error("invalid police model list");
        out = std::move(loaded);
        return true;
    } catch (const std::exception& exception) {
        if (error) *error = exception.what();
        return false;
    }
}

bool LoadTrafficControlConfig(const char* rootConfigPath, TrafficControlConfig& out,
    std::string* error) {
    out = TrafficControlConfig{};
    if (error) error->clear();
    try {
        const fs::path path = Absolute(rootConfigPath);
        const fs::path root = ResourceRoot(path);
        const Block block = ReadBlock(path);
        const Block controller = ReadBlock(Resolve(root,
            Field(Child(block, "settings"), "TrafficControl", "t").value));
        TrafficControlConfig loaded;
        loaded.updateStep = Real(Child(controller, "settings"), "UpdateTimeStep");
        loaded.radius = Real(Child(controller, "settings"), "Radius");
        if (loaded.updateStep <= 0 || loaded.updateStep > 10 || loaded.radius <= 0)
            throw std::runtime_error("invalid traffic control settings");
        auto curves = [](const Block& phase, const char* key) {
            std::vector<TrafficCurveRule> rules;
            for (const auto& child : phase.children) if (child.name == key) {
                if (child.params.size() % 2 || !child.children.empty())
                    throw std::runtime_error("invalid curve name/distance list");
                for (size_t i = 0; i < child.params.size(); i += 2) {
                    const auto& name = child.params[i]; const auto& dist = child.params[i + 1];
                    if (name.name != "name" || name.type != "t" || dist.name != "dist")
                        throw std::runtime_error("invalid curve rule");
                    const float distance = Real(dist);
                    if (distance < 0 || distance > 10000 || name.value.empty())
                        throw std::runtime_error("invalid curve distance");
                    rules.push_back({name.value, distance});
                }
            }
            return rules;
        };
        auto bounds = [](const Block& phase, const char* key) {
            std::vector<std::string> names;
            for (const auto& child : phase.children) if (child.name == key) {
                for (const auto& name : child.params) {
                    if (name.name != "name" || name.type != "t" || name.value.empty())
                        throw std::runtime_error("invalid bound rule");
                    names.push_back(name.value);
                }
            }
            return names;
        };
        const Block& list = Child(controller, "CrossRoads");
        for (const auto& ref : list.params) {
            if (ref.name != "name" || ref.type != "t" || loaded.crossroads.size() >= 1024)
                throw std::runtime_error("invalid crossroad reference");
            const Block cross = ReadBlock(Resolve(root, ref.value));
            TrafficCrossroadConfig config;
            config.road = Field(Child(cross, "settings"), "Road", "t").value;
            config.timeOffset = Real(Child(cross, "settings"), "TimeOffset");
            for (const auto& phase : Child(cross, "states").children) {
                if (phase.name != "state" || config.phases.size() >= 256)
                    throw std::runtime_error("invalid traffic phase");
                TrafficCrossroadPhase value;
                value.id = Field(phase, "id", "t").value;
                value.duration = Real(phase, "time");
                if (value.duration <= 0 || value.duration > 3600)
                    throw std::runtime_error("invalid traffic phase duration");
                value.enableCurves = curves(phase, "EnableCurves");
                value.disableCurves = curves(phase, "DisableCurves");
                value.enableBounds = bounds(phase, "EnableBounds");
                value.disableBounds = bounds(phase, "DisableBounds");
                for (const auto& child : phase.children) if (child.name == "TLStates") {
                    if (child.params.size() % 2) throw std::runtime_error("invalid traffic signal list");
                    for (size_t i = 0; i < child.params.size(); i += 2) {
                        const auto& name = child.params[i]; const auto& state = child.params[i+1];
                        if (name.name != "name" || name.type != "t" || state.name != "state" || state.type != "t")
                            throw std::runtime_error("invalid traffic signal rule");
                        value.signals.push_back({name.value, state.value});
                    }
                }
                config.phases.push_back(std::move(value));
            }
            if (config.phases.empty()) throw std::runtime_error("empty crossroad phases");
            loaded.crossroads.push_back(std::move(config));
        }
        if (loaded.crossroads.empty()) throw std::runtime_error("empty traffic control");
        out = std::move(loaded);
        return true;
    } catch (const std::exception& exception) {
        if (error) *error = exception.what();
        return false;
    }
}
