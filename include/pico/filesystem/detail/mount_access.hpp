#pragma once

#include <pico/core/api.hpp>
#include <pico/filesystem/detail/file_backend.hpp>
#include <pico/filesystem/file_system.hpp>

#include <memory>
#include <string>
#include <string_view>
#include <utility>

namespace pico::detail
{

struct MountOptions
{
    std::string root;
    int priority = 0;
    bool writable = false;
    MountLayer layer = MountLayer::SOURCE;
};

struct MountAccess
{
    PICO_API static void mount(FileSystem& files, std::string_view prefix, std::shared_ptr<FileBackend> backend,
                               MountOptions options = {});
    static void unmount(FileSystem& files, std::string_view prefix);

    template <class Backend, class... Args>
    static void mount(FileSystem& files, std::string_view prefix, MountOptions options, Args&&... args)
    {
        mount(files, prefix, std::make_shared<Backend>(std::forward<Args>(args)...), std::move(options));
    }
};

}
