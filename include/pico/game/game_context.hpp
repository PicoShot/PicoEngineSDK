#pragma once

#include <pico/core/api.hpp>
#include <pico/core/assert.hpp>
#include <pico/game/game_audio.hpp>
#include <pico/game/game_control.hpp>
#include <pico/game/game_data.hpp>
#include <pico/game/game_graphics.hpp>
#include <pico/game/game_time.hpp>
#include <pico/game/spawner.hpp>
#include <pico/math/types.hpp>
#include <pico/world/entity.hpp>

#include <functional>
#include <optional>

namespace pico
{

class Application;
class AssetManager;
class Audio;
class FileSystem;
class InputSystem;
class JobSystem;
class MaterialAssets;
class ModelAssets;
class Physics;
class PrefabAssets;
class Renderer;
class SceneCanvas;
class SceneManager;
class Terrains;
class World;

struct GameContext
{
    World& world;
    Physics& physics;
    Terrains& terrains;
    Audio& audio;
    InputSystem& input;
    AssetManager& assets;
    const FileSystem& files;
    SceneCanvas& canvas;
    JobSystem& jobs;
    SceneManager& scenes;
    GameTime time;
    GameControl game;
    GameGraphics& graphics;
    GameAudio& audio_settings;
    ModelAssets* models = nullptr;
    MaterialAssets* materials = nullptr;
    PrefabAssets* prefabs = nullptr;
    Renderer* renderer = nullptr;
    GameData* game_data = nullptr;
    Spawner* spawner = nullptr;

    Entity spawn(const AssetKey& asset, const Vec3& position = Vec3(0.0f),
                 const std::optional<Quat>& rotation = std::nullopt, const EntitySpawnOptions& options = {}) const
    {
        if (!spawner)
        {
            PICO_PANIC("Models and prefabs can be spawned only while the game runs");
        }
        return spawner->spawn(asset, position, rotation, options);
    }

    template <reflect::ReflectedStruct T> [[nodiscard]] T& data() const
    {
        if (!game_data)
        {
            PICO_PANIC("Game data exists only while the game runs");
        }
        return game_data->get<T>();
    }
};

[[nodiscard]] PICO_API GameContext make_game_context(Application& app, InputSystem& input, ModelAssets& models,
                                                     MaterialAssets& materials, PrefabAssets& prefabs,
                                                     SceneManager& scenes, GameGraphics& graphics,
                                                     GameAudio& audio_settings, std::function<void()> quit);

}
