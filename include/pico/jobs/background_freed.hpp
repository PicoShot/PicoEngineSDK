#pragma once

#include <pico/jobs/job_system.hpp>

#include <memory>
#include <type_traits>
#include <utility>

namespace pico
{

template <class T> [[nodiscard]] std::shared_ptr<std::decay_t<T>> share_background_freed(JobSystem& jobs, T&& value)
{
    using Value = std::decay_t<T>;
    return std::shared_ptr<Value>(
        new Value(std::forward<T>(value)), [&jobs](Value* released)
        { jobs.submit([owned = std::unique_ptr<Value>(released)]() mutable { owned.reset(); }); });
}

}
