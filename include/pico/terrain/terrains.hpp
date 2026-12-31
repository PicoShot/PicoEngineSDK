#pragma once

#include <pico/assets/asset_ref.hpp>
#include <pico/core/api.hpp>
#include <pico/math/ray.hpp>
#include <pico/math/types.hpp>
#include <pico/terrain/editing/terrain_sculpting.hpp>
#include <pico/terrain/editing/terrain_stamp.hpp>
#include <pico/terrain/terrain_surface.hpp>
#include <pico/world/components/core/transform.hpp>
#include <pico/world/entity.hpp>

#include <cstdint>
#include <functional>
#include <limits>
#include <memory>
#include <optional>
#include <string_view>
#include <vector>

namespace pico
{

class JobSystem;
class TerrainPlayChanges;
class TerrainSource;
class TerrainStroke;
class World;
struct TerrainLayer;

struct TerrainHit
{
    Entity terrain;
    Vec3 position{0.0f};
    Vec3 normal{0.0f, 1.0f, 0.0f};
    float distance = 0.0f;
};

struct PlantOnTerrain
{
    Entity terrain;
    std::string_view name;
    AssetRef<Model> model;
    Transform place;
};

class PICO_API Terrains
{
public:
    Terrains(World& world, JobSystem& jobs);
    ~Terrains();

    Terrains(const Terrains&) = delete;
    Terrains& operator=(const Terrains&) = delete;

    void set_source(TerrainSource* source);
    void update();

    [[nodiscard]] std::optional<float> height_at(const Vec3& position) const;
    [[nodiscard]] std::optional<Vec3> normal_at(const Vec3& position) const;
    [[nodiscard]] const TerrainLayer* layer_at(const Vec3& position) const;
    [[nodiscard]] std::optional<TerrainHit> raycast(const Ray& ray,
                                                    float max_distance = std::numeric_limits<float>::max()) const;

    [[nodiscard]] std::vector<PlantOnTerrain> find_plants(const Vec3& position, float radius,
                                                          std::string_view name = {}) const;

    bool edit(const Vec3& position, const TerrainSculpting& sculpting, float seconds);
    bool edit(const Vec3& position, const TerrainStamp& stamp);
    bool paint(const Vec3& position, std::string_view layer, const TerrainBrush& brush, float seconds = 1.0f);
    bool set_hole(const Vec3& position, float radius, bool is_hole = true);
    std::vector<PlantOnTerrain> remove_plants(const Vec3& position, float radius, std::string_view name = {});
    void restore_ground();

private:
    using GroundChange = std::function<bool(TerrainStroke& stroke, const Vec3& place)>;

    bool change_ground(const Vec3& position, float radius, const GroundChange& change);

    World& world_;
    std::unique_ptr<TerrainPlayChanges> changes_;
    TerrainSource* source_ = nullptr;
    std::uint64_t frame_ = 0;
};

}
