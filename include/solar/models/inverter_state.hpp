// include/solar/models/inverter_state.hpp

#pragma once

#include "solar/models/cumulative.hpp"
#include "solar/models/measurements.hpp"

namespace solar::models {

/**
 * @brief Complete inverter state snapshot.
 */
struct InverterState {
    InverterMeasurement measurement;
    CumulativeTotals energy;
};

} // namespace solar::models
