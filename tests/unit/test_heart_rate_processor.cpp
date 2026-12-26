#include <cassert>
#include <iostream>

#include "HeartRateProcessor.h"

using namespace cyclotren;

int main() {
  HeartRateProcessor heart(200, 120, 5000);

  heart.update(50, 1000);
  heart.update(250, 1000);
  heart.update(250, 1600);
  heart.update(50, 1700);

  heart.update(250, 2000);
  heart.update(50, 2100);
  assert(heart.getBpm() == 60);
  assert(heart.isConnected(2100));
  heart.update(50, 7000);
  assert(heart.getBpm() == 0);
  assert(!heart.isConnected(7000));

  heart.update(250, 7100);
  heart.update(50, 7150);
  heart.update(250, 7700);
  assert(heart.getBpm() == 100);
  assert(heart.isConnected(7700));
  assert(heart.isConnected(8000));
  heart.update(50, 12700);
  assert(heart.getBpm() == 0);
  assert(!heart.isConnected(12700));

  HeartRateProcessor startsAtZero(200, 120, 5000);
  startsAtZero.update(250, 0);
  startsAtZero.update(50, 100);
  startsAtZero.update(250, 600);
  assert(startsAtZero.getBpm() == 100);
  assert(startsAtZero.isConnected(600));

  std::cout << "test_heart_rate_processor: ALL PASSED\n";
  return 0;
}
