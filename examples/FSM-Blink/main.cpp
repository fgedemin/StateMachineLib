#include <Arduino.h>
#include <FiniteStateMachine.hpp>

extern FState<void> sOff;
extern FState<void> sOn;

FSM<void> fsm(nullptr);
unsigned long elapsed = 0;

static void offEnter(void* const)
{
    elapsed = millis();
    digitalWrite(LED_BUILTIN, LOW);
}

static void offUpdate(void* const)
{
    if (millis() - elapsed >= 500UL)
        fsm.transitionTo(sOn);
}

static void onEnter(void* const)
{
    elapsed = millis();
    digitalWrite(LED_BUILTIN, HIGH);
}

static void onUpdate(void* const)
{
    if (millis() - elapsed >= 500UL)
        fsm.transitionTo(sOff);
}

FState<void> sOff(offEnter, offUpdate, nullptr);
FState<void> sOn(onEnter, onUpdate, nullptr);

void setup()
{
    pinMode(LED_BUILTIN, OUTPUT);
    fsm.transitionTo(sOff);
}

void loop()
{
    fsm.update();
}
