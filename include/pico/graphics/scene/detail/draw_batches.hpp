#pragma once

#include <pico/graphics/detail/gpu_scene_data.hpp>

#include <cstdint>
#include <memory>
#include <span>
#include <unordered_map>
#include <vector>

namespace pico
{
class Mesh;
}

namespace pico::detail
{

struct ShaderProgram;

enum class RenderBucket : std::uint8_t
{
    OPAQUE = 0,
    ALPHA_TEST = 1,
};

struct ProgramDraws
{
    ShaderProgram* program = nullptr;
    RenderBucket bucket = RenderBucket::OPAQUE;
    bool double_sided = false;
    std::uint32_t first_command = 0;
    std::uint32_t command_count = 0;
};

class DrawBatches
{
public:
    [[nodiscard]] std::uint32_t acquire(const std::shared_ptr<ShaderProgram>& program, RenderBucket bucket,
                                        bool double_sided, const Mesh& mesh);
    void release(std::uint32_t batch);

    void update();

    [[nodiscard]] std::span<const GpuDrawCommand> commands() const noexcept { return commands_; }
    [[nodiscard]] std::span<const std::uint32_t> command_programs() const noexcept { return command_programs_; }
    [[nodiscard]] std::span<const std::uint32_t> program_first_commands() const noexcept
    {
        return program_first_commands_;
    }
    [[nodiscard]] std::span<const std::uint32_t> batch_commands() const noexcept { return batch_commands_; }
    [[nodiscard]] std::span<const ProgramDraws> programs() const noexcept { return programs_; }
    [[nodiscard]] std::uint32_t instance_count() const noexcept { return instance_count_; }
    [[nodiscard]] std::uint64_t revision() const noexcept { return revision_; }

private:
    struct Key
    {
        const ShaderProgram* program = nullptr;
        const Mesh* mesh = nullptr;
        RenderBucket bucket = RenderBucket::OPAQUE;
        bool double_sided = false;
        bool operator==(const Key&) const = default;
    };

    struct KeyHash
    {
        std::size_t operator()(const Key& key) const noexcept;
    };

    struct Batch
    {
        std::shared_ptr<ShaderProgram> program_owner;
        ShaderProgram* program = nullptr;
        const Mesh* mesh = nullptr;
        RenderBucket bucket = RenderBucket::OPAQUE;
        bool double_sided = false;
        std::uint32_t objects = 0;
    };

    std::vector<Batch> batches_;
    std::vector<std::uint32_t> free_;
    std::unordered_map<Key, std::uint32_t, KeyHash> lookup_;
    std::vector<std::uint32_t> order_;
    std::vector<GpuDrawCommand> commands_;
    std::vector<std::uint32_t> command_programs_;
    std::vector<std::uint32_t> program_first_commands_;
    std::vector<std::uint32_t> batch_commands_;
    std::vector<ProgramDraws> programs_;
    std::uint32_t instance_count_ = 0;
    std::uint64_t revision_ = 0;
    bool dirty_ = false;
};

}
