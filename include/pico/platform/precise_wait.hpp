#pragma once

#include <pico/core/api.hpp>

#include <chrono>

namespace pico
{

PICO_API void wait_precisely_until(std::chrono::steady_clock::time_point moment);

}
