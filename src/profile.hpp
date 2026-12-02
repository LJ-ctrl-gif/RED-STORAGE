#pragma once

#include <string>

namespace redstorage {

struct DisplayProfile {
    bool enabled = false;
    long double total_tb = 0.0L;
    long double free_tb = 0.0L;
};

std::string profile_path();
DisplayProfile load_profile();
bool save_profile(const DisplayProfile& profile, std::string& error);
bool validate_profile(const DisplayProfile& profile, std::string& error);

} // namespace redstorage
