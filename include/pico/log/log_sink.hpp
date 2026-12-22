#pragma once

#include <pico/log/log_level.hpp>

#include <chrono>
#include <source_location>
#include <string_view>

namespace pico
{

struct LogMessage
{
    LogLevel level;
    std::string_view text;
    std::source_location location;
    std::chrono::system_clock::time_point time;
};

class LogSink
{
public:
    virtual ~LogSink() = default;
    virtual void write(const LogMessage& message) = 0;
};

}
