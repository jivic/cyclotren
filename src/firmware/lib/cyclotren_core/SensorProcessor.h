#pragma once

#include <cstdint>
#include "Types.h"

namespace cyclotren {

/**
 * @brief Processes raw speed/cadence sensor pulses with software debounce and timeout.
 */
class SensorProcessor {
 public:
  explicit SensorProcessor(const CalibrationProfile& profile = CalibrationProfile{});

  /**
   * @brief Records a sensor pulse at timestamp nowMs.
   * @return true if pulse was accepted (not filtered by debounce), false otherwise.
   */
  bool onPulse(uint32_t nowMs);

  /**
   * @brief Periodic update to reset RPM and speed to 0 after inactivity timeout.
   */
  void tick(uint32_t nowMs);

  /**
   * @brief Returns accumulated distance in km since the last call and resets the accumulator.
   */
  float consumeDistanceDeltaKm();

  /**
   * @brief Clears pending distance delta (e.g. when session is stopped/reset).
   */
  void resetDistanceDelta();

  uint16_t getRpm() const { return currentRpm_; }
  float getSpeedKmh() const { return currentSpeedKmh_; }
  uint32_t getLastValidPulseMs() const { return lastValidPulseMs_; }

 private:
  CalibrationProfile profile_;
  bool hasPulse_ = false;
  uint32_t lastValidPulseMs_ = 0;
  uint16_t currentRpm_ = 0;
  float currentSpeedKmh_ = 0.0f;
  float pendingDistanceKm_ = 0.0f;
};

}  // namespace cyclotren
