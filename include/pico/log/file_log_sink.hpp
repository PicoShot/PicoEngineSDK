#pragma once

#include <pico/core/api.hpp>
#include <pico/core/result.hpp>
#include <pico/log/log_sink.hpp>

#include <filesystem>
#include <fstream>
#include <memory>

namespace pico
{

class PICO_API FileLogSink final : public LogSink
{
public:
    [[nodiscard]] static Result<std::shared_ptr<FileLogSink>> open(const std::filesystem::path& path);

    void write(const LogMessage& message) override;

private:
    explicit FileLogSink(std::ofstream stream) noexcept : stream_(std::move(stream)) {}

    std::ofstream stream_;
};

}
