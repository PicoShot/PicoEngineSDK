#pragma once

#include <pico/core/api.hpp>
#include <pico/engine_build_id.hpp>
#include <pico/game/game_context.hpp>
#include <pico/reflection/describe.hpp>
#include <pico/world/component_registry.hpp>
#include <pico/world/world.hpp>

#include <string>
#include <type_traits>
#include <vector>

#if defined(_WIN32)
#define PICO_GAME_EXPORT __declspec(dllexport)
#else
#define PICO_GAME_EXPORT __attribute__((visibility("default")))
#endif

#define PICO_GAME_MODULE(register_function)                                                                            \
    extern "C" PICO_GAME_EXPORT const char* pico_game_engine_build_id() noexcept                                       \
    {                                                                                                                  \
        return PICO_ENGINE_BUILD_ID;                                                                                   \
    }                                                                                                                  \
    extern "C" PICO_GAME_EXPORT void pico_register_game(::pico::GameModule& game)                                      \
    {                                                                                                                  \
        register_function(game);                                                                                       \
    }

namespace pico
{

class PICO_API GameModule
{
public:
    explicit GameModule(ComponentRegistry& components) noexcept : components_(components) {}

    GameModule(const GameModule&) = delete;
    GameModule& operator=(const GameModule&) = delete;

    template <reflect::ReflectedStruct T> void component();
    template <class T> void system(SystemPhase phase);

    void start_systems(GameContext& context) const;

    [[nodiscard]] std::size_t component_count() const noexcept { return component_count_; }
    [[nodiscard]] std::size_t system_count() const noexcept { return systems_.size(); }
    [[nodiscard]] const std::vector<std::string>& problems() const noexcept { return problems_; }

private:
    struct SystemEntry
    {
        void (*start)(GameContext& context, SystemPhase phase);
        SystemPhase phase;
    };

    void report_taken_name(std::string_view name);

    ComponentRegistry& components_;
    std::vector<SystemEntry> systems_;
    std::vector<std::string> problems_;
    std::size_t component_count_ = 0;
};

template <reflect::ReflectedStruct T> void GameModule::component()
{
    static_assert(!detail::engine_managed<T>, "This component is managed by the engine");
    if (components_.types().is_name_taken<T>())
    {
        report_taken_name(reflect::description_of<T>.name);
        return;
    }
    const auto count = components_.components().size();
    components_.register_component<T>(UnknownFields::KEEP);
    component_count_ += components_.components().size() - count;
}

template <class T> void GameModule::system(SystemPhase phase)
{
    static_assert(std::is_base_of_v<System, T>, "Systems derive from pico::System");
    static_assert(std::is_constructible_v<T, GameContext&> || std::is_default_constructible_v<T>,
                  "Game systems are constructed from pico::GameContext& or without arguments");
    systems_.push_back({.start =
                            [](GameContext& context, SystemPhase system_phase)
                        {
                            if constexpr (std::is_constructible_v<T, GameContext&>)
                            {
                                context.world.add_system<T>(system_phase, context);
                            }
                            else
                            {
                                context.world.add_system<T>(system_phase);
                            }
                        },
                        .phase = phase});
}

}
