#include "solar/inverter/aurora_inverter.hpp"

int main() {
    solar::config::InverterConfig config{};
    solar::inverter::AuroraInverter inverter(config);
    return 0;
}
