#pragma once

#include <array>
#include <cstddef>

#include "solar/models/measurements.hpp"

namespace solar::history {

/**
 * @brief Fixed-capacity circular buffer of inverter measurements.
 *
 * Oldest measurements are overwritten once capacity is reached.
 *
 * @tparam Capacity Maximum number of stored measurements.
 */
template <std::size_t Capacity> class MeasurementHistory {
  private:
    /// Circular buffer of measurements.
    std::array<models::InverterMeasurement, Capacity> measurements_{};

    /// Index where the next sample will be written.
    std::size_t head_ = 0U;

    /// Number of valid samples currently stored.
    std::size_t size_ = 0U;

  public:
    /**
     * @brief Add a measurement to the history.
     *
     * If the history is full, the oldest measurement is replaced.
     *
     * @param measurement Measurement to store.
     */
    void add(const models::InverterMeasurement &measurement) noexcept {
        measurements_[head_] = measurement;

        head_ = (head_ + 1U) % Capacity;

        if (size_ < Capacity) {
            ++size_;
        }
    }

    /**
     * @brief Number of stored measurements.
     */
    [[nodiscard]] auto size() const noexcept -> std::size_t { return size_; }

    /**
     * @brief Maximum number of stored measurements.
     */
    [[nodiscard]] constexpr auto capacity() const noexcept -> std::size_t {
        return Capacity;
    }
};
} // namespace solar::history
