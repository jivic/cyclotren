#pragma once

#include <cstdint>
#include "Types.h"

namespace cyclotren {

/**
 * @brief Manages workout session state machine (IDLE, RUNNING, PAUSED) and auto-pause.
 */
class SessionManager {
 public:
  explicit SessionManager(uint16_t autoPauseTimeoutMs = 4000);

  /**
   * @brief Applies a session command. Returns true if session status changed.
   */
  bool handleCommand(CommandType cmd, uint32_t nowMs);

  /**
   * @brief Updates elapsed time, distance, and auto-pause check.
   * @return true if session status changed (e.g. auto-paused).
   */
  bool update(uint32_t nowMs, uint32_t lastPulseMs, bool hasPulse, float distanceDeltaKm);

  SessionStatus getStatus() const { return status_; }
  uint32_t getElapsedSeconds() const { return static_cast<uint32_t>(elapsedMs_ / 1000ULL); }
  float getDistanceKm() const { return distanceKm_; }

 private:
  uint16_t autoPauseTimeoutMs_;
  SessionStatus status_ = SessionStatus::IDLE;
  uint32_t lastUpdateMs_ = 0;
  uint32_t runningEnteredMs_ = 0;
  uint64_t elapsedMs_ = 0;
  float distanceKm_ = 0.0f;
};

}  // namespace cyclotren
