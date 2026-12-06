#include <Arduino.h>
#include "../TrafficContext.hpp"

static void enter(TrafficContext* const ctx)
{
    ctx-> elapsed = millis();
    digitalWrite(PIN_RED, HIGH);
}

static void update(TrafficContext* const ctx)
{
    if (digitalRead(PIN_EMERGENCY) == HIGH)
    {
        ctx->fsm->transitionTo(TrafficContext::sEmergency, true);
        return;
    }

    if (millis() - ctx->elapsed >= 5000UL)
        ctx->fsm->transitionTo(TrafficContext::sGreen);
}

static void exit(TrafficContext* const ctx)
{
    digitalWrite(PIN_RED, LOW);
}

FState<TrafficContext> TrafficContext::sRed(enter, update, exit);
