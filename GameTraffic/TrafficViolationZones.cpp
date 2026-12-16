#include "TrafficViolationZones.h"
#include "TrafficSff.h"
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <map>
#include <stdexcept>
#include <utility>

namespace {
bool Finite(const Vector3D& p) {
    return std::isfinite(p.x) && std::isfinite(p.y) && std::isfinite(p.z);
}
double Dot(const Vector3D& a, const Vector3D& b) {
    return double(a.x)*b.x + double(a.y)*b.y + double(a.z)*b.z;
}
Vector3D Cross(const Vector3D& a, const Vector3D& b) {
    return {a.y*b.z-a.z*b.y, a.z*b.x-a.x*b.z, a.x*b.y-a.y*b.x};
}
bool Normalize(Vector3D& p) {
    const double lengthSquared = Dot(p,p);
    if (!std::isfinite(lengthSquared) || lengthSquared < 1e-12) return false;
    const double inverse = 1.0/std::sqrt(lengthSquared);
    p = {float(p.x*inverse),float(p.y*inverse),float(p.z*inverse)};
    return true;
}
bool Valid(const TrafficViolationZones::Box& box) {
    if (!Finite(box.center) || !Finite(box.size) ||
        box.size.x <= 0 || box.size.y <= 0 || box.size.z <= 0) return false;
    for (const auto& axis : box.axes)
        if (!Finite(axis) || std::abs(Dot(axis,axis)-1.0) > 0.001) return false;
    return std::abs(Dot(box.axes[0],box.axes[1])) < 0.001 &&
        std::abs(Dot(box.axes[0],box.axes[2])) < 0.001 &&
        std::abs(Dot(box.axes[1],box.axes[2])) < 0.001;
}

class Reader {
public:
    explicit Reader(const std::string& path) {
        std::ifstream input(path,std::ios::binary | std::ios::ate);
        if (!input) throw std::runtime_error("cannot open " + path);
        const auto bytes = input.tellg();
        if (bytes < 0 || bytes > 32*1024*1024) throw std::runtime_error("invalid SFF size: " + path);
        data.resize(static_cast<size_t>(bytes));
        input.seekg(0);
        if (!data.empty() && !input.read(reinterpret_cast<char*>(data.data()),data.size()))
            throw std::runtime_error("cannot read " + path);
    }
    uint32_t U32() { uint32_t value; Take(&value,4); return value; }
    float Float() {
        const uint32_t bits=U32(); float value; std::memcpy(&value,&bits,4);
        if (!std::isfinite(value)) throw std::runtime_error("nonfinite SFF coordinate");
        return value;
    }
    Vector3D Point() { const float x=Float(), y=Float(), z=Float(); return {x,y,z}; }
    void Version() { if (U32()>0x7fffffff) throw std::runtime_error("negative SFF version"); }
    std::string Name() {
        unsigned char count=0; Take(&count,1);
        std::string name(count,'\0');
        if(count) Take(&name[0],count);
        if(name.find('\0')!=std::string::npos) throw std::runtime_error("NUL in SFF name");
        return name;
    }
    size_t Remaining() const { return data.size()-cursor; }
private:
    void Take(void* out,size_t bytes) {
        if(bytes>Remaining()) throw std::runtime_error("truncated SFF");
        std::memcpy(out,data.data()+cursor,bytes); cursor+=bytes;
    }
    std::vector<unsigned char> data;
    size_t cursor=0;
};
}

std::vector<TrafficSffRecord> ReadTrafficSff(const std::string& path) {
    Reader reader(path);
    reader.Version();
    const auto count = reader.U32();
    if (count > 100000 || count > reader.Remaining() / 73)
        throw std::runtime_error("SFF count exceeds bounded input");

    std::vector<TrafficSffRecord> records;
    records.reserve(count);
    for (std::uint32_t i = 0; i < count; ++i) {
        reader.Version();
        auto name = reader.Name();
        const auto type = reader.U32();
        reader.Point();
        reader.Point(); // serialized axis-aligned bounds
        const auto center = reader.Point();
        const auto size = reader.Point();
        const auto euler = reader.Point();
        reader.U32(); // raw +5C field
        records.push_back({std::move(name), type, center, size, euler});
    }
    if (reader.Remaining()) throw std::runtime_error("trailing SFF data: " + path);
    return records;
}

