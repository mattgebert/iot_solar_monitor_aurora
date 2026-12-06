#pragma once

#include <string>

namespace solar::config {

/**
 * @brief Configuration for the Rock4 device.
 *
 * Specifies the serial device path for communication with the inverter.
 * This is required for RS-485 communication with the inverter.
 */
struct Rock4Config {
    std::string serial_device = "/dev/ttyS2";
};

} // namespace solar::config
