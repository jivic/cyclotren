#include "SessionManager.h"

namespace cyclotren {

SessionManager::SessionManager(uint16_t autoPauseTimeoutMs)
    : autoPauseTimeoutMs_(autoPauseTimeoutMs) {}

bool SessionManager::handleCommand(CommandType cmd, uint32_t nowMs) {
  const SessionStatus prev = status_;
  switch (cmd) {
    case CommandType::SESSION_START:
      if (status_ == SessionStatus::IDLE || status_ == SessionStatus::PAUSED) {
        status_ = SessionStatus::RUNNING;
        lastUpdateMs_ = nowMs;
        runningEnteredMs_ = nowMs;
      }
      break;
    case CommandType::SESSION_PAUSE:
      if (status_ == SessionStatus::RUNNING) {
        status_ = SessionStatus::PAUSED;
      }
      break;
    case CommandType::SESSION_STOP:
      status_ = SessionStatus::IDLE;
      elapsedMs_ = 0;
      distanceKm_ = 0.0f;
      lastUpdateMs_ = nowMs;
      break;
    default:
      break;
  }
  return status_ != prev;
}

bool SessionManager::update(uint32_t nowMs, uint32_t lastPulseMs, bool hasPulse, float distanceDeltaKm) {
  if (status_ != SessionStatus::RUNNING) {
    lastUpdateMs_ = nowMs;
    return false;
  }

  // Auto-pause (P BREAK) if no pedaling activity within timeout after entering RUNNING
  const uint32_t idleAnchor = hasPulse && (lastPulseMs > runningEnteredMs_) ? lastPulseMs : runningEnteredMs_;
  if ((nowMs - idleAnchor) >= autoPauseTimeoutMs_) {
    status_ = SessionStatus::PAUSED;
    lastUpdateMs_ = nowMs;
    return true;
  }

  if (nowMs > lastUpdateMs_) {
    elapsedMs_ += static_cast<uint64_t>(nowMs - lastUpdateMs_);
    lastUpdateMs_ = nowMs;
  }

  if (distanceDeltaKm > 0.0f) {
    distanceKm_ += distanceDeltaKm;
    if (distanceKm_ > 99.99f) {
      distanceKm_ = 99.99f;
    }
  }
  return false;
}

}  // namespace cyclotren
