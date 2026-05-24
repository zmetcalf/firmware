#include "PingKingdom.h"
#include "MeshService.h"
#include "configuration.h"
#include <Arduino.h>

/*
Ping Kingdom Module allows for the execution of custom code at a set interval.
*/
PingKingdomModule *pingKingdomModule;

PingKingdomModule::PingKingdomModule() : concurrency::OSThread("PingKingdomModule") {}

int32_t PingKingdomModule::runOnce()
{

    bool enabled = true;
    if (!enabled)
        return disable();

    if (firstTime) {
        // do something the first time we run
        firstTime = 0;
        LOG_INFO("first time Ping Kingdom running");
    }

    LOG_INFO("Ping Kingdom executing");
    return (my_interval);
}
