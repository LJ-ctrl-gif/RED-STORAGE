#include "calculator.hpp"
#include "profile.hpp"
#include "storage.hpp"

#include <cmath>
#include <cstdlib>
#include <filesystem>
#include <iostream>
#include <string>

namespace {

bool expect(bool condition, const std::string& message) {
    if (!condition) {
        std::cerr << "FAIL: " << message << '\n';
        return false;
    }
    std::cout << "PASS: " << message << '\n';
    return true;
}

} // namespace

int main() {
    bool ok = true;
    const auto temp = std::filesystem::temp_directory_path() / "red-storage-tests";
    std::error_code ec;
    std::filesystem::remove_all(temp, ec);
    std::filesystem::create_directories(temp, ec);

    setenv("RED_STORAGE_CONFIG", temp.c_str(), 1);

    redstorage::DisplayProfile valid{true, 1.0L, 0.25L};
    std::string error;
    ok &= expect(redstorage::validate_profile(valid, error), "valid profile accepted");

    redstorage::DisplayProfile invalid{true, 1.0L, 1.5L};
    error.clear();
    ok &= expect(!redstorage::validate_profile(invalid, error),
                 "free capacity greater than total is rejected");

    error.clear();
    ok &= expect(redstorage::save_profile(valid, error), "profile saves to disk");

    const auto loaded = redstorage::load_profile();
    ok &= expect(loaded.enabled &&
                 std::fabs(loaded.total_tb - 1.0L) < 0.000001L &&
                 std::fabs(loaded.free_tb - 0.25L) < 0.000001L,
                 "saved profile loads with matching values");

    const auto actual = redstorage::read_storage();
    ok &= expect(actual.valid && actual.total_bytes > 0 &&
                 actual.available_bytes <= actual.total_bytes,
                 "filesystem reader returns consistent values");

    redstorage::StorageInfo sample;
    sample.valid = true;
    sample.total_bytes = 1'000'000'000'000ULL;
    sample.available_bytes = 250'000'000'000ULL;
    ok &= expect(redstorage::used_bytes(sample) == 750'000'000'000ULL,
                 "used bytes are calculated correctly");
    ok &= expect(std::fabs(redstorage::used_percent(sample) - 75.0L) < 0.000001L,
                 "used percentage is calculated correctly");

    sample.available_bytes = sample.total_bytes;
    ok &= expect(redstorage::used_percent(sample) == 0.0L,
                 "empty filesystem reports zero percent used");
    sample.valid = false;
    ok &= expect(redstorage::used_percent(sample) == 0.0L,
                 "invalid filesystem reports safe zero percent");

    long double required_tb = 0.0L;
    error.clear();
    ok &= expect(redstorage::estimate_required_tb(50.0L, 4, required_tb, error) &&
                 std::fabs(required_tb - 0.2L) < 0.000001L,
                 "game-size estimate converts GB to TB");
    error.clear();
    ok &= expect(!redstorage::estimate_required_tb(0.0L, 4, required_tb, error),
                 "zero game size is rejected");
    ok &= expect(redstorage::games_that_fit(1.0L, 100.0L) == 10,
                 "available TB calculates approximate game count");
    ok &= expect(redstorage::games_that_fit(1.0L, 0.0L) == 0,
                 "invalid game size safely returns zero fit");

    redstorage::DisplayProfile disabled{};
    error.clear();
    ok &= expect(redstorage::save_profile(disabled, error),
                 "profile can be reset");
    ok &= expect(!redstorage::load_profile().enabled,
                 "reset profile remains disabled after reload");

    std::filesystem::remove_all(temp, ec);
    return ok ? 0 : 1;
}