TrafficViolationZones::Box TrafficViolationZones::FromSff(const Vector3D& center,
    const Vector3D& size,const Vector3D& euler) {
    // 10014B00 -> 100039E0: native Euler rotation, radians; vectors +38,
    // lengths +44, Euler +50. Serialized +20/+2C are broadphase bounds only.
    const double sx=std::sin(double(euler.x)), cx=std::cos(double(euler.x));
    const double sy=std::sin(double(euler.y)), cy=std::cos(double(euler.y));
    const double sz=std::sin(double(euler.z)), cz=std::cos(double(euler.z));
    Box box;
    box.center=center; box.size=size;
    box.axes[0]={float(cy*cz),float(cy*sz),float(-sy)};
    box.axes[1]={float(sx*sy*cz-cx*sz),float(sx*sy*sz+cx*cz),float(sx*cy)};
    box.axes[2]={float(cx*sy*cz+sx*sz),float(cx*sy*sz-sx*cz),float(cx*cy)};
    return box;
}

bool TrafficViolationZones::MakePlayerProbe(const TrafficMatrix& transform,
    const Vector3D& velocity,Box& out) {
    if (!Finite(velocity)) return false;
    for (const auto& row : transform.m)
        for (float value : row) if (!std::isfinite(value)) return false;
    Box box;
    box.center={transform.m[3][0],transform.m[3][1],transform.m[3][2]};
    for(int i=0;i<3;++i) box.axes[i]={transform.m[i][0],transform.m[i][1],transform.m[i][2]};
    // 10014CE0 -> 10009F60 -> 10009A60 removes scale/shear before ODE.
    if (!Normalize(box.axes[0])) return false;
    const float projection=float(Dot(box.axes[1],box.axes[0]));
    box.axes[1]={box.axes[1].x-projection*box.axes[0].x,
        box.axes[1].y-projection*box.axes[0].y,box.axes[1].z-projection*box.axes[0].z};
    if (!Normalize(box.axes[1])) return false;
    box.axes[2]=Cross(box.axes[0],box.axes[1]);
    if (!Normalize(box.axes[2])) return false;
    const float speed=std::hypot(velocity.x,velocity.z);
    if (!std::isfinite(speed)) return false;
    // These are FULL lengths, not half extents or the full player-car bounds.
    // 1001B460 writes .3, 2, .5+clamp(speed,0,30)*.05 to 10014620.
    box.size={0.3f,2.0f,float(0.5+double(std::min(speed,30.0f))*0.05000000074505806)};
    out=box;
    return true;
}

bool TrafficViolationZones::Overlap(const Box& first,const Box& second) {
    if (!Valid(first) || !Valid(second)) return false;
    // ODE dBoxBox (1003DCE0): 3+3 face axes and nine edge cross products.
    // Touching boxes count as contact. No added tolerance widens painted lines.
    double rotation[3][3],absolute[3][3],translation[3];
    const Vector3D offset={second.center.x-first.center.x,
        second.center.y-first.center.y,second.center.z-first.center.z};
    const double a[]={first.size.x*0.5,first.size.y*0.5,first.size.z*0.5};
    const double b[]={second.size.x*0.5,second.size.y*0.5,second.size.z*0.5};
    for(int i=0;i<3;++i) {
        translation[i]=Dot(offset,first.axes[i]);
        for(int j=0;j<3;++j) {
            rotation[i][j]=Dot(first.axes[i],second.axes[j]);
            absolute[i][j]=std::abs(rotation[i][j]);
        }
    }
    for(int i=0;i<3;++i)
        if(std::abs(translation[i])>a[i]+b[0]*absolute[i][0]+b[1]*absolute[i][1]+b[2]*absolute[i][2]) return false;
    for(int j=0;j<3;++j)
        if(std::abs(translation[0]*rotation[0][j]+translation[1]*rotation[1][j]+translation[2]*rotation[2][j])>
            b[j]+a[0]*absolute[0][j]+a[1]*absolute[1][j]+a[2]*absolute[2][j]) return false;
    for(int i=0;i<3;++i) for(int j=0;j<3;++j) {
        const int i1=(i+1)%3,i2=(i+2)%3,j1=(j+1)%3,j2=(j+2)%3;
        if(std::abs(translation[i2]*rotation[i1][j]-translation[i1]*rotation[i2][j])>
            a[i1]*absolute[i2][j]+a[i2]*absolute[i1][j]+b[j1]*absolute[i][j2]+b[j2]*absolute[i][j1]) return false;
    }
    return true;
}

