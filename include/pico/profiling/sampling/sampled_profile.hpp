#pragma once

#include <pico/core/api.hpp>

#include <cstddef>
#include <cstdint>
#include <map>
#include <span>
#include <string>
#include <utility>
#include <vector>

namespace pico::profiler
{

struct SampledFunction
{
    std::string name;
    std::string module;
    std::string file;
    std::uint32_t line = 0;
    bool blocks_thread = false;
    bool has_symbols = true;
    std::uint32_t self_samples = 0;
    std::uint32_t total_samples = 0;
};

struct SampledCall
{
    std::size_t function = 0;
    std::size_t parent = NO_CALLER;
    std::uint32_t self_samples = 0;
    std::uint32_t waiting_samples = 0;
    std::uint32_t total_samples = 0;

    static constexpr std::size_t NO_CALLER = static_cast<std::size_t>(-1);
};

class PICO_API SampledProfile
{
public:
    [[nodiscard]] std::size_t add_function(SampledFunction function);
    void add_sample(std::span<const std::size_t> functions_outermost_first, bool waiting = false);

    [[nodiscard]] const std::vector<SampledFunction>& functions() const noexcept { return functions_; }
    [[nodiscard]] const std::vector<SampledCall>& calls() const noexcept { return calls_; }
    [[nodiscard]] std::uint32_t sample_count() const noexcept { return sample_count_; }

private:
    [[nodiscard]] std::size_t call(std::size_t parent, std::size_t function);

    std::vector<SampledFunction> functions_;
    std::vector<SampledCall> calls_;
    std::map<std::pair<std::size_t, std::size_t>, std::size_t> call_lookup_;
    std::vector<std::uint32_t> last_sample_of_function_;
    std::uint32_t sample_count_ = 0;
};

[[nodiscard]] PICO_API SampledProfile without_waiting_samples(const SampledProfile& profile);

}
