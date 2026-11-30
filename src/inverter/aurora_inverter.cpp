// Standard
#include <iostream>
#include <memory>
#include <string>

// Internal
#include "solar/config/rock4_config.hpp"
#include "solar/inverter/aurora_inverter.hpp"
#include "solar/time/system_time.hpp"

// External
#include "ABBAurora.h"

namespace solar::inverter {

using namespace solar::config;

bool AuroraInverter::
    connect( // NOLINT(readability-convert-member-functions-to-static)
        std::string serial_device = "") {

    if (connected_) {
        std::cout << "Already connected to inverter." << std::endl;
        return true;
    } else {
        // Use the Rock4Config to get the serial device path if not provided.
        if (serial_device.empty()) {
            serial_device = config::Rock4Config().serial_device;
        }
        if (!inverter_->Setup(serial_device)) {
            std::cout << inverter_->GetErrorMessage() << std::endl;
            return false;
        }
        connected_ = true;
        return true;
    }
}

bool AuroraInverter::
    ActionElseErrorMsg( // NOLINT(readability-convert-member-functions-to-static)
        bool action_result) {
    if (!connected_) {
        std::cout << "Not connected to inverter." << std::endl;
        return false;
    }
    if (!action_result) {
        std::cout << inverter_->GetErrorMessage() << std::endl;
    }
    return action_result;
}

bool AuroraInverter::readCumulativeTotals(
    models::CumulativeTotals &cumulative) {
    if (!connected_) {
        std::cout << "Not connected to inverter." << std::endl;
        return false;
    }
    bool success = true;
    success = success &&
              ActionElseErrorMsg(inverter_->ReadCumulatedEnergy(
                  cumulative.current_day_wh, CumulatedEnergyEnum::CURRENT_DAY));
    success = success && ActionElseErrorMsg(inverter_->ReadCumulatedEnergy(
                             cumulative.current_week_wh,
                             CumulatedEnergyEnum::CURRENT_WEEK));
    success = success && ActionElseErrorMsg(inverter_->ReadCumulatedEnergy(
                             cumulative.current_month_wh,
                             CumulatedEnergyEnum::CURRENT_MONTH));
    success = success && ActionElseErrorMsg(inverter_->ReadCumulatedEnergy(
                             cumulative.current_year_wh,
                             CumulatedEnergyEnum::CURRENT_YEAR));
    success = success &&
              ActionElseErrorMsg(inverter_->ReadCumulatedEnergy(
                  cumulative.lifetime_wh, CumulatedEnergyEnum::LIFETIME_TOTAL));
    success = success &&
              ActionElseErrorMsg(inverter_->ReadCumulatedEnergy(
                  cumulative.since_reset_wh, CumulatedEnergyEnum::SINCE_RESET));
    cumulative.time_utc_ms =
        solar::time::unixTimeMilliseconds(); // Convert to milliseconds
    return success;
}

bool AuroraInverter::readMeasurement(models::InverterMeasurement &measurement) {
    if (!connected_) {
        std::cout << "Not connected to inverter." << std::endl;
        return false;
    }
    bool success = true;
    success =
        success && ActionElseErrorMsg(inverter_->ReadDspValue(
                       measurement.input1_power_w, DspValueEnum::POWER_IN_1));
    success =
        success && ActionElseErrorMsg(inverter_->ReadDspValue(
                       measurement.input2_power_w, DspValueEnum::POWER_IN_2));
    success =
        success && ActionElseErrorMsg(inverter_->ReadDspValue(
                       measurement.input1_current_a, DspValueEnum::I_IN_1));
    success =
        success && ActionElseErrorMsg(inverter_->ReadDspValue(
                       measurement.input2_current_a, DspValueEnum::I_IN_2));
    success =
        success && ActionElseErrorMsg(inverter_->ReadDspValue(
                       measurement.input1_voltage_v, DspValueEnum::V_IN_1));
    success =
        success && ActionElseErrorMsg(inverter_->ReadDspValue(
                       measurement.input2_voltage_v, DspValueEnum::V_IN_2));
    success =
        success && ActionElseErrorMsg(inverter_->ReadDspValue(
                       measurement.grid_power_w, DspValueEnum::GRID_POWER));
    success =
        success && ActionElseErrorMsg(inverter_->ReadDspValue(
                       measurement.grid_current_a, DspValueEnum::GRID_CURRENT));
    success =
        success && ActionElseErrorMsg(inverter_->ReadDspValue(
                       measurement.grid_voltage_v, DspValueEnum::GRID_VOLTAGE));
    success =
        success && ActionElseErrorMsg(inverter_->ReadDspValue(
                       measurement.frequency_hz, DspValueEnum::FREQUENCY));
    success = success && ActionElseErrorMsg(inverter_->ReadDspValue(
                             measurement.inverter_temp_c,
                             DspValueEnum::TEMPERATURE_INVERTER));
    success = success && ActionElseErrorMsg(inverter_->ReadDspValue(
                             measurement.booster_temp_c,
                             DspValueEnum::TEMPERATURE_BOOSTER));
    return success;
}

bool AuroraInverter::readState(models::InverterState &state) {
    if (!connected_) {
        std::cout << "Not connected to inverter." << std::endl;
        return false;
    }
    bool success = true;
    // Perform readMeasurement and readCumulativeTotals to populate the state
    // structure.
    success = success && readMeasurement(state.measurement);
    success = success && readCumulativeTotals(state.cumulation);
    return success;
}

bool AuroraInverter::readDeviceInfo(Device &device) {
    if (!connected_) {
        std::cout << "Not connected to inverter." << std::endl;
        return false;
    }
    bool success = true;
    success =
        success && ActionElseErrorMsg(inverter_->ReadTimeDate(device.date));
    success = success &&
              ActionElseErrorMsg(inverter_->ReadPartNumber(device.part_number));
    success = success && ActionElseErrorMsg(
                             inverter_->ReadSerialNumber(device.serial_number));
    success = success && ActionElseErrorMsg(
                             inverter_->ReadFirmwareRelease(device.firmware));
    success = success && ActionElseErrorMsg(inverter_->ReadManufacturingDate(
                             device.manufacturing_date));
    success =
        success && ActionElseErrorMsg(inverter_->ReadVersion(device.version));
    return success;
}

} // namespace solar::inverter
