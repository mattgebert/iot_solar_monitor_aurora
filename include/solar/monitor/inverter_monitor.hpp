#pragma once

#include <solar/inverter/aurora_inverter.hpp>

namespace solar::monitor {

/**
 * @brief Monitors an inverter and maintains the latest state.
 *
 * Responsible for polling the inverter for its current state and storing the
 * latest measurement and cumulative totals.
 */
class InverterMonitor {
  public:
    explicit InverterMonitor(solar::inverter::AuroraInverter &inverter);

    /**
     * @brief Polls the inverter for its current state and updates the latest
     * state.
     *
     * @retval true Polling was successful and the latest state was updated.
     * @retval false Polling failed, the latest state remains unchanged.
     */
    bool poll();

    /**
     * @brief Gets the latest state of the inverter.
     *
     * @return Reference to the latest state of the inverter.
     */
    [[nodiscard]]
    const solar::models::InverterState &state() const noexcept;

  private:
    solar::inverter::AuroraInverter &inverter_;

    solar::models::InverterState latest_state_;
};

} // namespace solar::monitor
