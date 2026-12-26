#pragma once

#include <pico/core/api.hpp>
#include <pico/core/result.hpp>
#include <pico/graphics/reflection_probes/reflection_picture_source.hpp>
#include <pico/graphics/reflection_probes/reflection_probe.hpp>

#include <cstdint>
#include <memory>
#include <optional>

namespace pico
{

class Renderer;

namespace detail
{
class ReflectionProbeSystem;
}

struct ReflectionProbeStatus
{
    bool has_picture = false;
    bool is_updating = false;
    std::uint32_t picture_size = 0;
};

struct ReflectionBake
{
    std::uint64_t probe = 0;
    ReflectionPictureData picture;
};

class PICO_API ReflectionProbes
{
public:
    static constexpr std::uint32_t MAX_VISIBLE = 128;

    ~ReflectionProbes();

    ReflectionProbes(const ReflectionProbes&) = delete;
    ReflectionProbes& operator=(const ReflectionProbes&) = delete;

    void submit(const ReflectionProbeDesc& probe);
    void hold_captures() noexcept;
    void set_updates_with_edits(bool enabled) noexcept;
    [[nodiscard]] ReflectionProbeStatus status(std::uint64_t probe) const noexcept;

    void set_pictures(ReflectionPictureSource* pictures) noexcept { pictures_ = pictures; }
    [[nodiscard]] ReflectionPictureRef find_picture(AssetId picture) const;
    [[nodiscard]] ReflectionProbeSize largest_picture() const noexcept;
    [[nodiscard]] Result<ReflectionPictureRef> upload(const ReflectionPictureData& picture);

    void request_bake(std::uint64_t probe);
    [[nodiscard]] bool is_baking() const noexcept;
    [[nodiscard]] std::optional<ReflectionBake> take_bake();

    void show_preview(std::uint64_t probe) noexcept;

private:
    friend class Renderer;

    explicit ReflectionProbes(std::unique_ptr<detail::ReflectionProbeSystem> system) noexcept;

    std::unique_ptr<detail::ReflectionProbeSystem> system_;
    ReflectionPictureSource* pictures_ = nullptr;
};

}
