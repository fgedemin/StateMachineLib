#pragma once
#include<stdint.h>

template<class TContext, class TState>
class StateController
{
public:
    explicit StateController(TContext* context) : context(context), currentState(nullptr), activeState(nullptr), pendingState(nullptr), version(0)
    {

    }

    bool isCurrentState(TState& target) const
    {
        return currentState == &target;
    }

    bool isTransitionPending() const
    {
        return pendingState != nullptr;
    }

    uint8_t getVersion() const
    {
        return version;
    }

    bool isStale(uint8_t other) const
    {
        return version != other;
    }

    TState* getActiveState() const
    {
        return activeState;
    }

    void setCurrentState(TState* state)
    {
        currentState = state;
    }

    void schedule(TState& target)
    {
        pendingState = &target;
        ++version;
    }

    TState* take()
    {
        TState* target = pendingState;
        pendingState = nullptr;
        return target;
    }

    bool enter(TState* state, uint8_t version)
    {
        activeState = state;
        state->enter(context);

        return this->version == version;
    }

    bool update(TState* state, uint8_t version)
    {
        state->update(context);

        return this->version == version;
    }

    bool exit(TState* state, TState* next, uint8_t version)
    {
        activeState = next;
        state->exit(context);

        return this->version == version;
    }

private:
    TContext* const context;
    TState* currentState;
    TState* activeState;
    TState* pendingState;
    uint8_t version;
};
