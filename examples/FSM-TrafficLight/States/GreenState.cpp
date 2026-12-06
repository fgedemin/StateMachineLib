#include <Arduino.h>
#include "../TrafficContext.hpp"

static void enter(TrafficContext* const ctx)
{
    ctx->elapsed = millis();
    ctx->pedRequested = false;
    digitalWrite(PIN_GREEN, HIGH);
}

static void update(TrafficContext* const ctx)
{
    if (digitalRead(PIN_EMERGENCY) == HIGH)
    {
        ctx->fsm->transitionTo(TrafficContext::sEmergency, true);
        return;
    }

    if (digitalRead(PIN_PED_BTN) == HIGH)
        ctx->pedRequested = true;

    unsigned long duration = ctx->pedRequested ? 3000UL : 8000UL;

    if (millis() - ctx->elapsed >= duration)
        ctx->fsm->transitionTo(TrafficContext::sYellow);
}

static void exit(TrafficContext* const ctx)
{
    digitalWrite(PIN_GREEN, LOW);
}

FState<TrafficContext> TrafficContext::sGreen(enter, update, exit);
