#pragma once

#include <pico/core/api.hpp>
#include <pico/gui/core/types.hpp>
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <optional>
#include <string_view>
#include <utility>
#include <vector>

namespace pico::gui
{
using TrackId = std::uint64_t;
using KeyframeId = std::uint64_t;
using ClipId = std::uint64_t;

enum class TimelineTimeUnit
{
    Seconds,
    Frames
};

enum class KeyframeInterpolation
{
    Linear,
    Step,
    EaseInOut,
    Bezier
};

struct TimelineKeyframeOptions
{
    KeyframeInterpolation interpolation = KeyframeInterpolation::Linear;
    std::optional<glm::vec4> color{};
};

struct TimelineClipOptions
{
    std::optional<glm::vec4> color{};
    bool resizable = true;
    bool movable = true;
};

struct TimelineTrackOptions
{
    glm::vec4 accent{0.34f, 0.62f, 0.94f, 1.f};
    std::string_view icon{};
    bool* muted = nullptr;
    bool* locked = nullptr;
    bool can_add_keyframe = true;
};

struct TimelineOptions
{
    Length width = fill;
    Length height = fill;
    TimelineTimeUnit time_unit = TimelineTimeUnit::Seconds;
    bool show_transport = true;
    bool auto_advance = true;
    bool read_only = false;
    float min_view_span = 0.25f;
    float row_height = 28.f;
};

struct TimelineAddKeyframeRequest
{
    TrackId track_id = 0;
    float time = 0.f;
};

struct TimelineEvents
{
    bool scrubbed = false;
    bool play_toggled = false;
    bool keyframes_moved = false;
    bool clips_moved = false;
    bool selection_changed = false;
    bool hovered = false;
    std::vector<KeyframeId> deleted_keyframes{};
    std::optional<TimelineAddKeyframeRequest> add_keyframe{};
};

struct TimelineState
{
    float current_time = 0.f;
    float duration = 5.f;
    float fps = 30.f;
    float playback_speed = 1.f;
    bool playing = false;
    bool loop = true;
    bool snap_to_frames = true;
    float view_start = 0.f;
    float view_end = 5.f;
    float scroll_y = 0.f;
    float header_width = 210.f;
    std::vector<KeyframeId> selected_keyframes{};
    std::vector<TrackId> selected_tracks{};

    [[nodiscard]] bool is_keyframe_selected(KeyframeId id) const noexcept
    {
        return std::find(selected_keyframes.begin(), selected_keyframes.end(), id) != selected_keyframes.end();
    }

    [[nodiscard]] bool is_track_selected(TrackId id) const noexcept
    {
        return std::find(selected_tracks.begin(), selected_tracks.end(), id) != selected_tracks.end();
    }

    void clear_selection() noexcept
    {
        selected_keyframes.clear();
        selected_tracks.clear();
    }

    void select_keyframe(KeyframeId id, bool additive = false)
    {
        if (!additive)
            selected_keyframes.clear();
        if (!is_keyframe_selected(id))
            selected_keyframes.push_back(id);
    }

    void toggle_keyframe_selection(KeyframeId id)
    {
        const auto it = std::find(selected_keyframes.begin(), selected_keyframes.end(), id);
        if (it != selected_keyframes.end())
            selected_keyframes.erase(it);
        else
            selected_keyframes.push_back(id);
    }

    void select_track(TrackId id, bool additive = false)
    {
        if (!additive)
            selected_tracks.clear();
        if (!is_track_selected(id))
            selected_tracks.push_back(id);
    }

    void frame_all() noexcept
    {
        const float safe_duration = std::max(0.25f, duration);
        view_start = 0.f;
        view_end = safe_duration;
    }

    void jump_start() noexcept { current_time = 0.f; }

    void jump_end() noexcept { current_time = std::max(0.f, duration); }

    void toggle_play() noexcept { playing = !playing; }

    void step_frame(int delta) noexcept
    {
        const float safe_fps = std::max(1.f, fps);
        const float next_time = current_time + static_cast<float>(delta) / safe_fps;
        current_time = std::clamp(next_time, 0.f, std::max(0.f, duration));
    }

    void advance(float dt) noexcept
    {
        if (!playing || dt <= 0.f)
            return;
        const float safe_duration = std::max(0.001f, duration);
        current_time += dt * playback_speed;
        if (current_time > safe_duration)
        {
            if (loop)
                current_time = std::fmod(current_time, safe_duration);
            else
            {
                current_time = safe_duration;
                playing = false;
            }
        }
        else if (current_time < 0.f)
        {
            if (loop)
                current_time = safe_duration + std::fmod(current_time, safe_duration);
            else
            {
                current_time = 0.f;
                playing = false;
            }
        }
    }
};

namespace detail
{
struct TimelineContext;
PICO_API TimelineContext* begin_timeline(const char* id, TimelineState& state, TimelineOptions options,
                                         TimelineEvents& events);
PICO_API void end_timeline(TimelineContext* context, TimelineState& state, TimelineEvents& events);
PICO_API bool begin_timeline_track(TimelineContext* context, TrackId id, std::string_view label,
                                   TimelineTrackOptions options);
PICO_API void end_timeline_track(TimelineContext* context);
PICO_API void add_timeline_keyframe(TimelineContext* context, KeyframeId id, float& time,
                                    TimelineKeyframeOptions options);
PICO_API void add_timeline_clip(TimelineContext* context, ClipId id, float& start, float& end, std::string_view label,
                                TimelineClipOptions options);
}

class TrackScope
{
public:
    explicit TrackScope(detail::TimelineContext* context) noexcept : context_(context) {}

    void keyframe(KeyframeId id, float& time, TimelineKeyframeOptions options = {}) const
    {
        detail::add_timeline_keyframe(context_, id, time, options);
    }

    void clip(ClipId id, float& start, float& end, std::string_view label, TimelineClipOptions options = {}) const
    {
        detail::add_timeline_clip(context_, id, start, end, label, options);
    }

private:
    detail::TimelineContext* context_;
};

class TimelineScope
{
public:
    explicit TimelineScope(detail::TimelineContext* context) noexcept : context_(context) {}

    void track(TrackId id, std::string_view label, TimelineTrackOptions options, auto&& draw_track) const
    {
        if (detail::begin_timeline_track(context_, id, label, options))
        {
            draw_track(TrackScope(context_));
            detail::end_timeline_track(context_);
        }
    }

    void track(TrackId id, std::string_view label, auto&& draw_track) const
    {
        track(id, label, TimelineTrackOptions{}, draw_track);
    }

private:
    detail::TimelineContext* context_;
};

inline TimelineEvents timeline(const char* id, TimelineState& state, TimelineOptions options, auto&& draw_timeline)
{
    TimelineEvents events{};
    if (auto* context = detail::begin_timeline(id, state, options, events))
    {
        draw_timeline(TimelineScope(context));
        detail::end_timeline(context, state, events);
    }
    return events;
}

inline TimelineEvents timeline(const char* id, TimelineState& state, auto&& draw_timeline)
{
    return timeline(id, state, TimelineOptions{}, draw_timeline);
}
}
