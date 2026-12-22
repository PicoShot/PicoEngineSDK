#pragma once

#include <pico/core/api.hpp>
#include <pico/log/log_level.hpp>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <memory>
#include <source_location>
#include <string>
#include <string_view>

namespace pico::gui
{
struct ConsoleStats
{
    std::size_t messages{};
    std::size_t warnings{};
    std::size_t errors{};
    std::size_t visible_rows{};
};

struct ConsoleSource
{
    std::string file;
    std::uint32_t line = 0;

    bool operator==(const ConsoleSource&) const = default;
};

class PICO_API ConsoleView
{
public:
    explicit ConsoleView(std::size_t capacity = 4096);
    ~ConsoleView();
    ConsoleView(const ConsoleView&) = delete;
    ConsoleView& operator=(const ConsoleView&) = delete;
    void capture_logs(bool enabled);
    void append(LogLevel level, std::string_view message,
                std::source_location source = std::source_location::current());
    void append(LogLevel level, std::string_view message, ConsoleSource source);
    void clear();
    void set_on_open_source(std::function<void(const ConsoleSource&)> on_open_source);

private:
    struct State;
    std::unique_ptr<State> state_;
    friend PICO_API ConsoleStats console_view(const char*, ConsoleView&);
};

PICO_API ConsoleStats console_view(const char* id, ConsoleView& console);
}
