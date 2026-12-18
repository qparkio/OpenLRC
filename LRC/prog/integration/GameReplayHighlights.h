#pragma once
#include "GameReplayLua.h"
#include "recovery/foundation_sort.h"
#include <algorithm>
#include <cmath>
#include <cstring>
#include <vector>

namespace lrc::game::replay_highlights {
using Step = NativeReplaySmartStep;
struct Signal { float score, activity; };
struct Interval { int first, last; float weight; };
struct Settings {
    int delayFrames, history, snapFrames, perPlayer, overlap;
    float maxDuration;
};
inline Signal sample(const NativeReplayStorage& storage, int frame, int player) {
    Signal signal;
    const auto index = frame * storage.playerCount + player;
    std::memcpy(&signal, storage.playerWriter->data + index * sizeof(signal), sizeof(signal));
    return signal;
}
template<class T, class Compare>
void sort(std::vector<T>& data, Compare less) {
    if (data.size() < 2) return;
    foundation::SortRecords(data.data(), int(data.size()), sizeof(T),
        [](void* context, const void* left, const void* right) {
            return (*static_cast<Compare*>(context))(*static_cast<const T*>(left), *static_cast<const T*>(right));
        }, &less);
}
inline int descending(float a, float b) {
    return a < b ? 1 : a == b ? 0 : -1;
}
inline std::vector<Interval> chooseIntervals(const NativeReplayStorage& storage, int player,
        const Settings& settings, const std::vector<int>& cuts) {
    std::vector<Interval> candidates;
    int start = -1;
    float weight = 0;
    for (int i = settings.delayFrames; i < storage.frameCount; ++i) {
        const auto activity = sample(storage, i, player).activity;
        if (start < 0) {
            if (activity >= .02f) {
                start = i;
                weight = 0;
            }
            continue;
        }
        weight += activity;
        if (activity > .02f && i+1 < storage.frameCount) continue;
        const int run = i-start;
        int first = start - settings.history/2;
        start = -1;
        if (run < 20) continue;
        int last = i;
        if (first < 0) {
            last = (std::min)(storage.frameCount-1, i-first);
            first = 0;
        }
        // Align the interval with nearby track camera changes. The cut
        // belongs to the next shot, so the previous shot ends one frame early.
        for (const int cut : cuts) {
            if (cut > last) break;
            if (cut != first && std::abs(cut-first) <= settings.snapFrames) first = cut;
            if (cut != last && std::abs(cut-last) <= settings.snapFrames) last = cut-1;
        }
        if (last-first > 10) candidates.push_back({first, last, weight});
    }
    sort(candidates, [](const Interval& a, const Interval& b) { return descending(a.weight, b.weight); });
    if (int(candidates.size()) > settings.perPlayer)
        candidates.resize((std::max)(settings.perPlayer, 0));
    return candidates;
}

inline void pruneOverlaps(std::vector<Step>& steps, int threshold) {
    // Restart at the first pair after each removal. Earlier survivors can
    // still intersect the next candidate from another player's recording.
    for (std::size_t i = 0; i < steps.size();) {
        const auto before = steps.size();
        const auto& a = steps[i];
        std::size_t j = i+1;
        for (; j < steps.size(); ++j) {
            const auto& b = steps[j];
            const int overlap = (std::min)(a.pastEndFrame,b.pastEndFrame) - (std::max)(a.firstFrame,b.firstFrame);
            if (overlap <= threshold) continue;
            const bool shorter = a.pastEndFrame-a.firstFrame < b.pastEndFrame-b.firstFrame;
            const bool keepSecond = 2.0*b.score >= a.score && (b.score > 2.0*a.score || shorter);
            steps.erase(steps.begin() + (keepSecond ? i : j));
            break;
        }
        i = steps.size() == before ? i+1 : 0;
    }
}

inline Step interval(const NativeReplayStorage& storage, int player, int begin, int end) {
    Step result{};
    result.firstFrame = begin;
    result.pastEndFrame = end;
    result.playbackStart = storage.frameIndex.entries[begin].time;
    result.playbackEnd = storage.frameIndex.entries[end].time;
    result.playerIndex = player;
    result.score = result.activity = 1000;
    return result;
}
inline void addPlayerSteps(std::vector<Step>& steps, const NativeReplayStorage& storage,
                           int player, const Settings& config, const std::vector<int>& cuts) {
    for (const auto& range : chooseIntervals(storage, player, config, cuts)) {
        auto step = interval(storage, player, range.first, range.last);
        step.score = step.activity = 0;
        for (int i = range.first; i <= range.last; ++i) {
            const auto entry = sample(storage, i, player);
            step.score += entry.score;
            step.activity += entry.activity;
        }
        steps.push_back(step);
    }
}
inline void selectHighlights(std::vector<Step>& steps, const NativeReplayStorage& storage,
                             int racer, const Settings& config) {
    pruneOverlaps(steps, config.overlap);
    float duration = 0;
    for (const auto& step : steps) duration = float(double(step.playbackEnd)-step.playbackStart + duration);
    sort(steps, [](const Step& a, const Step& b) { return descending(a.score, b.score); });
    while (duration > config.maxDuration && steps.size() > 2) {
        const auto& step = steps.back();
        duration = float(duration - (double(step.playbackEnd)-step.playbackStart));
        steps.pop_back();
    }
    const int last = storage.frameCount-1;
    const int start = config.delayFrames;
    const int end = (std::min)(start+70, last);
    steps.push_back(interval(storage, racer, start, end));
    int finish = (std::max)(0, last-50);
    while (finish > end && racer >= 0 && racer < storage.playerCount &&
           sample(storage, finish, racer).activity > .1f) --finish;
    steps.push_back(interval(storage, racer, finish, last));
    sort(steps, [](const Step& a, const Step& b) { return a.firstFrame-b.firstFrame; });
}
inline void setPresentationTimes(std::vector<Step>& steps) {
    float time = 0;
    for (auto& step : steps) {
        step.presentationStart = time;
        time = float(double(time) + step.playbackEnd - step.playbackStart);
        step.timestamp = time;
    }
}
}
