#include "SensorProcessor.h"

namespace cyclotren {

SensorProcessor::SensorProcessor(const CalibrationProfile& profile)
    : profile_(profile) {}

bool SensorProcessor::onPulse(uint32_t nowMs) {
  if (hasPulse_ && (nowMs - lastValidPulseMs_) < profile_.debounceMs) {
    return false;
  }

  if (hasPulse_) {
    const uint32_t dtMs = nowMs - lastValidPulseMs_;
    if (dtMs > 0) {
      const float revs = 1.0f / static_cast<float>(profile_.pulsesPerRevolution);
      const float rpmFloat = (60000.0f * revs) / static_cast<float>(dtMs);
      uint16_t rpm = static_cast<uint16_t>(rpmFloat + 0.5f);
      if (rpm > 250) {
        rpm = 250;
      }
      currentRpm_ = rpm;

      float speed = (profile_.metersPerPulse / (static_cast<float>(dtMs) / 1000.0f)) * 3.6f;
      if (speed > 99.9f) {
        speed = 99.9f;
      }
      currentSpeedKmh_ = speed;
    }
    pendingDistanceKm_ += profile_.metersPerPulse / 1000.0f;
  }

  hasPulse_ = true;
  lastValidPulseMs_ = nowMs;
  return true;
}

void SensorProcessor::tick(uint32_t nowMs) {
  if (!hasPulse_) {
    return;
  }
  if ((nowMs - lastValidPulseMs_) >= profile_.rpmTimeoutMs) {
    currentRpm_ = 0;
    currentSpeedKmh_ = 0.0f;
  }
}

float SensorProcessor::consumeDistanceDeltaKm() {
  const float delta = pendingDistanceKm_;
  pendingDistanceKm_ = 0.0f;
  return delta;
}

void SensorProcessor::resetDistanceDelta() {
  pendingDistanceKm_ = 0.0f;
}

}  // namespace cyclotren
