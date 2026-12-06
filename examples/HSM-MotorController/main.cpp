#include <Arduino.h>
#include "MotorContext.hpp"

MotorContext ctx;
HSM<MotorContext, 2> hsm(&ctx);

void setup()
{
    pinMode(PIN_POWER, INPUT);
    pinMode(PIN_ESTOP, INPUT);
    pinMode(PIN_MOTOR, OUTPUT);
    pinMode(PIN_FAN, OUTPUT);
    pinMode(PIN_LED, OUTPUT);

    ctx.hsm = &hsm;
    hsm.transitionTo(MotorContext::sIdle);
}

void loop()
{
    hsm.update();
}
