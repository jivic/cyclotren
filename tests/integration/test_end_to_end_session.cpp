#include <cassert>
#include <cstring>
#include <iostream>

#include "ProtocolCodec.h"
#include "SensorProcessor.h"
#include "SessionManager.h"

using namespace cyclotren;

int main() {
  SensorProcessor sensor;
  SessionManager session(4000);

  CommandMessage cmd;
  const char* startMsg = "{\"cmd\":\"SESSION_START\"}";
  assert(ProtocolCodec::parseCommand(startMsg, std::strlen(startMsg), cmd) == ErrorCode::NONE);
  assert(session.handleCommand(cmd.type, 1000) == true);

  // Simulate 5 pulses 1000 ms apart (60 RPM)
  for (uint32_t t = 1000; t <= 5000; t += 1000) {
    assert(sensor.onPulse(t) == true);
    sensor.tick(t);
    const float delta = sensor.consumeDistanceDeltaKm();
    assert(session.update(t, sensor.getLastValidPulseMs(), true, delta) == false);
  }

  assert(sensor.getRpm() == 60);
  assert(session.getStatus() == SessionStatus::RUNNING);
  assert(session.getElapsedSeconds() == 4);

  TelemetryFrame frame;
  frame.timestampMs = 5000;
  frame.cadenceRpm = sensor.getRpm();
  frame.speedKmh = sensor.getSpeedKmh();
  frame.distanceKm = session.getDistanceKm();
  frame.elapsedSeconds = session.getElapsedSeconds();
  frame.status = session.getStatus();
  frame.heartRateBpm = 72;
  frame.heartRateConnected = true;

  char out[256];
  assert(ProtocolCodec::serializeTelemetry(frame, out, sizeof(out)) > 0);
  assert(std::strstr(out, "\"rpm\":60") != nullptr);
  assert(std::strstr(out, "\"heartRateBpm\":72") != nullptr);
  assert(std::strstr(out, "\"heartRateConnected\":true") != nullptr);

  // Stop pedaling -> after 4000 ms, RPM=0 and session auto-pauses
  sensor.tick(9000);
  assert(sensor.getRpm() == 0);
  assert(session.update(9000, sensor.getLastValidPulseMs(), true, 0.0f) == true);
  assert(session.getStatus() == SessionStatus::PAUSED);

  std::cout << "test_end_to_end_session: ALL PASSED\n";
  return 0;
}
