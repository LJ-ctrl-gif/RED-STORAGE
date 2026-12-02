#pragma once

#include <cstdint>
#include <string>

namespace redstorage {

struct StorageInfo {
    std::string mount_point;
    std::uint64_t total_bytes = 0;
    std::uint64_t available_bytes = 0;
    bool valid = false;
    std::string error;
};

StorageInfo read_storage();
std::uint64_t used_bytes(const StorageInfo& info);
long double used_percent(const StorageInfo& info);
long double bytes_to_tb(std::uint64_t bytes);

} // namespace redstorage
