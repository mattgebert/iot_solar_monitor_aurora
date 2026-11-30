// Standard

// Internal
#include "solar/monitor/inverter_monitor.hpp"

// External

namespace solar::monitor {

InverterMonitor::InverterMonitor(solar::inverter::AuroraInverter &inverter)
    : inverter_(inverter) {}

bool InverterMonitor::poll() {
    // Poll the inverter for its current state and update the latest state.
    return inverter_.readState(latest_state_);
}

const solar::models::InverterState &InverterMonitor::state() const noexcept {
    return latest_state_;
}

} // namespace solar::monitor
