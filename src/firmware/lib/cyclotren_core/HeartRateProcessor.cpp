#include "HeartRateProcessor.h"

namespace cyclotren {

HeartRateProcessor::HeartRateProcessor(uint16_t threshold,
                                       uint16_t lowThreshold,
                                       uint16_t timeoutMs)
    : threshold_(threshold),
      lowThreshold_(lowThreshold),
      timeoutMs_(timeoutMs) {}

void HeartRateProcessor::update(uint16_t adcValue, uint32_t nowMs) {
  lastAdc_ = adcValue;
  if (hasAcceptedBeat_ && (nowMs - lastAcceptedBeatMs_) >= timeoutMs_) {
    bpm_ = 0;
  }

  if (!aboveThreshold_ && adcValue >= threshold_) {
    aboveThreshold_ = true;
    if (hasPreviousBeat_) {
      const uint32_t intervalMs = nowMs - lastBeatMs_;
      if (intervalMs >= 300 && intervalMs <= 2000) {
        const uint32_t bpm = 60000UL / intervalMs;
        if (bpm >= 30 && bpm <= 220) {
          bpm_ = static_cast<uint8_t>(bpm);
          lastAcceptedBeatMs_ = nowMs;
          hasAcceptedBeat_ = true;
        }
      }
    }
    lastBeatMs_ = nowMs;
    hasPreviousBeat_ = true;
  } else if (aboveThreshold_ && adcValue <= lowThreshold_) {
    aboveThreshold_ = false;
  }
}

uint8_t HeartRateProcessor::getBpm() const {
  return bpm_;
}

bool HeartRateProcessor::isConnected(uint32_t nowMs) const {
  return hasAcceptedBeat_ && (nowMs - lastAcceptedBeatMs_) < timeoutMs_;
}

uint16_t HeartRateProcessor::getLastAdc() const {
  return lastAdc_;
}

}  // namespace cyclotren
