#pragma once

#include "solar/models/cumulative.hpp"
#include "solar/models/inverter_state.hpp"
#include "solar/models/measurements.hpp"

namespace solar::inverter {

/**
 * @brief Provides communication with an ABB Aurora inverter.
 */
class AuroraInverter {
  private:
    bool connected_ = false;

  public:
    AuroraInverter() = default;
    ~AuroraInverter() = default;
    /**
     * @brief Connect to the inverter over RS-485.
     *
     * @retval true Connection successful.
     * @retval false Connection failed.
     */
    bool connect();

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
     * of the supplied measurement structure.
     *
     * @param[out] state State result.
     *
     * @retval true State read successfully.
     * @retval false Communication or protocol error.
     */
    bool readState(models::InverterState &state);
};

} // namespace solar::inverter
