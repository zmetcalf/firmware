#pragma once
#include "SinglePortModule.h"
#include "concurrency/OSThread.h"

/**
 * Relays incoming mesh text messages to a WebSocket server.
 * WiFi is managed by the firmware (WiFiAPClient); this module waits for
 * WL_CONNECTED before initiating the WebSocket handshake.
 *
 * Replace the three socket stubs with calls into your WebSocket library.
 * Your library's init should NOT call WiFi.begin() — pass a connect-only
 * variant that skips straight to webSocket.begin(...).
 */
class MessageRelay : public SinglePortModule, private concurrency::OSThread
{
  public:
    MessageRelay();
    ~MessageRelay();

  protected:
    virtual ProcessMessage handleReceived(const meshtastic_MeshPacket &mp) override;
    virtual bool wantPacket(const meshtastic_MeshPacket *p) override;

    // OSThread: polls WiFi status and drives WebSocket reconnect.
    virtual int32_t runOnce() override;

  private:
    // --- WebSocket stubs -----------------------------------------------------
    // Replace these bodies with your real library calls.
    // connect(): called once WiFi is up; must NOT call WiFi.begin().
    void wsDisconnect();
    bool wsSend(const char *buf, size_t len);
    bool wsIsConnected();
    bool firstRun = true; // Only call wsInit() once, when WiFi first comes up.
    // -------------------------------------------------------------------------
};

extern MessageRelay *messageRelay;
