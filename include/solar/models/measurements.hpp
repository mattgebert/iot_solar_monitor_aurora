#pragma once

#include <cmath>
#include <cstdint>

namespace solar::models {

/**
 * @brief Snapshot of inverter operating measurements.
 *
 * All values represent a single acquisition from the inverter.
 * Power is expressed in watts, current in amperes, voltage in volts,
 * temperature in degrees Celsius, and time as a Unix timestamp in
 * milliseconds since the Unix epoch (UTC).
 */
struct InverterMeasurement {
    // Input 1
    float input1_power_w = 0.0F;
    float input2_power_w = 0.0F;
    float input1_current_a = 0.0F;

    // Input 2
    float input2_current_a = 0.0F;
    float input1_voltage_v = 0.0F;
    float input2_voltage_v = 0.0F;

    // Grid
    float grid_power_w = 0.0F;
    float grid_current_a = 0.0F;
    float grid_voltage_v = 0.0F;
    float frequency_hz = 0.0F;

    // System
    float inverter_temp_c = 0.0F;
    float booster_temp_c = 0.0F;

    // Unix timestamp in milliseconds (UTC).
    std::uint64_t timestamp_ms = 0;

    // Calculate DC/AC conversion efficiency.
    // Returns false if input power is invalid.

    /**
     * @brief Calculate DC-to-AC conversion efficiency.
     *
     * @param[out] efficiency Calculated efficiency percentage.
     *
     * @retval true Efficiency was successfully calculated.
     * @retval false Input values were invalid.
     */
    bool conversionEfficiencyPercent(float &efficiency) const noexcept {
        const float input_power = input1_power_w + input2_power_w;

        if (!std::isfinite(input_power) || !std::isfinite(grid_power_w) ||
            input_power <= 0.0F) {
            return false;
        }

        efficiency = (grid_power_w / input_power) * 100.0F;
        return true;
    }
};

} // namespace solar::models
