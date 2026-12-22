#pragma once

#include <entt/core/fwd.hpp>

#include <vector>

namespace pico
{
class World;
}

namespace pico::detail
{

class GameStorageScope
{
public:
    explicit GameStorageScope(World& world);
    ~GameStorageScope();

    GameStorageScope(const GameStorageScope&) = delete;
    GameStorageScope& operator=(const GameStorageScope&) = delete;

private:
    World& world_;
    std::vector<entt::id_type> existing_;
};

}
