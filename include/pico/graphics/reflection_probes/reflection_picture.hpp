#pragma once

#include <pico/core/api.hpp>
#include <pico/math/types.hpp>

#include <cstddef>
#include <cstdint>
#include <memory>
#include <vector>

namespace pico
{

namespace detail
{
struct GpuTexture;
struct ReflectionPictureAccess;
}

struct ReflectionPictureData
{
    std::uint32_t size = 0;
    Vec3 captured_from{0.0f};
    std::vector<std::byte> blocks;
};

class PICO_API ReflectionPicture
{
public:
    ~ReflectionPicture();

    ReflectionPicture(const ReflectionPicture&) = delete;
    ReflectionPicture& operator=(const ReflectionPicture&) = delete;

    [[nodiscard]] std::uint32_t size() const noexcept { return size_; }
    [[nodiscard]] std::uint32_t mip_count() const noexcept { return mip_count_; }
    [[nodiscard]] const Vec3& captured_from() const noexcept { return captured_from_; }

private:
    friend struct detail::ReflectionPictureAccess;

    ReflectionPicture(std::uint32_t size, std::uint32_t mip_count, const Vec3& captured_from,
                      std::unique_ptr<detail::GpuTexture> gpu) noexcept;

    std::uint32_t size_;
    std::uint32_t mip_count_;
    Vec3 captured_from_;
    std::unique_ptr<detail::GpuTexture> gpu_;
};

using ReflectionPictureRef = std::shared_ptr<const ReflectionPicture>;

}
