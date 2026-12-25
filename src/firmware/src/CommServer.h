#pragma once

#include <ESPAsyncWebServer.h>
#include <functional>
#include "ProtocolCodec.h"
#include "Types.h"

namespace cyclotren {

/**
 * @brief Serves static Web UI from LittleFS and handles single-client WebSocket telemetry/commands.
 */
class CommServer {
 public:
  using CommandCallback = std::function<void(CommandType)>;

  CommServer(uint16_t port, CommandCallback onCommand);

  void begin();
  void sendTelemetry(const TelemetryFrame& frame);
  void cleanupClients();
  uint8_t getClientCount() const;

 private:
  void onWsEvent(AsyncWebSocket* server,
                 AsyncWebSocketClient* client,
                 AwsEventType type,
                 void* arg,
                 uint8_t* data,
                 size_t len);
  void sendError(AsyncWebSocketClient* client, ErrorCode code, const char* msg);

  AsyncWebServer server_;
  AsyncWebSocket ws_;
  CommandCallback onCommand_;
  RateLimiter rateLimiter_;
  uint32_t activeClientId_ = 0;
  bool hasActiveClient_ = false;
};

}  // namespace cyclotren
