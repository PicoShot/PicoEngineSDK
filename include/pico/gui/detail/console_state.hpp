#pragma once

#include <pico/core/api.hpp>
#include <pico/gui/console_view.hpp>
#include <pico/log/log_sink.hpp>
#include <array>
#include <deque>
#include <mutex>
#include <string>

namespace pico::gui
{
namespace detail
{
struct ConsoleEntry
{
    LogLevel level;
    std::string text;
    ConsoleSource source;
    std::chrono::system_clock::time_point time;

    std::size_t group() const { return level < LogLevel::WARN ? 0 : level == LogLevel::WARN ? 1 : 2; }
    PICO_API bool repeats(const ConsoleEntry& other) const;
};

struct ConsoleQueue final : LogSink
{
    explicit ConsoleQueue(std::size_t limit) : capacity(limit) {}
    PICO_API void write(const LogMessage& message) override;
    void push(ConsoleEntry entry);
    const std::size_t capacity;
    std::mutex mutex;
    std::deque<ConsoleEntry> pending;
};

struct ConsoleRow
{
    std::uint64_t first;
    std::size_t count;
};
}

struct ConsoleView::State
{
    PICO_API explicit State(std::size_t capacity);
    std::shared_ptr<detail::ConsoleQueue> queue;
    bool capturing = false;
    std::deque<detail::ConsoleEntry> incoming, history;
    std::deque<detail::ConsoleRow> rows;
    std::uint64_t first = 1, selected = 0;
    std::array<std::size_t, 3> totals{};
    std::array<bool, 3> enabled{true, true, true};
    std::string search;
    std::function<void(const ConsoleSource&)> on_open_source;
    std::uint64_t last_clicked = 0;
    bool collapse = true, follow = true, scroll = true;
    PICO_API void drain();
    PICO_API void clear();
    PICO_API void index(std::uint64_t id);
    PICO_API void rebuild();
    PICO_API void controls();
    PICO_API void draw_rows();
    PICO_API void details();
    PICO_API void open_source_on_double_click();
};
}
