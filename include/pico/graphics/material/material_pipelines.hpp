#pragma once

#include <pico/core/api.hpp>
#include <pico/core/result.hpp>
#include <pico/graphics/pipeline_progress.hpp>
#include <pico/jobs/job_handle.hpp>

#include <cstdint>
#include <map>
#include <memory>
#include <span>
#include <tuple>
#include <vector>

namespace pico
{

class Material;
class Renderer;
struct MaterialPermutation;

namespace detail
{
class DefaultRenderPipeline;
class PipelineCompiler;
class ProgramLibrary;
struct MaterialUse;
struct ShaderProgram;
}

class PICO_API MaterialPipelines
{
public:
    ~MaterialPipelines();

    MaterialPipelines(const MaterialPipelines&) = delete;
    MaterialPipelines& operator=(const MaterialPipelines&) = delete;

    [[nodiscard]] bool prepare(const Material& material);
    [[nodiscard]] Result<> prepare(std::span<const MaterialPermutation> permutations);
    [[nodiscard]] PipelineProgress progress() const noexcept;
    [[nodiscard]] std::uint32_t compiled_while_drawing() const noexcept;

private:
    friend class Renderer;

    using Key = std::tuple<const detail::ShaderProgram*, std::uint8_t, bool>;

    struct PreparedUse
    {
        std::shared_ptr<detail::ShaderProgram> program;
        std::vector<JobHandle> compiling;
    };

    MaterialPipelines(const detail::DefaultRenderPipeline& passes, detail::ProgramLibrary& programs,
                      const detail::PipelineCompiler& compiler) noexcept;

    PreparedUse& prepare(const std::shared_ptr<detail::ShaderProgram>& program, const detail::MaterialUse& use);
    [[nodiscard]] Result<> prepare(const MaterialPermutation& permutation);

    void forget() noexcept { prepared_.clear(); }

    const detail::DefaultRenderPipeline& passes_;
    detail::ProgramLibrary& programs_;
    const detail::PipelineCompiler& compiler_;
    std::map<Key, PreparedUse> prepared_;
};

}
