#include <Arduino.h>
#include "../MotorContext.hpp"

static void enter(MotorContext* const ctx)
{
    ctx->elapsed = millis();
    digitalWrite(PIN_MOTOR, HIGH);
}

static void update(MotorContext* const ctx)
{
    if (ctx-> current - ctx->elapsed >= 5000UL)
    {
        ctx->cycles++;
        ctx->hsm->transitionTo(MotorContext::sCooling);
    }
}

static void exit(MotorContext* const ctx)
{
    digitalWrite(PIN_MOTOR, LOW);
}

HState<MotorContext> MotorContext::sRunning(&MotorContext::sActiveGroup, enter, update, exit);
