#pragma once

#include <pico/core/api.hpp>
#include <pico/core/result.hpp>

#include <filesystem>
#include <memory>

namespace pico
{

class PICO_API DirectoryWatcher
{
public:
    [[nodiscard]] static Result<DirectoryWatcher> watch_recursively(const std::filesystem::path& directory);

    DirectoryWatcher(DirectoryWatcher&&) noexcept;
    DirectoryWatcher& operator=(DirectoryWatcher&&) noexcept;
    ~DirectoryWatcher();

    [[nodiscard]] bool take_changes();
    [[nodiscard]] bool is_watching() const noexcept;

private:
    struct PendingNotification;

    explicit DirectoryWatcher(std::unique_ptr<PendingNotification> notification) noexcept;

    std::unique_ptr<PendingNotification> notification_;
};

}
