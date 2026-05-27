#include "MessageRelay.h"
#include "MeshService.h"
#include "NodeDB.h"
#include "configuration.h"
#include "toolz_socket.h"
#include "ArduinoJson.h"
#include "secrets.h"
#if HAS_WIFI && !defined(ARCH_PORTDUINO) || defined(MESHTASTIC_EXCLUDE_WIFI)
#include "mesh/wifi/WiFiAPClient.h"
#endif

MessageRelay *messageRelay;
ToolzSocket::WebSocket websocket;


void MessageRelay::wsDisconnect()
{
    if (ToolzSocket::webSocket.isConnected()) {
        LOG_INFO("MessageRelay: Disconnecting WebSocket");
        ToolzSocket::webSocket.disconnect();
    }
}

bool MessageRelay::wsSend(const char *buf, size_t len)
{
    websocket.send(buf);
    LOG_INFO("MessageRelay: wsSend(%u bytes) — stub", (unsigned)len);
    return false;
}

bool MessageRelay::wsIsConnected()
{
    return ToolzSocket::webSocket.isConnected();
}

// ---------------------------------------------------------------------------

MessageRelay::MessageRelay()
    : SinglePortModule("relay", meshtastic_PortNum_TEXT_MESSAGE_APP), concurrency::OSThread("MessageRelay")
{
}

MessageRelay::~MessageRelay()
{
    wsDisconnect();
}

int32_t MessageRelay::runOnce()
{
#if HAS_WIFI && !defined(ARCH_PORTDUINO)
    if (firstRun) {
        websocket.init({.url = WS_HOST, .port = WS_PORT, .path = WS_PATH}, [](const char *message) {
            LOG_INFO("MessageRelay: Received message from WebSocket: %s", message);
        });
        firstRun = false;
        LOG_INFO("MessageRelay: WebSocket initialized");
    }

    if (WiFi.status() != WL_CONNECTED) {
        LOG_INFO("MessageRelay: WiFi not connected, cannot relay messages");
        return 2000; // retry in 2 s
    }

    websocket.run();
    LOG_DEBUG("MessageRelay: WebSocket status — %s", ToolzSocket::webSocket.isConnected() ? "connected" : "disconnected");
    return 100; // poll every 100 ms
#else
    return 60000; // no WiFi on this platform
#endif
}

ProcessMessage MessageRelay::handleReceived(const meshtastic_MeshPacket &mp)
{
    auto &p = mp.decoded;
    LOG_INFO("MessageRelay: from=0x%08x id=0x%x len=%u", mp.from, mp.id, p.payload.size);

    if (ToolzSocket::webSocket.isConnected()) {
        JsonDocument doc;
        doc["producer"] = "meshtastic";
        doc["radio"] = owner.long_name;
        doc["action"] = "mesh_message";
        doc["value"]  = reinterpret_cast<const char *>(p.payload.bytes);

        char buf[512];
        size_t n = serializeJson(doc, buf, sizeof(buf));
        wsSend(buf, n);
    } else {
        LOG_DEBUG("MessageRelay: WebSocket not ready, dropping message");
    }

    return ProcessMessage::CONTINUE;
}

bool MessageRelay::wantPacket(const meshtastic_MeshPacket *p)
{
    return MeshService::isTextPayload(p);
}
