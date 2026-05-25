#pragma once

#include "SinglePortModule.h"
#include "concurrency/OSThread.h"
#include "configuration.h"

class PingKingdomModule : public SinglePortModule, private concurrency::OSThread
{
    bool firstTime = true;

  public:
    PingKingdomModule();

  protected:
    virtual bool wantPacket(const meshtastic_MeshPacket *p) override { return false; }
    virtual int32_t runOnce() override;
};

extern PingKingdomModule *pingKingdomModule;
