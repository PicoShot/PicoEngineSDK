#pragma once

#include <pico/core/api.hpp>
#include <pico/core/result.hpp>
#include <pico/graphics/texture/texture.hpp>

#include <cstdint>
#include <memory>

namespace pico
{

class PICO_API TextureUpload
{
public:
    ~TextureUpload();
    TextureUpload(TextureUpload&&) noexcept;
    TextureUpload& operator=(TextureUpload&&) noexcept;

    [[nodiscard]] Result<TextureRef> advance(std::uint64_t byte_budget);
    [[nodiscard]] std::uint64_t last_advance_bytes() const noexcept;

private:
    friend class TextureLibrary;
    struct Impl;

    explicit TextureUpload(std::unique_ptr<Impl> impl) noexcept;

    std::unique_ptr<Impl> impl_;
};

}
