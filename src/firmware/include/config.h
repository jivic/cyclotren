#pragma once

#include <cstdint>

namespace cyclotren {

// Hardware pins (WeMos D1 / ESP8266 safe GPIOs; avoid D3/GPIO0, D4/GPIO2, D8/GPIO15)
constexpr uint8_t kSpeedSensorPin = 14;  // D5 (GPIO14)

// Sensor & calibration defaults
constexpr uint8_t kPulsesPerRevolution = 1;
constexpr uint16_t kDebounceMs = 20;
constexpr uint16_t kRpmTimeoutMs = 3000;
constexpr uint16_t kAutoPauseTimeoutMs = 4000;
constexpr float kMetersPerPulse = 2.0f;

// Display / domain limits (aligned with InSportline Jupiter manual)
constexpr uint16_t kMaxRpm = 250;
constexpr float kMaxSpeedKmh = 99.9f;
constexpr float kMaxDistanceKm = 99.99f;

// Network & security limits
constexpr uint16_t kHttpPort = 80;
constexpr uint16_t kTelemetryIntervalMs = 1000;
constexpr uint16_t kWsTimeoutMs = 5000;
constexpr uint16_t kMaxWsFrameBytes = 256;
constexpr uint16_t kRateLimitWindowMs = 1000;
constexpr uint8_t kRateLimitMaxMsgs = 5;

}  // namespace cyclotren
