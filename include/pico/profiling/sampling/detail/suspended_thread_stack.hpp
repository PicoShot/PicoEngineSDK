#pragma once

#include <pico/core/result.hpp>
#include <pico/profiling/detail/waiting_zones.hpp>

#include <cstddef>
#include <cstdint>
#include <memory>
#include <vector>

namespace pico::profiler::detail
{

class SuspendedThreadStack
{
public:
    [[nodiscard]] static Result<std::unique_ptr<SuspendedThreadStack>> for_current_thread();
    ~SuspendedThreadStack();

    SuspendedThreadStack(const SuspendedThreadStack&) = delete;
    SuspendedThreadStack& operator=(const SuspendedThreadStack&) = delete;

    [[nodiscard]] bool copy_from_suspended_thread() noexcept;
    [[nodiscard]] bool was_inside_waiting_zone() const noexcept { return inside_waiting_zone_; }
    [[nodiscard]] bool unwind_copy(std::vector<std::uint64_t>& addresses_innermost_first);

private:
    struct Registers;

    SuspendedThreadStack();
    void redirect_stack_pointers_to_copy() noexcept;

    std::unique_ptr<Registers> registers_;
    std::vector<std::uint64_t> copy_;
    std::size_t copied_words_ = 0;
    std::uint64_t original_top_ = 0;
    std::uint64_t stack_base_ = 0;
    void* thread_ = nullptr;
    const WaitingZoneDepth* waiting_zone_depth_ = nullptr;
    bool inside_waiting_zone_ = false;
};

}
