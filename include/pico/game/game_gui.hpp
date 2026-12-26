#pragma once

namespace pico
{

class World;

class GameGui
{
public:
    virtual ~GameGui() = default;

    virtual void draw(World& world) = 0;
};

}
