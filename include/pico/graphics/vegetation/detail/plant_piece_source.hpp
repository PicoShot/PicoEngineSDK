#pragma once

#include <pico/core/result.hpp>
#include <pico/graphics/vegetation/detail/plant_form.hpp>
#include <pico/graphics/vegetation/detail/plant_piece.hpp>

#include <memory>
#include <utility>
#include <vector>

namespace pico
{
class MaterialLibrary;
class MaterialPipelines;
class MeshLibrary;
class Model;
}

namespace pico::detail
{

struct PlantPieceTools
{
    MeshLibrary& meshes;
    MaterialLibrary& materials;
    MaterialPipelines& pipelines;
    bool waits_for_pipelines = false;
};

class PlantPieceSource
{
public:
    [[nodiscard]] static Result<PlantPieceSource> create(const PlantPieceTools& tools);

    [[nodiscard]] bool is_ready(const PlantForm& form);
    [[nodiscard]] std::vector<PlantPiece> make(const PlantForm& form) const;

private:
    PlantPieceSource(const PlantPieceTools& tools, MeshRef card_mesh) noexcept
        : tools_(tools), card_mesh_(std::move(card_mesh))
    {
    }

    [[nodiscard]] bool are_pipelines_ready(const Model& model) const;
    [[nodiscard]] bool are_card_pipelines_ready();
    [[nodiscard]] Result<PlantPiece> make_card(const PlantForm& form) const;

    PlantPieceTools tools_;
    MeshRef card_mesh_;
    MaterialRef blank_card_;
};

}
