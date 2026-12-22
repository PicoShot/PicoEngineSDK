#pragma once

#include <pico/profiling/detail/spin_lock.hpp>
#include <pico/profiling/frame_record.hpp>

#include <atomic>
#include <cstddef>
#include <cstdint>
#include <string>
#include <string_view>
#include <vector>

namespace pico::profiler::detail
{

inline constexpr std::size_t MAX_PENDING_ZONES_PER_THREAD = std::size_t{1} << 16;

class ThreadBuffer
{
public:
    explicit ThreadBuffer(std::uint32_t thread_id);

    void push(const ZoneSite* site, std::int64_t start_ns, std::int64_t end_ns, std::uint32_t depth) noexcept;
    std::uint32_t drain_into(std::vector<ZoneRecord>& out);

    void retire() noexcept { retired_.store(true, std::memory_order_release); }
    [[nodiscard]] std::uint32_t thread_id() const noexcept { return thread_id_; }
    [[nodiscard]] bool retired() const noexcept { return retired_.load(std::memory_order_acquire); }

private:
    SpinLock lock_;
    std::vector<ZoneRecord> pending_;
    std::vector<ZoneRecord> spare_;
    std::uint32_t dropped_ = 0;
    std::uint32_t thread_id_;
    std::atomic<bool> retired_{false};
};

[[nodiscard]] ThreadBuffer& current_thread_buffer();
void set_current_thread_name(std::string_view name);
[[nodiscard]] std::string thread_name(std::uint32_t thread);
std::uint32_t drain_all(std::vector<ZoneRecord>& out);

}
