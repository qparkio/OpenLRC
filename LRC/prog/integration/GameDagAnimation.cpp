#include "GameDagSceneData.h"
#include "dagor_math.h"
#include <cmath>

namespace lrc::game::dag_scene {
namespace {
template<int N>
void readTrack(Chunk& data, std::vector<Animation::Key<N>>& keys,
               Animation& owner, int channel) {
    using Key = Animation::Key<N>;
    static_assert(sizeof(Key) == (3 * N + 1) * sizeof(float));
    const auto count = data.take<std::uint16_t>();
    if (!count) return;
    if (count > 1 && count > data.remaining / sizeof(Key))
        throw StreamError("Truncated DAG animation");
    keys.resize(count);
    if (count == 1) {
        auto& key = keys.front();
        key.time = 0;
        data.read(key.value.data(), sizeof key.value);
        key.incoming = key.outgoing = key.value;
    } else {
        data.read(keys.data(), count * sizeof(Key));
    }
    for (unsigned i = 0; i < count; ++i) {
        if (i && keys[i - 1].time > keys[i].time)
            throw StreamError("Unordered DAG keyframes");
        for (const auto* v : {&keys[i].value, &keys[i].incoming, &keys[i].outgoing})
            for (float val : *v)
                if (!std::isfinite(val)) throw StreamError("Invalid DAG keyframe");
    }

    auto& storage = owner.samples[channel];
    storage.rawKeys = keys.data();
    storage.samples.entries = reinterpret_cast<std::uint8_t*>(keys.data());
    storage.samples.count = storage.samples.capacity = count * sizeof(Key);
    owner.channels.push_back({channel, &storage});
}

using Vector = std::array<float, 3>;
using Rotation = std::array<float, 4>;
Vector blend(const Vector& a, const Vector& b, float t) {
    return {a[0] + (b[0] - a[0]) * t, a[1] + (b[1] - a[1]) * t, a[2] + (b[2] - a[2]) * t};
}
Vector interpolate(const Animation::Key<3>& a, const Animation::Key<3>& b, float t) {
    const auto first = blend(a.value, a.outgoing, t);
    const auto mid = blend(a.outgoing, b.incoming, t);
    const auto last = blend(b.incoming, b.value, t);
    return blend(blend(first, mid, t), blend(mid, last, t), t);
}
Quat quaternion(const Rotation& value, Quat fallback = {}) {
    Quat q(value[0], value[1], value[2], value[3]);
    const auto n = q.x*q.x + q.y*q.y + q.z*q.z + q.w*q.w;
    if (n < 1e-6f || !std::isfinite(n)) return fallback;
    q.normalize();
    return q;
}
Rotation interpolate(const Animation::Key<4>& a, const Animation::Key<4>& b, float t) {
    const auto from = quaternion(a.value), to = quaternion(b.value);
    const auto curve = Quat::slerp(quaternion(a.outgoing, from), quaternion(b.incoming, to), t);
    auto q = Quat::slerp(Quat::slerp(from, to, t), curve, 2 * t * (1 - t));
    return {q.x, q.y, q.z, q.w};
}
template<int N>
std::array<float, N> evaluate(const std::vector<Animation::Key<N>>& channel, std::int32_t time) {
    if (time < channel.front().time) return channel.front().value;
    if (time >= channel.back().time) return channel.back().value;
    const auto it = std::upper_bound(channel.begin(), channel.end(), time,
        [](auto tick, const auto& key) { return tick < key.time; });
    const auto& before = *(it - 1);
    const auto t = (double(time) - before.time) / (double(it->time) - before.time);
    return interpolate(before, *it, static_cast<float>(t));
}
}

void Animation::load(Chunk& data) {
    readTrack(data, position, *this, 0);
    readTrack(data, orientation, *this, 1);
    readTrack(data, scale, *this, 2);
    borrow(links, channels);
}

void Animation::sample(NativeScoreTransform& target, std::int32_t time) const {
    // Always start at the stored pose, even for reverse seeks and missing tracks.
    target = base;
    auto& m = target.columns;
    if (!position.empty()) {
        const auto translation = evaluate(position, time);
        std::copy(translation.begin(), translation.end(), m + 9);
    }
    if (orientation.empty() && scale.empty()) return;
    Vector factors{};
    for (int col = 0; col < 3; ++col) {
        auto* v = m + 3 * col;
        const auto norm = std::sqrt(v[0]*v[0] + v[1]*v[1] + v[2]*v[2]);
        factors[col] = norm;
        for (int row = 0; row < 3; ++row)
            v[row] = norm > 0 ? v[row] / norm : float(col == row);
    }
    if (!orientation.empty()) {
        const auto matrix = quaternion(evaluate(orientation, time)).toMatrix3();
        for (int col = 0; col < 3; ++col)
            for (int row = 0; row < 3; ++row)
                m[3 * col + row] = matrix.m[row][col];
    }
    if (!scale.empty()) factors = evaluate(scale, time);
    for (int col = 0; col < 3; ++col)
        for (int row = 0; row < 3; ++row)
            m[3 * col + row] *= factors[col];
}
}
