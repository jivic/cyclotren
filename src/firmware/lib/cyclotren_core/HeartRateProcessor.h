#pragma once

#include <cstdint>

namespace cyclotren {

class HeartRateProcessor {
 public:
  HeartRateProcessor(uint16_t threshold, uint16_t lowThreshold, uint16_t timeoutMs);

  void update(uint16_t adcValue, uint32_t nowMs);
  uint8_t getBpm() const;
  bool isConnected(uint32_t nowMs) const;
  uint16_t getLastAdc() const;

 private:
  uint16_t threshold_;
  uint16_t lowThreshold_;
  uint16_t timeoutMs_;
  uint16_t lastAdc_ = 0;
  uint32_t lastBeatMs_ = 0;
  uint32_t lastAcceptedBeatMs_ = 0;
  uint8_t bpm_ = 0;
  bool aboveThreshold_ = false;
  bool hasPreviousBeat_ = false;
  bool hasAcceptedBeat_ = false;
};

}  // namespace cyclotren
