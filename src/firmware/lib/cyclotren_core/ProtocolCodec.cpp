#include "ProtocolCodec.h"

#include <cstdio>
#include <cstring>

namespace cyclotren {

namespace {

const char* skipWs(const char* p, const char* end) {
  while (p < end && (*p == ' ' || *p == '\t' || *p == '\r' || *p == '\n')) {
    ++p;
  }
  return p;
}

}  // namespace

RateLimiter::RateLimiter(uint16_t windowMs, uint8_t maxMsgs)
    : windowMs_(windowMs), maxMsgs_(maxMsgs) {}

bool RateLimiter::allow(uint32_t nowMs) {
  if (count_ == 0 || (nowMs - windowStartMs_) >= windowMs_) {
    windowStartMs_ = nowMs;
    count_ = 1;
    return true;
  }
  if (count_ < maxMsgs_) {
    ++count_;
    return true;
  }
  return false;
}

ErrorCode ProtocolCodec::parseCommand(const char* payload, size_t length, CommandMessage& outCmd) {
  outCmd.type = CommandType::UNKNOWN;
  if (payload == nullptr || length == 0 || length > kMaxFrameBytes) {
    return ErrorCode::INVALID_JSON;
  }

  const char* p = payload;
  const char* end = payload + length;
  p = skipWs(p, end);
  if (p >= end || *p != '{') {
    return ErrorCode::INVALID_JSON;
  }
  ++p;

  const char* tail = end;
  while (tail > p && (*(tail - 1) == ' ' || *(tail - 1) == '\t' || *(tail - 1) == '\r' || *(tail - 1) == '\n')) {
    --tail;
  }
  if (tail <= p || *(tail - 1) != '}') {
    return ErrorCode::INVALID_JSON;
  }

  p = skipWs(p, tail - 1);
  if (p >= tail - 1 || *p != '"') {
    return ErrorCode::INVALID_JSON;
  }
  ++p;

  const char* keyStart = p;
  while (p < tail - 1 && *p != '"') {
    ++p;
  }
  if (p >= tail - 1) {
    return ErrorCode::INVALID_JSON;
  }
  const size_t keyLen = static_cast<size_t>(p - keyStart);
  ++p;

  p = skipWs(p, tail - 1);
  if (p >= tail - 1 || *p != ':') {
    return ErrorCode::INVALID_JSON;
  }
  ++p;

  p = skipWs(p, tail - 1);
  if (p >= tail - 1 || *p != '"') {
    return ErrorCode::INVALID_JSON;
  }
  ++p;

  const char* valStart = p;
  while (p < tail - 1 && *p != '"') {
    ++p;
  }
  if (p >= tail - 1) {
    return ErrorCode::INVALID_JSON;
  }
  const size_t valLen = static_cast<size_t>(p - valStart);
  ++p;

  p = skipWs(p, tail - 1);
  if (p != tail - 1) {
    return ErrorCode::INVALID_JSON;
  }

  if (keyLen != 3 || std::strncmp(keyStart, "cmd", 3) != 0) {
    return ErrorCode::INVALID_CMD;
  }

  if (valLen == 13 && std::strncmp(valStart, "SESSION_START", 13) == 0) {
    outCmd.type = CommandType::SESSION_START;
    return ErrorCode::NONE;
  }
  if (valLen == 13 && std::strncmp(valStart, "SESSION_PAUSE", 13) == 0) {
    outCmd.type = CommandType::SESSION_PAUSE;
    return ErrorCode::NONE;
  }
  if (valLen == 12 && std::strncmp(valStart, "SESSION_STOP", 12) == 0) {
    outCmd.type = CommandType::SESSION_STOP;
    return ErrorCode::NONE;
  }
  if (valLen == 4 && std::strncmp(valStart, "PING", 4) == 0) {
    outCmd.type = CommandType::PING;
    return ErrorCode::NONE;
  }
  if (valLen == 17 && std::strncmp(valStart, "OLD_COMP_POWER_ON", 17) == 0) {
    outCmd.type = CommandType::OLD_COMP_POWER_ON;
    return ErrorCode::NONE;
  }
  if (valLen == 18 && std::strncmp(valStart, "OLD_COMP_POWER_OFF", 18) == 0) {
    outCmd.type = CommandType::OLD_COMP_POWER_OFF;
    return ErrorCode::NONE;
  }

  return ErrorCode::INVALID_CMD;
}

size_t ProtocolCodec::serializeTelemetry(const TelemetryFrame& frame, char* outBuf, size_t bufSize) {
  if (outBuf == nullptr || bufSize == 0) {
    return 0;
  }
  const int n = std::snprintf(
      outBuf,
      bufSize,
      "{\"type\":\"telemetry\",\"ts\":%lu,\"rpm\":%u,\"speedKmh\":%.1f,\"distanceKm\":%.2f,\"elapsedSec\":%lu,\"status\":\"%s\",\"oldCompPower\":%s,\"heartRateBpm\":%u,\"heartRateConnected\":%s}",
      static_cast<unsigned long>(frame.timestampMs),
      static_cast<unsigned int>(frame.cadenceRpm),
      static_cast<double>(frame.speedKmh),
      static_cast<double>(frame.distanceKm),
      static_cast<unsigned long>(frame.elapsedSeconds),
      sessionStatusToString(frame.status),
      frame.oldCompPowerOn ? "true" : "false",
      static_cast<unsigned int>(frame.heartRateBpm),
      frame.heartRateConnected ? "true" : "false");
  return (n > 0 && static_cast<size_t>(n) < bufSize) ? static_cast<size_t>(n) : 0;
}

size_t ProtocolCodec::serializePong(uint32_t timestampMs, char* outBuf, size_t bufSize) {
  if (outBuf == nullptr || bufSize == 0) {
    return 0;
  }
  const int n = std::snprintf(
      outBuf,
      bufSize,
      "{\"type\":\"pong\",\"ts\":%lu}",
      static_cast<unsigned long>(timestampMs));
  return (n > 0 && static_cast<size_t>(n) < bufSize) ? static_cast<size_t>(n) : 0;
}

size_t ProtocolCodec::serializeError(ErrorCode code, const char* msg, char* outBuf, size_t bufSize) {
  if (outBuf == nullptr || bufSize == 0) {
    return 0;
  }
  const char* safeMsg = (msg != nullptr) ? msg : "Error";
  const int n = std::snprintf(
      outBuf,
      bufSize,
      "{\"type\":\"error\",\"code\":\"%s\",\"msg\":\"%s\"}",
      errorCodeToString(code),
      safeMsg);
  return (n > 0 && static_cast<size_t>(n) < bufSize) ? static_cast<size_t>(n) : 0;
}

}  // namespace cyclotren
