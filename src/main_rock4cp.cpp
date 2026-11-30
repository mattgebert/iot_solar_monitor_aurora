#include "solar/inverter/aurora_inverter.hpp"
#include "solar/monitor/inverter_monitor.hpp"
#include <iostream>

int main() {
    solar::config::InverterConfig config{};
    solar::inverter::AuroraInverter inverter_obj(config);

    inverter_obj.connect(); // Connect to the inverter
    if (!inverter_obj.isConnected()) {
        std::cerr << "Failed to connect to the inverter." << std::endl;
        return 1;
    }

    solar::monitor::InverterMonitor monitor(inverter_obj);

    // Demo, show the current power, and show cumulated power for the day, week,
    // month, year, and lifetime.
    if (monitor.poll()) {
        const auto &state = monitor.state();
        std::cout << state.measurement.grid_power_w << std::endl;

        std::cout << state.cumulation.current_day_wh << std::endl;

        std::cout << state.cumulation.current_week_wh << std::endl;

        std::cout << state.cumulation.current_month_wh << std::endl;

        std::cout << state.cumulation.current_year_wh << std::endl;

        std::cout << state.cumulation.lifetime_wh << std::endl;
    }

    return 0;
}
