#pragma once

#include <pico/terrain/terrain_tile_source.hpp>
#include <pico/terrain/terrain_tiles.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <map>
#include <memory>
#include <set>

namespace pico::detail
{

class TerrainTileStream
{
public:
    explicit TerrainTileStream(std::shared_ptr<TerrainTileSource> source) noexcept;

    void request_children(const TerrainTiles& tiles, const TerrainTileId& parent, float importance);
    [[nodiscard]] bool update(TerrainTiles& tiles, std::uint64_t frame);
    [[nodiscard]] bool load_now(TerrainTiles& tiles, const TerrainTileId& tile);
    [[nodiscard]] bool finish_loading(TerrainTiles& tiles);
    void retry_failed();
    void keep_loaded(const TerrainTileId& tile);
    void stop_keeping() noexcept { kept_.clear(); }

private:
    enum class State : std::uint8_t
    {
        WAITING,
        LOADING,
        LOADED,
        FAILED,
    };

    struct Group
    {
        State state = State::WAITING;
        float importance = 0.0f;
        std::uint64_t last_requested = 0;
        std::array<JobFuture<Result<TerrainTileRef>>, TERRAIN_CHILDREN> loading;
    };

    using Groups = std::map<TerrainTileId, Group>;

    static void wait_for(const Group& group);
    void start_most_important(const TerrainTiles& tiles);
    void start(const TerrainTileId& parent, Group& group);
    [[nodiscard]] bool finish(TerrainTiles& tiles, const TerrainTileId& parent, Group& group);
    [[nodiscard]] bool unload_unused(TerrainTiles& tiles);
    [[nodiscard]] std::size_t loading_count() const;

    std::shared_ptr<TerrainTileSource> source_;
    Groups groups_;
    std::set<TerrainTileId> kept_;
    std::uint64_t frame_ = 0;
};

}
