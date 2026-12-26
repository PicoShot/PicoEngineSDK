#pragma once

#include <pico/core/api.hpp>
#include <pico/core/result.hpp>

#include <filesystem>
#include <functional>
#include <optional>
#include <stop_token>
#include <string>
#include <string_view>
#include <vector>

namespace pico
{

struct ProcessRequest
{
    std::filesystem::path executable;
    std::vector<std::string> arguments;
    std::filesystem::path working_folder;
};

[[nodiscard]] PICO_API Result<int> run_process(const ProcessRequest& request,
                                               const std::function<void(std::string_view line)>& on_output_line,
                                               std::stop_token stop = {});
[[nodiscard]] PICO_API Result<> launch_application(const ProcessRequest& request);

[[nodiscard]] PICO_API Result<std::filesystem::path> executable_path();
[[nodiscard]] PICO_API std::optional<std::filesystem::path> find_executable(const std::filesystem::path& file_name);
[[nodiscard]] PICO_API std::optional<std::filesystem::path> environment_folder(const std::string& variable);

}
