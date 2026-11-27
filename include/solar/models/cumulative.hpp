#pragma once

#include <cstdint>

namespace solar::models {

/**
 * @brief Cumulative energy counters reported by the inverter.
 *
 * Energy values are stored in watt-hours to avoid floating-point
 * rounding during storage and serialization.
 */
struct CumulativeTotals {
    std::uint64_t current_day_wh = 0;
    std::uint64_t current_week_wh = 0;
    std::uint64_t current_month_wh = 0;
    std::uint64_t current_year_wh = 0;
    std::uint64_t lifetime_wh = 0;
    std::uint64_t since_reset_wh = 0;

    /// Unix timestamp in milliseconds (UTC).
    std::uint64_t timestamp_ms = 0;
};

} // namespace solar::models
