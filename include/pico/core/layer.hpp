#pragma once

#include <pico/events/event.hpp>
#include <pico/profiling/zone_site_registry.hpp>

#include <source_location>
#include <string>
#include <string_view>
#include <utility>

namespace pico
{

enum class EventResult
{
    IGNORED,
    HANDLED,
};

class Layer
{
public:
    explicit Layer(std::string name, std::source_location location = std::source_location::current())
        : name_(std::move(name)),
          zone_site_(profiler::permanent_zone_site(name_, profiler::ZoneCategory::INHERITED, location))
    {
    }
    virtual ~Layer() = default;

    Layer(const Layer&) = delete;
    Layer& operator=(const Layer&) = delete;

    virtual void on_attach() {}
    virtual void on_detach() {}
    virtual void on_update(float) {}
    virtual void on_render() {}
    virtual void on_debug_ui() {}
    virtual EventResult on_event(const Event&) { return EventResult::IGNORED; }

    [[nodiscard]] std::string_view name() const noexcept { return name_; }
    [[nodiscard]] const profiler::ZoneSite& zone_site() const noexcept { return zone_site_; }

private:
    std::string name_;
    const profiler::ZoneSite& zone_site_;
};

}
