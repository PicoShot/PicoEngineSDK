#pragma once

#include <pico/profiling/sampling/detail/sampled_stacks.hpp>
#include <pico/profiling/sampling/sampled_profile.hpp>

namespace pico::profiler::detail
{

[[nodiscard]] SampledProfile resolve_samples(const SampledStacks& stacks);

}
