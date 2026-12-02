#pragma once

#include <cstdint>
#include <string>

namespace redstorage {

// Game sizes use decimal GB (1 GB = 1,000,000,000 bytes).
bool estimate_required_tb(long double game_size_gb,
                          std::uint64_t game_count,
                          long double& required_tb,
                          std::string& error);
std::uint64_t games_that_fit(long double available_tb,
                             long double game_size_gb);

} // namespace redstorage
