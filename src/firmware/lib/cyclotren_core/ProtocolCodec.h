#pragma once

#include <cstddef>
#include <cstdint>
#include "Types.h"

namespace cyclotren {

/**
 * @brief Sliding-window rate limiter for incoming WebSocket commands.
 */
class RateLimiter {
 public:
  RateLimiter(uint16_t windowMs = 1000, uint8_t maxMsgs = 5);

  bool allow(uint32_t nowMs);

 private:
  uint16_t windowMs_;
  uint8_t maxMsgs_;
  uint32_t windowStartMs_ = 0;
  uint8_t count_ = 0;
};

/**
 * @brief Parses/validates incoming JSON commands and serializes outgoing JSON frames.
 *        Zero dynamic allocation; safe for ESP8266 and native unit tests.
 */
class ProtocolCodec {
 public:
  static constexpr size_t kMaxFrameBytes = 256;

  static ErrorCode parseCommand(const char* payload, size_t length, CommandMessage& outCmd);
  static size_t serializeTelemetry(const TelemetryFrame& frame, char* outBuf, size_t bufSize);
  static size_t serializePong(uint32_t timestampMs, char* outBuf, size_t bufSize);
  static size_t serializeError(ErrorCode code, const char* msg, char* outBuf, size_t bufSize);
};

}  // namespace cyclotren
