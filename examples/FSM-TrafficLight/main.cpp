#include <Arduino.h>
#include "TrafficContext.hpp"

TrafficContext ctx;
FSM<TrafficContext> fsm(&ctx);

void setup()
{
    pinMode(PIN_PED_BTN, INPUT);
    pinMode(PIN_EMERGENCY, INPUT);
    pinMode(PIN_GREEN, OUTPUT);
    pinMode(PIN_YELLOW, OUTPUT);
    pinMode(PIN_RED, OUTPUT);

    ctx.fsm = &fsm;
    fsm.transitionTo(TrafficContext::sGreen);
}

void loop()
{
    fsm.update();
}
