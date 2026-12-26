#pragma once

#include <pico/core/api.hpp>
#include <pico/core/result.hpp>
#include <pico/filesystem/file_system.hpp>
#include <pico/filesystem/organization.hpp>

#include <string_view>

namespace pico::detail
{

struct DefaultMountDesc
{
    std::string_view organization = DEFAULT_ORGANIZATION;
    std::string_view application_name;
    std::string_view engine_assets = "engine";
    std::string_view project_assets;
    std::string_view editor_assets;
    bool packaged = false;
};

[[nodiscard]] PICO_API Result<> mount_defaults(FileSystem& files, const DefaultMountDesc& desc);

}
