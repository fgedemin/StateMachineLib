#include <Arduino.h>
#include "../MotorContext.hpp"

static void enter(MotorContext* const ctx)
{
    ctx->cycles = 0;
    digitalWrite(PIN_LED, HIGH);
}

static void update(MotorContext* const ctx)
{
    ctx->current = millis();

    if (digitalRead(PIN_ESTOP) == HIGH)
    {
        ctx->hsm->transitionTo(MotorContext::sFault, true);
        return;
    }

    if (digitalRead(PIN_POWER) == LOW)
        ctx->hsm->transitionTo(MotorContext::sIdle);
}

static void exit(MotorContext* const ctx)
{
    digitalWrite(PIN_LED, LOW);
}

HState<MotorContext> MotorContext::sActiveGroup(nullptr, enter, update, exit);
