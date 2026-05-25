#include "PingKingdom.h"
#include "Channels.h"
#include "MeshService.h"
#include "configuration.h"

PingKingdomModule *pingKingdomModule;

PingKingdomModule::PingKingdomModule()
    : SinglePortModule("pingkingdom", meshtastic_PortNum_TEXT_MESSAGE_APP), concurrency::OSThread("PingKingdom")
{
}

int32_t PingKingdomModule::runOnce()
{
    if (firstTime) {
        firstTime = false;
        LOG_INFO("PingKingdom starting");
    }

    ChannelIndex chIdx = UINT8_MAX;
    for (ChannelIndex i = 0; i < channels.getNumChannels(); i++) {
        if (strcasecmp(channels.getName(i), "comms") == 0) {
            chIdx = i;
            break;
        }
    }
    if (chIdx == UINT8_MAX) {
        LOG_DEBUG("PingKingdom: no 'comms' channel configured, skipping");
        return 60 * 1000;
    }

    meshtastic_MeshPacket *p = allocDataPacket();
    p->to = NODENUM_BROADCAST;
    p->channel = chIdx;
    p->want_ack = false;
    p->decoded.want_response = false;

    const char *msg = "ping";
    p->decoded.payload.size = strlen(msg);
    memcpy(p->decoded.payload.bytes, msg, p->decoded.payload.size);

    LOG_INFO("PingKingdom sending ping on channel %d", chIdx);
    service->sendToMesh(p);

    return 60 * 1000; // 1 minute
}
