#pragma once

#include <chrono>
#include <cstdint>

namespace solar::time {

/**
 * @brief Get the current Unix timestamp in milliseconds.
 *
 * The system clock must have been synchronized before this function
 * is called.
 *
 * @return Milliseconds elapsed since 1970-01-01 00:00:00 UTC.
 */
[[nodiscard]]
inline std::uint64_t unixTimeMilliseconds() noexcept {
    const auto now = std::chrono::system_clock::now();
    const auto milliseconds =
        std::chrono::duration_cast<std::chrono::milliseconds>(
            now.time_since_epoch());

    return static_cast<std::uint64_t>(milliseconds.count());
}

} // namespace solar::time
