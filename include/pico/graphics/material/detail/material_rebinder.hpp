#pragma once

#include <pico/core/result.hpp>
#include <pico/graphics/material/material.hpp>

#include <cstdint>
#include <memory>
#include <optional>
#include <string>
#include <vector>

namespace pico::detail
{

class MaterialBuffer;
class ShaderVariants;
struct ShaderProgram;

class MaterialRebinder
{
public:
    explicit MaterialRebinder(MaterialBuffer& records) noexcept : records_(records) {}

    [[nodiscard]] Result<> rebind(Material& material, std::shared_ptr<ShaderVariants> variants, std::string shader,
                                  MaterialRef parent);

private:
    struct PlannedLayout
    {
        Material* material = nullptr;
        std::optional<std::uint32_t> record_offset;
    };

    struct TargetShader
    {
        std::shared_ptr<ShaderVariants> variants;
        std::shared_ptr<ShaderProgram> complete_program;
        std::string shader;
        const ShaderBlock* layout = nullptr;
    };

    struct RetiredLayout
    {
        std::shared_ptr<ShaderVariants> variants;
        std::shared_ptr<ShaderProgram> program;
        std::unique_ptr<MaterialValues> values;
    };

    void collect_affected(Material& material, std::vector<PlannedLayout>& plan) const;
    [[nodiscard]] Result<> allocate_records(std::vector<PlannedLayout>& plan, const ShaderBlock* layout);
    void release_records(const std::vector<PlannedLayout>& plan, const ShaderBlock* layout);
    void attach_parent(Material& material, MaterialRef parent);
    void rebuild_layout(const PlannedLayout& planned, const TargetShader& target, std::vector<RetiredLayout>& retired);

    MaterialBuffer& records_;
};

}
