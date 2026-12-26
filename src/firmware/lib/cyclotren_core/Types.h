#pragma once

#include <cstdint>

namespace cyclotren {

enum class SessionStatus : uint8_t {
  IDLE = 0,
  RUNNING = 1,
  PAUSED = 2
};

enum class CommandType : uint8_t {
  UNKNOWN = 0,
  SESSION_START = 1,
  SESSION_PAUSE = 2,
  SESSION_STOP = 3,
  PING = 4,
  OLD_COMP_POWER_ON = 5,
  OLD_COMP_POWER_OFF = 6
};

enum class ErrorCode : uint8_t {
  NONE = 0,
  INVALID_JSON = 1,
  INVALID_CMD = 2,
  RATE_LIMIT_DROP = 3,
  BUSY = 4
};

struct CalibrationProfile {
  uint8_t pulsesPerRevolution = 1;
  uint16_t debounceMs = 20;
  uint16_t rpmTimeoutMs = 3000;
  uint16_t autoPauseTimeoutMs = 4000;
  float metersPerPulse = 2.0f;
};

struct TelemetryFrame {
  uint32_t timestampMs = 0;
  uint16_t cadenceRpm = 0;
  float speedKmh = 0.0f;
  float distanceKm = 0.0f;
  uint32_t elapsedSeconds = 0;
  SessionStatus status = SessionStatus::IDLE;
  bool oldCompPowerOn = false;
  uint8_t heartRateBpm = 0;
  bool heartRateConnected = false;
};

struct CommandMessage {
  CommandType type = CommandType::UNKNOWN;
};

inline const char* sessionStatusToString(SessionStatus status) {
  switch (status) {
    case SessionStatus::RUNNING:
      return "RUNNING";
    case SessionStatus::PAUSED:
      return "PAUSED";
    case SessionStatus::IDLE:
    default:
      return "IDLE";
  }
}

inline const char* errorCodeToString(ErrorCode code) {
  switch (code) {
    case ErrorCode::INVALID_JSON:
      return "INVALID_JSON";
    case ErrorCode::INVALID_CMD:
      return "INVALID_CMD";
    case ErrorCode::RATE_LIMIT_DROP:
      return "RATE_LIMIT_DROP";
    case ErrorCode::BUSY:
      return "BUSY";
    case ErrorCode::NONE:
    default:
      return "NONE";
  }
}

}  // namespace cyclotren