bool TrafficViolationZones::Load(const std::vector<std::string>& paths,std::string* error) {
    try {
        // Original AICollider owns a separate exact-name map for each type.
        std::map<std::pair<int,std::string>,Zone> loaded;
        size_t records=0;
        for(auto path=paths.rbegin();path!=paths.rend();++path) {
            const auto shapes = ReadTrafficSff(*path);
            if(records+shapes.size()>100000)
                throw std::runtime_error("SFF count exceeds bounded input");
            records+=shapes.size();
            for(const auto& [name, type, center, size, euler]:shapes) {
                if(type<8 || type>10) continue;
                Zone zone; zone.name=name; zone.type=int(type);
                zone.violation=type==8 ? 6 : type==9 ? 3 : 4;
                zone.box=FromSff(center,size,euler);
                if(!Valid(zone.box)) throw std::runtime_error("invalid SFF zone box: "+name);
                // 10018B50 -> 10014D50 -> 1003B8B0 constructs every ODE
                // geom enabled (flags 0xF). There is no initial type8 disable.
                zone.enabled=true;
                loaded[{zone.type,zone.name}]=std::move(zone);
            }
        }
        std::vector<Zone> complete; complete.reserve(loaded.size());
        for(auto& item:loaded) complete.push_back(std::move(item.second));
        m_zones.swap(complete); Reset();
        if(error) error->clear();
        return true;
    } catch(const std::exception& failure) {
        if(error) *error=failure.what();
        return false;
    }
}

size_t TrafficViolationZones::GetZoneCount(int type) const {
    return static_cast<size_t>(std::count_if(m_zones.begin(),m_zones.end(),
        [type](const Zone& zone){return type==0 || zone.type==type;}));
}

bool TrafficViolationZones::SetEnabled(const std::string& name,bool enabled) {
    for(auto& zone:m_zones) if(zone.type==8 && zone.name==name) {
        zone.enabled=enabled; return true;
    }
    return false;
}

std::vector<TrafficViolationEvent> TrafficViolationZones::Update(float dt,
    const TrafficMatrix& playerTransform,const Vector3D& velocity) {
    std::vector<TrafficViolationEvent> events;
    if(!std::isfinite(dt) || dt<=0) return events;
    Box probe;
    if(!MakePlayerProbe(playerTransform,velocity,probe)) return events;
    // 1001BC70 chooses A8/B0 before 1001B460 refreshes racer velocity.
    // The probe and ID1 use the new speed; the interval uses the cached speed.
    const float interval=TrafficViolations::SamplingInterval(m_previousSpeed);
    m_previousSpeed=std::hypot(velocity.x,velocity.z);
    const double live=double(m_elapsed)+dt;
    m_elapsed=float(live);
    if(live<interval) return events;
    // Multiple original passes use the same current pose. Coalesce their IDs:
    // the root ledger sees the same observation time and merges duplicates.
    unsigned passes=0;
    do { m_elapsed-=interval; } while(m_elapsed>=interval && ++passes<4096);
    if(m_elapsed>=interval) m_elapsed=std::fmod(m_elapsed,interval);
    bool observed[7]{};
    for(const auto& zone:m_zones)
        if(zone.enabled && !observed[zone.violation] && Overlap(zone.box,probe)) observed[zone.violation]=true;
    for(int id:{6,3,4}) if(observed[id]) events.push_back({id,0.0f});
    return events;
}
