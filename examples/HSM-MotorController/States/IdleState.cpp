#include <Arduino.h>
#include "../MotorContext.hpp"

static void enter(MotorContext* const ctx)
{
    digitalWrite(PIN_LED, LOW);
}

static void update(MotorContext* const ctx)
{
    if (digitalRead(PIN_POWER) == HIGH)
        ctx->hsm->transitionTo(MotorContext::sRunning);
}

HState<MotorContext> MotorContext::sIdle(nullptr, enter, update, nullptr);
