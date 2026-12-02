#include "profile.hpp"

#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <string>

namespace redstorage {

std::string profile_path() {
    if (const char* override_dir = std::getenv("RED_STORAGE_CONFIG")) {
        if (*override_dir != '\0') {
            return (std::filesystem::path(override_dir) / "profile.ini").string();
        }
    }

    if (const char* home = std::getenv("HOME")) {
        return (std::filesystem::path(home) / ".red-storage" / "profile.ini").string();
    }

    return (std::filesystem::current_path() / "red-storage-profile.ini").string();
}

DisplayProfile load_profile() {
    DisplayProfile profile;
    std::ifstream input(profile_path());
    if (!input) {
        return profile;
    }

    std::string key;
    while (input >> key) {
        if (key == "enabled") {
            int value = 0;
            input >> value;
            profile.enabled = (value == 1);
        } else if (key == "total_tb") {
            input >> profile.total_tb;
        } else if (key == "free_tb") {
            input >> profile.free_tb;
        } else {
            std::string ignored;
            std::getline(input, ignored);
        }
    }

    std::string error;
    if (!validate_profile(profile, error)) {
        return DisplayProfile{};
    }
    return profile;
}

bool validate_profile(const DisplayProfile& profile, std::string& error) {
    if (!profile.enabled) {
        return true;
    }
    if (!(profile.total_tb > 0.0L) || !(profile.free_tb >= 0.0L)) {
        error = "Values must be positive (total) and non-negative (free).";
        return false;
    }
    if (profile.free_tb > profile.total_tb) {
        error = "Free TB cannot be greater than total TB.";
        return false;
    }
    if (profile.total_tb > 1000.0L) {
        error = "Total TB is outside the supported profile range.";
        return false;
    }
    return true;
}

bool save_profile(const DisplayProfile& profile, std::string& error) {
    if (!validate_profile(profile, error)) {
        return false;
    }

    const std::filesystem::path destination(profile_path());
    std::error_code ec;
    std::filesystem::create_directories(destination.parent_path(), ec);
    if (ec) {
        error = "Cannot create profile directory: " + ec.message();
        return false;
    }

    const auto temporary = destination.string() + ".tmp";
    {
        std::ofstream output(temporary, std::ios::trunc);
        if (!output) {
            error = "Cannot open profile file for writing.";
            return false;
        }
        output << "enabled " << (profile.enabled ? 1 : 0) << '\n'
               << std::setprecision(12)
               << "total_tb " << profile.total_tb << '\n'
               << "free_tb " << profile.free_tb << '\n';
        if (!output.good()) {
            error = "Failed while writing profile.";
            return false;
        }
    }

    std::filesystem::rename(temporary, destination, ec);
    if (ec) {
        std::filesystem::remove(temporary);
        error = "Cannot replace profile file: " + ec.message();
        return false;
    }
    return true;
}

} // namespace redstorage
