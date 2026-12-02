#include "profile.hpp"
#include "storage.hpp"

#include <iomanip>
#include <iostream>
#include <limits>
#include <string>

namespace {

void print_header() {
    std::cout << "\n";
    std::cout << "========================================\n";
    std::cout << "             RED//STORAGE               \n";
    std::cout << "       PS4 STORAGE DASHBOARD CORE       \n";
    std::cout << "========================================\n";
}

void show_actual() {
    const auto info = redstorage::read_storage();
    if (!info.valid) {
        std::cout << "\n[ERROR] " << info.error << "\n";
        return;
    }

    const auto used = info.total_bytes >= info.available_bytes
        ? info.total_bytes - info.available_bytes : 0;

    std::cout << std::fixed << std::setprecision(3);
    std::cout << "\n[ACTUAL FILESYSTEM DATA]\n";
    std::cout << "Mount:       " << info.mount_point << "\n";
    std::cout << "Total:       " << redstorage::bytes_to_tb(info.total_bytes) << " TB\n";
    std::cout << "Available:   " << redstorage::bytes_to_tb(info.available_bytes) << " TB\n";
    std::cout << "Used:        " << redstorage::bytes_to_tb(used) << " TB\n";
}

void show_profile() {
    const auto profile = redstorage::load_profile();
    std::cout << std::fixed << std::setprecision(3);
    std::cout << "\n[EDITABLE DISPLAY PROFILE]\n";
    if (!profile.enabled) {
        std::cout << "No custom profile saved.\n";
        return;
    }
    std::cout << "Custom total: " << profile.total_tb << " TB\n";
    std::cout << "Custom free:  " << profile.free_tb << " TB\n";
    std::cout << "These values affect this app's profile view only.\n";
}

void edit_profile() {
    redstorage::DisplayProfile profile;
    std::cout << "\nEnter custom total capacity in TB: ";
    if (!(std::cin >> profile.total_tb)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid number.\n";
        return;
    }

    std::cout << "Enter custom free capacity in TB: ";
    if (!(std::cin >> profile.free_tb)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid number.\n";
        return;
    }

    profile.enabled = true;
    std::string error;
    if (!redstorage::save_profile(profile, error)) {
        std::cout << "[ERROR] " << error << "\n";
        return;
    }
    std::cout << "[SAVED] Custom profile stored at " << redstorage::profile_path() << "\n";
}

void reset_profile() {
    redstorage::DisplayProfile profile;
    std::string error;
    if (!redstorage::save_profile(profile, error)) {
        std::cout << "[ERROR] " << error << "\n";
        return;
    }
    std::cout << "[OK] Custom profile disabled. Actual filesystem readings are unchanged.\n";
}

} // namespace

int main() {
    while (true) {
        print_header();
        std::cout << "1. Read actual storage\n";
        std::cout << "2. View editable profile\n";
        std::cout << "3. Edit profile (TB)\n";
        std::cout << "4. Reset profile\n";
        std::cout << "0. Exit\n";
        std::cout << "\nSelect: ";

        int choice = -1;
        if (!(std::cin >> choice)) {
            if (std::cin.eof()) {
                break;
            }
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid selection.\n";
            continue;
        }

        switch (choice) {
            case 1: show_actual(); break;
            case 2: show_profile(); break;
            case 3: edit_profile(); break;
            case 4: reset_profile(); break;
            case 0: return 0;
            default: std::cout << "Unknown selection.\n"; break;
        }

        std::cout << "\nPress Enter to continue...";
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cin.get();
    }
    return 0;
}
