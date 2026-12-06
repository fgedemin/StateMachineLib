#include <Arduino.h>
#include "../TrafficContext.hpp"

static void enter(TrafficContext* const ctx)
{
    ctx->elapsed = millis();
    digitalWrite(PIN_YELLOW, HIGH);
}

static void update(TrafficContext* const ctx)
{
    if (digitalRead(PIN_EMERGENCY) == HIGH)
    {
        ctx->fsm->transitionTo(TrafficContext::sEmergency, true);
        return;
    }

    if (millis() - ctx->elapsed >= 2000UL)
        ctx->fsm->transitionTo(TrafficContext::sRed);
}

static void exit(TrafficContext* const ctx)
{
    digitalWrite(PIN_YELLOW, LOW);
}

FState<TrafficContext> TrafficContext::sYellow(enter, update, exit);
