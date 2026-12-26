#include "CommServer.h"

#include <Arduino.h>
#include <LittleFS.h>
#include <cstdio>
#include "config.h"

namespace cyclotren {

CommServer::CommServer(uint16_t port, CommandCallback onCommand)
    : server_(port),
      ws_("/ws"),
      onCommand_(std::move(onCommand)),
      rateLimiter_(kRateLimitWindowMs, kRateLimitMaxMsgs) {}

void CommServer::begin() {
  if (!LittleFS.begin()) {
    Serial.println(F("[0] [ERROR] LITTLEFS_MOUNT_FAILED"));
  }

  ws_.onEvent([this](AsyncWebSocket* server,
                     AsyncWebSocketClient* client,
                     AwsEventType type,
                     void* arg,
                     uint8_t* data,
                     size_t len) {
    this->onWsEvent(server, client, type, arg, data, len);
  });
  server_.addHandler(&ws_);

  server_.on("/health", HTTP_GET, [this](AsyncWebServerRequest* request) {
    char buf[128];
    std::snprintf(buf,
                  sizeof(buf),
                  "{\"status\":\"ok\",\"uptimeMs\":%lu,\"wsClients\":%u}",
                  static_cast<unsigned long>(millis()),
                  static_cast<unsigned int>(this->getClientCount()));
    request->send(200, "application/json", buf);
  });

  server_.serveStatic("/", LittleFS, "/").setDefaultFile("index.html");
  server_.begin();
}

void CommServer::sendTelemetry(const TelemetryFrame& frame) {
  if (!hasActiveClient_) {
    return;
  }
  char buf[ProtocolCodec::kMaxFrameBytes];
  const size_t n = ProtocolCodec::serializeTelemetry(frame, buf, sizeof(buf));
  if (n > 0) {
    ws_.text(activeClientId_, buf, n);
  }
}

void CommServer::cleanupClients() {
  ws_.cleanupClients();
}

uint8_t CommServer::getClientCount() const {
  return hasActiveClient_ ? 1 : 0;
}

void CommServer::sendError(AsyncWebSocketClient* client, ErrorCode code, const char* msg) {
  char buf[ProtocolCodec::kMaxFrameBytes];
  const size_t n = ProtocolCodec::serializeError(code, msg, buf, sizeof(buf));
  if (n > 0 && client != nullptr) {
    client->text(buf, n);
  }
}

void CommServer::onWsEvent(AsyncWebSocket* /*server*/,
                           AsyncWebSocketClient* client,
                           AwsEventType type,
                           void* arg,
                           uint8_t* data,
                           size_t len) {
  if (type == WS_EVT_CONNECT) {
    if (hasActiveClient_ && activeClientId_ != client->id()) {
      sendError(client, ErrorCode::BUSY, "Another client is already connected");
      client->close(4001, "BUSY");
      return;
    }
    hasActiveClient_ = true;
    activeClientId_ = client->id();
    Serial.printf("[%lu] [INFO] WS_CONNECT id=%u\n", (unsigned long)millis(), client->id());
    return;
  }

  if (type == WS_EVT_DISCONNECT) {
    if (hasActiveClient_ && activeClientId_ == client->id()) {
      hasActiveClient_ = false;
      activeClientId_ = 0;
      Serial.printf("[%lu] [INFO] WS_DISCONNECT id=%u\n", (unsigned long)millis(), client->id());
    }
    return;
  }

  if (type == WS_EVT_DATA) {
    AwsFrameInfo* info = static_cast<AwsFrameInfo*>(arg);
    if (!info->final || info->index != 0 || info->len != len || info->opcode != WS_TEXT) {
      return;
    }

    const uint32_t now = millis();
    if (!rateLimiter_.allow(now)) {
      Serial.printf("[%lu] [WARN] RATE_LIMIT_DROP\n", (unsigned long)now);
      sendError(client, ErrorCode::RATE_LIMIT_DROP, "Rate limit exceeded");
      return;
    }

    if (len == 0 || len > ProtocolCodec::kMaxFrameBytes) {
      sendError(client, ErrorCode::INVALID_JSON, "Frame size out of bounds");
      return;
    }

    CommandMessage cmd;
    const ErrorCode err = ProtocolCodec::parseCommand(reinterpret_cast<const char*>(data), len, cmd);
    if (err != ErrorCode::NONE) {
      Serial.printf("[%lu] [WARN] INVALID_CMD code=%s\n",
                    (unsigned long)now,
                    errorCodeToString(err));
      sendError(client, err, "Invalid command");
      return;
    }

    if (cmd.type == CommandType::PING) {
      char buf[64];
      const size_t n = ProtocolCodec::serializePong(now, buf, sizeof(buf));
      if (n > 0) {
        client->text(buf, n);
      }
      return;
    }

    if (onCommand_) {
      onCommand_(cmd.type);
    }
  }
}

}  // namespace cyclotren
