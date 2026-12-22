#pragma once

namespace pico
{

class AssetManager;
class InputSystem;
class JobSystem;
class Physics;
class SceneCanvas;
class World;

struct GameContext
{
    World& world;
    Physics& physics;
    InputSystem& input;
    AssetManager& assets;
    SceneCanvas& canvas;
    JobSystem& jobs;
};

}
