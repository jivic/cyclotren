#include <cassert>
#include <cmath>
#include <iostream>

#include "SessionManager.h"

using namespace cyclotren;

namespace {

void testSessionLifecycleAndReset() {
  SessionManager sm(4000);
  assert(sm.getStatus() == SessionStatus::IDLE);

  assert(sm.handleCommand(CommandType::SESSION_START, 1000) == true);
  assert(sm.getStatus() == SessionStatus::RUNNING);

  // Active riding for 2 seconds with pulse at 2500 ms
  assert(sm.update(2500, 2500, true, 0.05f) == false);
  assert(sm.update(3000, 2500, true, 0.05f) == false);
  assert(sm.getElapsedSeconds() == 2);
  assert(std::fabs(sm.getDistanceKm() - 0.10f) < 0.001f);

  // Manual pause preserves counters
  assert(sm.handleCommand(CommandType::SESSION_PAUSE, 3000) == true);
  assert(sm.getStatus() == SessionStatus::PAUSED);
  assert(sm.update(6000, 2500, true, 0.50f) == false);
  assert(sm.getElapsedSeconds() == 2);
  assert(std::fabs(sm.getDistanceKm() - 0.10f) < 0.001f);

  // Stop resets counters
  assert(sm.handleCommand(CommandType::SESSION_STOP, 6000) == true);
  assert(sm.getStatus() == SessionStatus::IDLE);
  assert(sm.getElapsedSeconds() == 0);
  assert(std::fabs(sm.getDistanceKm()) < 0.0001f);
}

void testAutoPauseOnInactivity() {
  SessionManager sm(4000);
  sm.handleCommand(CommandType::SESSION_START, 1000);

  // Last pulse at 2000 ms
  assert(sm.update(2000, 2000, true, 0.01f) == false);
  assert(sm.getStatus() == SessionStatus::RUNNING);

  // 3999 ms after pulse -> still RUNNING
  assert(sm.update(5999, 2000, true, 0.0f) == false);
  assert(sm.getStatus() == SessionStatus::RUNNING);

  // 4000 ms after pulse -> auto-pauses (P BREAK)
  assert(sm.update(6000, 2000, true, 0.0f) == true);
  assert(sm.getStatus() == SessionStatus::PAUSED);
}

}  // namespace

int main() {
  testSessionLifecycleAndReset();
  testAutoPauseOnInactivity();
  std::cout << "test_session_manager: ALL PASSED\n";
  return 0;
}
