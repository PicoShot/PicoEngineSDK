#pragma once

#include <entt/entity/fwd.hpp>
#include <entt/entity/registry.hpp>

#include <cstddef>
#include <vector>

namespace pico
{
class JobSystem;
}

namespace pico::detail
{

class TransformPropagator
{
public:
    explicit TransformPropagator(JobSystem* jobs) noexcept : jobs_(jobs) {}

    void update(entt::registry& registry);

private:
    struct Node
    {
        entt::entity entity;
        entt::entity parent;
        entt::entity first_child;
    };

    void collect_roots(entt::registry& registry);
    void collect_descendants(entt::registry& registry);
    void mark_changed(entt::registry& registry) const;
    void compute_matrices(entt::registry& registry) const;

    JobSystem* jobs_;
    std::vector<Node> nodes_;
    std::vector<std::size_t> level_ends_;
};

}
