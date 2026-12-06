#pragma once
#include <HierarchicalStateMachine.hpp>
#include <stdint.h>

constexpr uint8_t PIN_POWER = 2;
constexpr uint8_t PIN_ESTOP = 3;
constexpr uint8_t PIN_MOTOR = 9;
constexpr uint8_t PIN_FAN   = 10;
constexpr uint8_t PIN_LED   = LED_BUILTIN;

struct MotorContext
{
    static HState<MotorContext> sIdle;
    static HState<MotorContext> sActiveGroup;
    static HState<MotorContext> sRunning;
    static HState<MotorContext> sCooling;
    static HState<MotorContext> sFault;

    unsigned long current;
    unsigned long elapsed;
    uint8_t cycles;

    HSM<MotorContext, 2>* hsm;
};
