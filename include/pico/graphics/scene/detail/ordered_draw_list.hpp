#pragma once

#include <pico/core/api.hpp>
#include <pico/graphics/detail/gpu_scene_data.hpp>

#include <cstdint>
#include <span>
#include <vector>

namespace pico::detail
{

struct ShaderProgram;

struct OrderedDraw
{
    ShaderProgram* program = nullptr;
    std::uint32_t object = 0;
    std::uint32_t index_count = 0;
    std::uint32_t first_index = 0;
    bool double_sided = false;
    bool separate = false;
};

struct OrderedDrawRun
{
    ShaderProgram* program = nullptr;
    bool double_sided = false;
    bool separate = false;
    std::uint32_t first_command = 0;
    std::uint32_t command_count = 0;
};

class PICO_API OrderedDrawList
{
public:
    void clear() noexcept;
    void add(const OrderedDraw& draw);

    [[nodiscard]] bool empty() const noexcept { return objects_.empty(); }
    [[nodiscard]] std::span<const std::uint32_t> objects() const noexcept { return objects_; }
    [[nodiscard]] std::span<const GpuDrawCommand> commands() const noexcept { return commands_; }
    [[nodiscard]] std::span<const OrderedDrawRun> runs() const noexcept { return runs_; }

private:
    [[nodiscard]] bool continues_run(const OrderedDraw& draw) const noexcept;
    [[nodiscard]] bool repeats_command(const OrderedDraw& draw) const noexcept;

    std::vector<std::uint32_t> objects_;
    std::vector<GpuDrawCommand> commands_;
    std::vector<OrderedDrawRun> runs_;
};

}
