#pragma once

#include <string>
#include <vector>

namespace pico
{

struct ProjectBuildSettings
{
    bool all_scenes = true;
    bool developer_gui = false;
    std::vector<std::string> scenes;

    bool operator==(const ProjectBuildSettings&) const = default;
};

}
