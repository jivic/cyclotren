#include <Arduino.h>
#include <ESP8266WiFi.h>

#include "CommServer.h"
#include "SensorProcessor.h"
#include "SessionManager.h"
#include "config.h"

#if __has_include("secrets.h")
#include "secrets.h"
#else
#include "secrets.example.h"
#endif

using namespace cyclotren;

namespace {

volatile bool gPulsePending = false;
volatile uint32_t gPulseTimestampMs = 0;

void IRAM_ATTR onSpeedSensorPulse() {
  gPulseTimestampMs = millis();
  gPulsePending = true;
}

CalibrationProfile makeProfile() {
  CalibrationProfile profile;
  profile.pulsesPerRevolution = kPulsesPerRevolution;
  profile.debounceMs = kDebounceMs;
  profile.rpmTimeoutMs = kRpmTimeoutMs;
  profile.autoPauseTimeoutMs = kAutoPauseTimeoutMs;
  profile.metersPerPulse = kMetersPerPulse;
  return profile;
}

SensorProcessor gSensor(makeProfile());
SessionManager gSession(kAutoPauseTimeoutMs);
bool gImmediateTelemetry = false;
uint32_t gLastTelemetryMs = 0;

void handleClientCommand(CommandType cmd) {
  const uint32_t now = millis();
  if (gSession.handleCommand(cmd, now)) {
    if (cmd == CommandType::SESSION_STOP) {
      gSensor.resetDistanceDelta();
    }
    Serial.printf("[%lu] [INFO] SESSION_CHANGE status=%s\n",
                  now,
                  sessionStatusToString(gSession.getStatus()));
    gImmediateTelemetry = true;
  }
}

CommServer gComm(kHttpPort, handleClientCommand);

void setupWifi() {
#if defined(WIFI_STA_SSID) && defined(WIFI_STA_PASSWORD)
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_STA_SSID, WIFI_STA_PASSWORD);
  uint32_t startMs = millis();
  while (WiFi.status() != WL_CONNECTED && (millis() - startMs) < 10000) {
    delay(250);
  }
  if (WiFi.status() == WL_CONNECTED) {
    Serial.printf("[%lu] [INFO] WIFI_READY mode=STA ssid=%s ip=%s\n",
                  millis(),
                  WIFI_STA_SSID,
                  WiFi.localIP().toString().c_str());
    return;
  }
#endif
  WiFi.mode(WIFI_AP);
  WiFi.softAP(WIFI_AP_SSID, WIFI_AP_PASSWORD);
  Serial.printf("[%lu] [INFO] WIFI_READY mode=AP ssid=%s ip=%s\n",
                millis(),
                WIFI_AP_SSID,
                WiFi.softAPIP().toString().c_str());
}

}  // namespace

void setup() {
  Serial.begin(115200);
  Serial.println();
  Serial.printf("[%lu] [INFO] BOOT CycloTren-PoC\n", millis());

  pinMode(kSpeedSensorPin, INPUT_PULLUP);
  attachInterrupt(digitalPinToInterrupt(kSpeedSensorPin), onSpeedSensorPulse, FALLING);

  setupWifi();
  gComm.begin();
}

void loop() {
  const uint32_t now = millis();

  if (gPulsePending) {
    noInterrupts();
    const uint32_t pulseMs = gPulseTimestampMs;
    gPulsePending = false;
    interrupts();
    gSensor.onPulse(pulseMs);
  }

  gSensor.tick(now);

  const float deltaKm = gSensor.consumeDistanceDeltaKm();
  const bool hasPulse = gSensor.getLastValidPulseMs() > 0;
  if (gSession.update(now, gSensor.getLastValidPulseMs(), hasPulse, deltaKm)) {
    Serial.printf("[%lu] [INFO] SESSION_CHANGE status=%s\n",
                  now,
                  sessionStatusToString(gSession.getStatus()));
    gImmediateTelemetry = true;
  }

  if (gImmediateTelemetry || (now - gLastTelemetryMs) >= kTelemetryIntervalMs) {
    gImmediateTelemetry = false;
    gLastTelemetryMs = now;

    TelemetryFrame frame;
    frame.timestampMs = now;
    frame.cadenceRpm = gSensor.getRpm();
    frame.speedKmh = gSensor.getSpeedKmh();
    frame.distanceKm = gSession.getDistanceKm();
    frame.elapsedSeconds = gSession.getElapsedSeconds();
    frame.status = gSession.getStatus();

    gComm.sendTelemetry(frame);
    gComm.cleanupClients();
  }
}
