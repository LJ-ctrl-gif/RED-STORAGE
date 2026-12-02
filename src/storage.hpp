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
long double bytes_to_tb(std::uint64_t bytes);

} // namespace redstorage
