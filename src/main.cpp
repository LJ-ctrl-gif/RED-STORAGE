#include "calculator.hpp"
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

std::string json_escape(const std::string& value) {
    std::string out;
    for (unsigned char ch : value) {
        switch (ch) {
            case '"': out += "\\\""; break;
            case '\\': out += "\\\\"; break;
            case '\b': out += "\\b"; break;
            case '\f': out += "\\f"; break;
            case '\n': out += "\\n"; break;
            case '\r': out += "\\r"; break;
            case '\t': out += "\\t"; break;
            default:
                if (ch < 0x20) {
                    const char hex[] = "0123456789abcdef";
                    out += "\\u00";
                    out += hex[(ch >> 4) & 0x0f];
                    out += hex[ch & 0x0f];
                } else {
                    out += static_cast<char>(ch);
                }
        }
    }
    return out;
}

void show_actual() {
    const auto info = redstorage::read_storage();
    if (!info.valid) {
        std::cout << "\n[ERROR] " << info.error << "\n";
        return;
    }

    std::cout << std::fixed << std::setprecision(3);
    std::cout << "\n[ACTUAL FILESYSTEM DATA]\n";
    std::cout << "Mount:       " << info.mount_point << "\n";
    std::cout << "Total:       " << redstorage::bytes_to_tb(info.total_bytes) << " TB\n";
    std::cout << "Available:   " << redstorage::bytes_to_tb(info.available_bytes) << " TB\n";
    std::cout << "Used:        " << redstorage::bytes_to_tb(redstorage::used_bytes(info)) << " TB\n";
    std::cout << "Used:        " << redstorage::used_percent(info) << "%\n";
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

void estimate_games() {
    long double size_gb = 0.0L;
    std::uint64_t count = 0;
    std::cout << "\nGame size (GB): ";
    if (!(std::cin >> size_gb)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid game size.\n";
        return;
    }
    std::cout << "Number of games: ";
    if (!(std::cin >> count)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid game count.\n";
        return;
    }

    long double required_tb = 0.0L;
    std::string error;
    if (!redstorage::estimate_required_tb(size_gb, count, required_tb, error)) {
        std::cout << "[ERROR] " << error << "\n";
        return;
    }

    std::cout << std::fixed << std::setprecision(3);
    std::cout << "Estimated space required: " << required_tb << " TB\n";
    const auto actual = redstorage::read_storage();
    if (actual.valid) {
        const long double available_tb = redstorage::bytes_to_tb(actual.available_bytes);
        std::cout << "Actual available space:  " << available_tb << " TB\n";
        std::cout << "Approx. same-size games fitting: "
                  << redstorage::games_that_fit(available_tb, size_gb) << "\n";
        std::cout << (required_tb <= available_tb
                          ? "Estimate fits current available space.\n"
                          : "Estimate exceeds current available space.\n");
    } else {
        std::cout << "Actual storage unavailable: " << actual.error << "\n";
    }
    std::cout << "Estimate excludes updates, DLC, patches, and temporary install space.\n";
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

void print_json_report() {
    const auto info = redstorage::read_storage();
    std::cout << std::fixed << std::setprecision(6);
    std::cout << "{\n";
    std::cout << "  \"source\": \"actual_filesystem\",\n";
    std::cout << "  \"valid\": " << (info.valid ? "true" : "false") << ",\n";
    if (info.valid) {
        std::cout << "  \"mount_point\": \"" << json_escape(info.mount_point) << "\",\n";
        std::cout << "  \"total_bytes\": " << info.total_bytes << ",\n";
        std::cout << "  \"available_bytes\": " << info.available_bytes << ",\n";
        std::cout << "  \"used_bytes\": " << redstorage::used_bytes(info) << ",\n";
        std::cout << "  \"total_tb\": " << redstorage::bytes_to_tb(info.total_bytes) << ",\n";
        std::cout << "  \"available_tb\": " << redstorage::bytes_to_tb(info.available_bytes) << ",\n";
        std::cout << "  \"used_percent\": " << redstorage::used_percent(info) << "\n";
    } else {
        std::cout << "  \"error\": \"" << json_escape(info.error) << "\"\n";
    }
    std::cout << "}\n";
}

void print_help(const char* executable) {
    std::cout << "RED//STORAGE core\n"
              << "Usage: " << executable << " [--json | --help]\n"
              << "  --json  Print actual filesystem measurements as JSON and exit.\n"
              << "  --help  Show this help message.\n";
}

} // namespace

int main(int argc, char** argv) {
    if (argc > 1) {
        const std::string argument = argv[1];
        if (argument == "--json") {
            print_json_report();
            return 0;
        }
        if (argument == "--help") {
            print_help(argv[0]);
            return 0;
        }
        std::cerr << "Unknown option: " << argument << "\n";
        print_help(argv[0]);
        return 2;
    }

    while (true) {
        print_header();
        std::cout << "1. Read actual storage\n";
        std::cout << "2. View editable profile\n";
        std::cout << "3. Edit profile (TB)\n";
        std::cout << "4. Reset profile\n";
        std::cout << "5. Game size calculator\n";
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
            case 5: estimate_games(); break;
            case 0: return 0;
            default: std::cout << "Unknown selection.\n"; break;
        }

        std::cout << "\nPress Enter to continue...";
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cin.get();
    }
    return 0;
}
