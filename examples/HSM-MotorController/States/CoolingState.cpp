#include <Arduino.h>
#include "../MotorContext.hpp"

static void enter(MotorContext* const ctx)
{
    ctx->elapsed = millis();
    digitalWrite(PIN_FAN, HIGH);
}

static void update(MotorContext* const ctx)
{
    if (ctx->current - ctx->elapsed >= 3000UL)
        ctx->hsm->transitionTo(MotorContext::sRunning);
}

static void exit(MotorContext* const ctx)
{
    digitalWrite(PIN_FAN, LOW);
}

HState<MotorContext> MotorContext::sCooling(&MotorContext::sActiveGroup, enter, update, exit);
