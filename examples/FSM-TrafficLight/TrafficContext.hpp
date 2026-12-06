#pragma once
#include <FiniteStateMachine.hpp>
#include <stdint.h>

constexpr uint8_t PIN_PED_BTN   = 2;
constexpr uint8_t PIN_EMERGENCY = 3;
constexpr uint8_t PIN_GREEN     = 8;
constexpr uint8_t PIN_YELLOW    = 9;
constexpr uint8_t PIN_RED       = 10;

struct TrafficContext
{
    static FState<TrafficContext> sGreen;
    static FState<TrafficContext> sYellow;
    static FState<TrafficContext> sRed;
    static FState<TrafficContext> sEmergency;

    unsigned long elapsed;
    unsigned long lastBlink;
    bool pedRequested;
    bool blinkOn;

    FSM<TrafficContext>* fsm;
};
