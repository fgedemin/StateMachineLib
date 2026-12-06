#include <Arduino.h>
#include "../MotorContext.hpp"

static void enter(MotorContext* const ctx)
{
    ctx->elapsed = millis();
}

static void update(MotorContext* const ctx)
{
    if (digitalRead(PIN_ESTOP) == LOW && millis() - ctx->elapsed >= 2000UL)
        ctx->hsm->transitionTo(MotorContext::sIdle);
}

HState<MotorContext> MotorContext::sFault(nullptr, enter, update, nullptr);
