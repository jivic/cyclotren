#include <Arduino.h>
#include <ESP8266WiFi.h>

#include "CommServer.h"
#include "HeartRateProcessor.h"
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
HeartRateProcessor gHeartRate(kHeartRateThreshold,
                              kHeartRateLowThreshold,
                              kHeartRateTimeoutMs);
bool gImmediateTelemetry = false;
uint32_t gLastTelemetryMs = 0;
bool gRepeaterActive = false;
uint32_t gRepeaterStartMs = 0;
bool gOldCompPowerOn = false;
constexpr uint32_t kHeartRateSampleIntervalMs = 10;  // 100 Hz vzorkovanie (úplne stačí pre tep)
uint32_t gLastHeartRateSampleMs = 0;

void handleClientCommand(CommandType cmd) {
  const uint32_t now = millis();
  if (cmd == CommandType::OLD_COMP_POWER_ON || cmd == CommandType::OLD_COMP_POWER_OFF) {
    const bool nextState = (cmd == CommandType::OLD_COMP_POWER_ON);
    if (nextState != gOldCompPowerOn) {
      gOldCompPowerOn = nextState;
      digitalWrite(kOldCompPowerPin, gOldCompPowerOn ? HIGH : LOW);
      Serial.printf("[%lu] [INFO] OLD_COMP_POWER state=%s\n",
                    (unsigned long)now,
                    gOldCompPowerOn ? "ON" : "OFF");
      gImmediateTelemetry = true;
    }
    return;
  }
  if (gSession.handleCommand(cmd, now)) {
    if (cmd == CommandType::SESSION_STOP) {
      gSensor.resetDistanceDelta();
    }
    Serial.printf("[%lu] [INFO] SESSION_CHANGE status=%s\n",
                  (unsigned long)now,
                  sessionStatusToString(gSession.getStatus()));
    gImmediateTelemetry = true;
  }
}

CommServer gComm(kHttpPort, handleClientCommand);

void setupWifi() {
  const char* staStatus = "not_configured";
#if defined(WIFI_STA_SSID) && defined(WIFI_STA_PASSWORD)
  staStatus = "failed";
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_STA_SSID, WIFI_STA_PASSWORD);
  uint32_t startMs = millis();
  while (WiFi.status() != WL_CONNECTED && (millis() - startMs) < 10000) {
    delay(250);
  }
  if (WiFi.status() == WL_CONNECTED) {
    Serial.printf("[%lu] [INFO] WIFI_READY mode=STA sta=connected ssid=%s ip=%s\n",
                  (unsigned long)millis(),
                  WIFI_STA_SSID,
                  WiFi.localIP().toString().c_str());
    return;
  }
#endif

  Serial.begin(115200);
  delay(100);
  Serial.println();
  Serial.println("AP booting");

  WiFi.persistent(false);
  WiFi.disconnect(true);
  delay(100);
  WiFi.mode(WIFI_AP);
  if (!WiFi.softAP(WIFI_AP_SSID, WIFI_AP_PASSWORD, 1, false, 4)) {
    Serial.printf("[%lu] [ERROR] WIFI_AP_START_FAILED\n", (unsigned long)millis());
    return;
  }
  Serial.printf("[%lu] [INFO] WIFI_READY mode=AP sta=%s ssid=%s ip=%s\n",
                (unsigned long)millis(),
                staStatus,
                WIFI_AP_SSID,
                WiFi.softAPIP().toString().c_str());
}

}  // namespace

void setup() {
  Serial.begin(115200);
  Serial.println();
  Serial.printf("[%lu] [INFO] BOOT CycloTren-PoC\n", (unsigned long)millis());

  pinMode(kSpeedSensorPin, INPUT_PULLUP);
  attachInterrupt(digitalPinToInterrupt(kSpeedSensorPin), onSpeedSensorPulse, FALLING);

  // Open-drain idle: high-impedance INPUT (no AA batteries allowed in AK070A)
  pinMode(kPulseRepeaterPin, INPUT);

  // Optional original computer power control (default OFF)
  pinMode(kOldCompPowerPin, OUTPUT);
  digitalWrite(kOldCompPowerPin, LOW);

  setupWifi();
  gComm.begin();
}

void loop() {
  const uint32_t now = millis();

  // Neblokujúce čítanie tepu každých 10 ms (nezaťažuje Wi-Fi RF na ESP8266)
  if ((now - gLastHeartRateSampleMs) >= kHeartRateSampleIntervalMs) {
    gLastHeartRateSampleMs = now;
    gHeartRate.update(static_cast<uint16_t>(analogRead(kHeartRateAdcPin)), now);
  }

  if (gPulsePending) {
    noInterrupts();
    const uint32_t pulseMs = gPulseTimestampMs;
    gPulsePending = false;
    interrupts();
    if (gSensor.onPulse(pulseMs)) {
      pinMode(kPulseRepeaterPin, OUTPUT);
      digitalWrite(kPulseRepeaterPin, LOW);
      gRepeaterActive = true;
      gRepeaterStartMs = now;
    }
  }

  if (gRepeaterActive && (now - gRepeaterStartMs) >= kPulseRepeaterWidthMs) {
    pinMode(kPulseRepeaterPin, INPUT);
    gRepeaterActive = false;
  }

  gSensor.tick(now);

  const float deltaKm = gSensor.consumeDistanceDeltaKm();
  const bool hasPulse = gSensor.getLastValidPulseMs() > 0;
  if (gSession.update(now, gSensor.getLastValidPulseMs(), hasPulse, deltaKm)) {
    Serial.printf("[%lu] [INFO] SESSION_CHANGE status=%s\n",
                  (unsigned long)now,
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
    frame.oldCompPowerOn = gOldCompPowerOn;
    frame.heartRateBpm = gHeartRate.getBpm();
    frame.heartRateConnected = gHeartRate.isConnected(now);

    gComm.sendTelemetry(frame);
    gComm.cleanupClients();
  }

  // Uvoľnenie procesora pre interný Wi-Fi stack ESP8266
  delay(1);
}