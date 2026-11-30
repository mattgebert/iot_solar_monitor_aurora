#pragma once

// Standard
#include <memory>

// Internal
#include "solar/config/inverter_config.hpp"
#include "solar/models/inverter_state.hpp"

// External
#include "ABBAurora.h"

namespace solar::inverter {

struct Device {
    ABBAurora::TimeDate date;
    std::string part_number;
    std::string serial_number;
    ABBAurora::FirmwareRelease firmware;
    ABBAurora::ManufacturingDate manufacturing_date;
    ABBAurora::Version version;
};

/**
 * @brief Provides communication with an ABB Aurora inverter.
 */
class AuroraInverter {
  private:
    bool connected_ = false;
    config::InverterConfig config_;
    std::unique_ptr<ABBAurora> inverter_;

  public:
    explicit AuroraInverter(const config::InverterConfig &config)
        : config_(config),
          inverter_(std::make_unique<ABBAurora>(config_.inverter_address)) {};

    ~AuroraInverter() = default;

    /**
     * @brief Connect to the inverter over RS-485.
     *
     * @param serial_device Optional serial device path. If empty, a config
     * default will be used.
     *
     * @retval true Connection successful.
     * @retval false Connection failed.
     */
    bool connect(std::string serial_device = "");

    /**
     * @brief Helper function to perform an action and print error message if it
     * fails.
     *
     * @param action_result Result of the action to check.
     *
     * @retval true Action succeeded.
     * @retval false Action failed, error message printed.
     */
    bool ActionElseErrorMsg(bool action_result);

    /**
     * @brief Read cumulative energy totals from the inverter.
     *
     * Queries the inverter over RS-485 and populates all fields
     * of the supplied energy structure.
     *
     * @param[out] cumulative Cumulative energy result.
     *
     * @retval true Energy totals read successfully.
     * @retval false Communication or protocol error.
     */
    bool readCumulativeTotals(models::CumulativeTotals &cumulative);

    /**
     * @brief Read a measurement snapshot from the inverter.
     *
     * Queries the inverter over RS-485 and populates all fields
     * of the supplied measurement structure.
     *
     * @param[out] measurement Measurement result.
     *
     * @retval true Measurement read successfully.
     * @retval false Communication or protocol error.
     */
    bool readMeasurement(models::InverterMeasurement &measurement);

    /**
     * @brief Read a state snapshot from the inverter.
     *
     * Queries the inverter over RS-485 and populates all fields
     * of the supplied state structure.
     *
     * @param[out] state State result.
     *
     * @retval true State read successfully.
     * @retval false Communication or protocol error.
     */
    bool readState(models::InverterState &state);

    /**
     * @brief Read device information from the inverter.
     *
     * Queries the inverter over RS-485 and populates all fields
     * of the supplied device structure.
     *
     * @param[out] device Device information result.
     *
     * @retval true Device information read successfully.
     * @retval false Communication or protocol error.
     */
    bool readDeviceInfo(Device &device);

    /**
     * @brief Check if the inverter is connected.
     *
     * @retval true Inverter is connected.
     * @retval false Inverter is not connected.
     */
    [[nodiscard]]
    bool isConnected() const noexcept {
        return connected_;
    }
};

} // namespace solar::inverter
