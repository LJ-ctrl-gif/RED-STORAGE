#include "calculator.hpp"

#include <cmath>
#include <limits>

namespace redstorage {

bool estimate_required_tb(long double game_size_gb,
                          std::uint64_t game_count,
                          long double& required_tb,
                          std::string& error) {
    required_tb = 0.0L;
    if (!std::isfinite(game_size_gb) || game_size_gb <= 0.0L) {
        error = "Game size must be a finite number greater than zero.";
        return false;
    }
    if (game_count == 0) {
        error = "Game count must be at least one.";
        return false;
    }

    required_tb = (game_size_gb * static_cast<long double>(game_count)) / 1000.0L;
    if (!std::isfinite(required_tb) ||
        required_tb > std::numeric_limits<long double>::max() / 2.0L) {
        error = "The requested estimate is too large.";
        required_tb = 0.0L;
        return false;
    }
    error.clear();
    return true;
}

std::uint64_t games_that_fit(long double available_tb,
                             long double game_size_gb) {
    if (!std::isfinite(available_tb) || !std::isfinite(game_size_gb) ||
        available_tb <= 0.0L || game_size_gb <= 0.0L) {
        return 0;
    }
    const long double count = (available_tb * 1000.0L) / game_size_gb;
    if (count >= static_cast<long double>(
                     std::numeric_limits<std::uint64_t>::max())) {
        return std::numeric_limits<std::uint64_t>::max();
    }
    return static_cast<std::uint64_t>(count);
}

} // namespace redstorage
