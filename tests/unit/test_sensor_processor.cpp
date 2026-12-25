#include <cassert>
#include <cmath>
#include <iostream>

#include "SensorProcessor.h"

using namespace cyclotren;

namespace {

void testInitialState() {
  SensorProcessor sp;
  assert(sp.getRpm() == 0);
  assert(std::fabs(sp.getSpeedKmh()) < 0.001f);
  assert(sp.getLastValidPulseMs() == 0);
  assert(std::fabs(sp.consumeDistanceDeltaKm()) < 0.0001f);
}

void testRpmSpeedAndDistanceCalculation() {
  CalibrationProfile profile;
  profile.pulsesPerRevolution = 1;
  profile.debounceMs = 20;
  profile.rpmTimeoutMs = 3000;
  profile.metersPerPulse = 2.0f;

  SensorProcessor sp(profile);

  // First pulse establishes baseline timestamp
  assert(sp.onPulse(1000) == true);
  assert(sp.getRpm() == 0);

  // Second pulse 1000 ms later => 60 RPM, 2.0 m/s = 7.2 km/h, +0.002 km
  assert(sp.onPulse(2000) == true);
  assert(sp.getRpm() == 60);
  assert(std::fabs(sp.getSpeedKmh() - 7.2f) < 0.05f);
  assert(std::fabs(sp.consumeDistanceDeltaKm() - 0.002f) < 0.0001f);
  assert(std::fabs(sp.consumeDistanceDeltaKm()) < 0.0001f);
}

void testDebounceFiltersBouncePulses() {
  SensorProcessor sp;
  assert(sp.onPulse(1000) == true);
  // 10 ms later (< 20 ms debounce) must be rejected
  assert(sp.onPulse(1010) == false);
  assert(sp.getRpm() == 0);
  // 500 ms later (>= 20 ms debounce) must be accepted => 120 RPM
  assert(sp.onPulse(1500) == true);
  assert(sp.getRpm() == 120);
}

void testInactivityTimeoutResetsToZero() {
  SensorProcessor sp;
  assert(sp.onPulse(1000) == true);
  assert(sp.onPulse(2000) == true);
  assert(sp.getRpm() == 60);

  sp.tick(4500);
  assert(sp.getRpm() == 60);

  // >= 3000 ms after last pulse (2000 + 3000 = 5000)
  sp.tick(5000);
  assert(sp.getRpm() == 0);
  assert(std::fabs(sp.getSpeedKmh()) < 0.001f);
}

void testClampsMaxRpmAndSpeed() {
  SensorProcessor sp;
  assert(sp.onPulse(1000) == true);
  // 50 ms => 1200 RPM raw, clamped to 250 RPM; 144 km/h raw, clamped to 99.9 km/h
  assert(sp.onPulse(1050) == true);
  assert(sp.getRpm() == 250);
  assert(std::fabs(sp.getSpeedKmh() - 99.9f) < 0.05f);
}

}  // namespace

int main() {
  testInitialState();
  testRpmSpeedAndDistanceCalculation();
  testDebounceFiltersBouncePulses();
  testInactivityTimeoutResetsToZero();
  testClampsMaxRpmAndSpeed();
  std::cout << "test_sensor_processor: ALL PASSED\n";
  return 0;
}
