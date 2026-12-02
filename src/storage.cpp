#include "storage.hpp"

#include <cstdlib>
#include <sys/statvfs.h>
#include <vector>

namespace redstorage {

StorageInfo read_storage() {
    std::vector<std::string> candidates;

    if (const char* override_path = std::getenv("RED_STORAGE_MOUNT")) {
        if (*override_path != '\0') {
            candidates.emplace_back(override_path);
        }
    }

    candidates.emplace_back("/user");
    candidates.emplace_back("/data");
    candidates.emplace_back("/");

    for (const auto& path : candidates) {
        struct statvfs stats {};
        if (::statvfs(path.c_str(), &stats) != 0) {
            continue;
        }

        const auto unit = static_cast<std::uint64_t>(
            stats.f_frsize != 0 ? stats.f_frsize : stats.f_bsize);

        StorageInfo result;
        result.mount_point = path;
        result.total_bytes = unit * static_cast<std::uint64_t>(stats.f_blocks);
        result.available_bytes = unit * static_cast<std::uint64_t>(stats.f_bavail);
        result.valid = result.total_bytes > 0;
        if (result.valid) {
            return result;
        }
    }

    StorageInfo result;
    result.error = "No readable storage mount found. Set RED_STORAGE_MOUNT to a valid mount path.";
    return result;
}

long double bytes_to_tb(std::uint64_t bytes) {
    return static_cast<long double>(bytes) / 1'000'000'000'000.0L;
}

} // namespace redstorage
