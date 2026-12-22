#pragma once

#include <pico/core/api.hpp>
#include <pico/gui/core/types.hpp>
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <span>
#include <string_view>
#include <vector>

namespace pico::gui
{
enum class ProfilerTrackKind
{
    Cpu,
    Gpu
};

struct ProfilerZone
{
    std::string_view name{};
    double start_ms = 0.0;
    double end_ms = 0.0;
    std::uint32_t depth = 0;
    std::optional<glm::vec4> color{};
    std::string_view detail{};

    [[nodiscard]] double duration_ms() const noexcept { return std::max(0.0, end_ms - start_ms); }
};

struct ProfilerTrack
{
    std::string_view name{};
    ProfilerTrackKind kind = ProfilerTrackKind::Cpu;
    std::span<const ProfilerZone> zones{};
    std::optional<glm::vec4> accent{};
};

struct ProfilerBudgetMarker
{
    double ms = 16.6667;
    std::string_view label{"60 FPS"};
    glm::vec4 color{0.92f, 0.42f, 0.44f, 0.85f};
};

struct ProfilerZoneSelection
{
    std::size_t track_index = 0;
    std::size_t zone_index = 0;

    bool operator==(const ProfilerZoneSelection&) const noexcept = default;
};

struct ProfilerTimelineState
{
    double view_start_ms = 0.0;
    double view_end_ms = 16.6667;
    float scroll_y = 0.f;
    float header_width = 188.f;
    std::optional<ProfilerZoneSelection> selected{};
    std::vector<bool> collapsed_tracks{};
    bool has_measurement = false;
    double measure_start_ms = 0.0;
    double measure_end_ms = 0.0;

    void frame_range(double start_ms, double end_ms) noexcept
    {
        view_start_ms = start_ms;
        view_end_ms = std::max(start_ms + 0.05, end_ms);
    }

    void clear_selection() noexcept { selected.reset(); }

    void clear_measurement() noexcept
    {
        has_measurement = false;
        measure_start_ms = 0.0;
        measure_end_ms = 0.0;
    }

    [[nodiscard]] bool is_track_collapsed(std::size_t index) const noexcept
    {
        return index < collapsed_tracks.size() && collapsed_tracks[index];
    }

    void set_track_collapsed(std::size_t index, bool collapsed)
    {
        if (index >= collapsed_tracks.size())
            collapsed_tracks.resize(index + 1, false);
        collapsed_tracks[index] = collapsed;
    }
};

struct ProfilerTimelineOptions
{
    Length width = fill;
    Length height = fill;
    double total_ms = 0.0;
    double min_view_span_ms = 0.05;
    float row_height = 20.f;
    float track_gap = 6.f;
    std::string_view filter{};
    std::span<const ProfilerBudgetMarker> budget_markers{};
    bool show_summary_bar = true;
};

struct ProfilerTimelineEvents
{
    std::optional<ProfilerZoneSelection> hovered{};
    bool selection_changed = false;
    bool view_changed = false;
    bool timeline_hovered = false;
    double cursor_ms = 0.0;
};

PICO_API ProfilerTimelineEvents profiler_timeline(const char* id, std::span<const ProfilerTrack> tracks,
                                                  ProfilerTimelineState& state, ProfilerTimelineOptions options = {});
}
