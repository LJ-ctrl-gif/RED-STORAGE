#include "storage.hpp"

#include <algorithm>
#include <cstdlib>
#include <limits>
#include <sys/statvfs.h>
#include <vector>

namespace redstorage {
namespace {

std::uint64_t saturated_product(std::uint64_t a, std::uint64_t b) {
    if (a != 0 && b > std::numeric_limits<std::uint64_t>::max() / a) {
        return std::numeric_limits<std::uint64_t>::max();
    }
    return a * b;
}

} // namespace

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
        result.total_bytes = saturated_product(
            unit, static_cast<std::uint64_t>(stats.f_blocks));
        result.available_bytes = saturated_product(
            unit, static_cast<std::uint64_t>(stats.f_bavail));
        result.available_bytes = std::min(result.available_bytes, result.total_bytes);
        result.valid = result.total_bytes > 0;
        if (result.valid) {
            return result;
        }
    }

    StorageInfo result;
    result.error = "No readable storage mount found. Set RED_STORAGE_MOUNT to a valid mount path.";
    return result;
}

std::uint64_t used_bytes(const StorageInfo& info) {
    if (!info.valid || info.total_bytes <= info.available_bytes) {
        return 0;
    }
    return info.total_bytes - info.available_bytes;
}

long double used_percent(const StorageInfo& info) {
    if (!info.valid || info.total_bytes == 0) {
        return 0.0L;
    }
    return (static_cast<long double>(used_bytes(info)) /
            static_cast<long double>(info.total_bytes)) * 100.0L;
}

long double bytes_to_tb(std::uint64_t bytes) {
    return static_cast<long double>(bytes) / 1'000'000'000'000.0L;
}

} // namespace redstorage
