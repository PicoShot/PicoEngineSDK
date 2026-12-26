#pragma once

#include <cstdint>
#include <vector>

namespace pico::detail
{

class GpuParameterBlock;

class ParameterBlockTracker
{
public:
    ParameterBlockTracker() = default;
    ParameterBlockTracker(const ParameterBlockTracker&) = delete;
    ParameterBlockTracker& operator=(const ParameterBlockTracker&) = delete;

    void add(GpuParameterBlock& block);
    void remove(GpuParameterBlock& block) noexcept;
    void end_frame() noexcept;

    [[nodiscard]] std::uint64_t frame() const noexcept { return frame_; }

private:
    std::vector<GpuParameterBlock*> blocks_;
    std::uint64_t frame_ = 0;
};

}
