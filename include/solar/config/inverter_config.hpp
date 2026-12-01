#include <cstdint>

namespace solar::config {

/**
 * @brief Configuration for the inverter
 *
 * Specifies the device path for the inverter,
 * which is used to establish communication with the inverter hardware.
 * Required for RS-485 communication with the inverter.
 */
struct InverterConfig {
    std::uint8_t inverter_address = 2;
};

} // namespace solar::config
