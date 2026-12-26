#include <cassert>
#include <cstring>
#include <iostream>

#include "ProtocolCodec.h"

using namespace cyclotren;

namespace {

void testParseValidCommands() {
  CommandMessage cmd;
  const char* s1 = "{\"cmd\":\"SESSION_START\"}";
  assert(ProtocolCodec::parseCommand(s1, std::strlen(s1), cmd) == ErrorCode::NONE);
  assert(cmd.type == CommandType::SESSION_START);

  const char* s2 = " { \"cmd\" : \"SESSION_PAUSE\" } ";
  assert(ProtocolCodec::parseCommand(s2, std::strlen(s2), cmd) == ErrorCode::NONE);
  assert(cmd.type == CommandType::SESSION_PAUSE);

  const char* s3 = "{\"cmd\":\"SESSION_STOP\"}";
  assert(ProtocolCodec::parseCommand(s3, std::strlen(s3), cmd) == ErrorCode::NONE);
  assert(cmd.type == CommandType::SESSION_STOP);

  const char* s4 = "{\"cmd\":\"PING\"}";
  assert(ProtocolCodec::parseCommand(s4, std::strlen(s4), cmd) == ErrorCode::NONE);
  assert(cmd.type == CommandType::PING);
}

void testParseInvalidInputs() {
  CommandMessage cmd;
  const char* badJson = "{cmd:SESSION_START}";
  assert(ProtocolCodec::parseCommand(badJson, std::strlen(badJson), cmd) == ErrorCode::INVALID_JSON);

  const char* unknownCmd = "{\"cmd\":\"HACK\"}";
  assert(ProtocolCodec::parseCommand(unknownCmd, std::strlen(unknownCmd), cmd) == ErrorCode::INVALID_CMD);

  char oversized[300];
  std::memset(oversized, 'a', sizeof(oversized));
  assert(ProtocolCodec::parseCommand(oversized, sizeof(oversized), cmd) == ErrorCode::INVALID_JSON);
}

void testRateLimiter() {
  RateLimiter limiter(1000, 5);
  for (int i = 0; i < 5; ++i) {
    assert(limiter.allow(1000 + i * 50) == true);
  }
  assert(limiter.allow(1300) == false);
  // After 1000 ms window resets
  assert(limiter.allow(2000) == true);
}

void testSerialization() {
  TelemetryFrame frame;
  frame.timestampMs = 12345;
  frame.cadenceRpm = 72;
  frame.speedKmh = 24.5f;
  frame.distanceKm = 3.42f;
  frame.elapsedSeconds = 510;
  frame.status = SessionStatus::RUNNING;
  frame.heartRateBpm = 128;
  frame.heartRateConnected = true;

  char buf[256];
  size_t n = ProtocolCodec::serializeTelemetry(frame, buf, sizeof(buf));
  assert(n > 0);
  assert(std::strstr(buf, "\"type\":\"telemetry\"") != nullptr);
  assert(std::strstr(buf, "\"rpm\":72") != nullptr);
  assert(std::strstr(buf, "\"status\":\"RUNNING\"") != nullptr);
  assert(std::strstr(buf, "\"heartRateBpm\":128") != nullptr);
  assert(std::strstr(buf, "\"heartRateConnected\":true") != nullptr);

  n = ProtocolCodec::serializePong(12345, buf, sizeof(buf));
  assert(n > 0);
  assert(std::strcmp(buf, "{\"type\":\"pong\",\"ts\":12345}") == 0);
}

}  // namespace

int main() {
  testParseValidCommands();
  testParseInvalidInputs();
  testRateLimiter();
  testSerialization();
  std::cout << "test_protocol_codec: ALL PASSED\n";
  return 0;
}
