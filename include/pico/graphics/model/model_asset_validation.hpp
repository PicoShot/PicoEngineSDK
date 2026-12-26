#pragma once

namespace pico
{
struct ModelAsset;
}

namespace pico::detail
{

[[nodiscard]] bool is_consistent(const ModelAsset& asset) noexcept;

}
