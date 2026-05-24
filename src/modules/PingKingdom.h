#pragma once

#include "MeshModule.h"
#include "concurrency/OSThread.h"
#include "configuration.h"
#include <Arduino.h>
#include <functional>

class PingKingdomModule : private concurrency::OSThread
{
    bool firstTime = 1;

  public:
    PingKingdomModule();

  protected:
    unsigned int my_interval = 10000; // interval in millisconds
    virtual int32_t runOnce() override;
};

extern PingKingdomModule *pingKingdomModule;
