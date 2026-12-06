#include <Arduino.h>
#include "../TrafficContext.hpp"

static void enter(TrafficContext* const ctx)
{
    ctx->lastBlink = millis();
    ctx->blinkOn = true;
    digitalWrite(PIN_RED, HIGH);
}

static void update(TrafficContext* const ctx)
{
    unsigned long now = millis();

    if (now - ctx->lastBlink >= 500UL)
    {
        ctx->lastBlink = now;
        ctx->blinkOn = ctx->blinkOn == false;
        digitalWrite(PIN_RED, ctx->blinkOn ? HIGH : LOW);
    }

    if (digitalRead(PIN_EMERGENCY) == LOW)
        ctx->fsm->transitionTo(TrafficContext::sRed);
}

static void exit(TrafficContext* const ctx)
{
    digitalWrite(PIN_RED, LOW);
}

FState<TrafficContext> TrafficContext::sEmergency(enter, update, exit);
