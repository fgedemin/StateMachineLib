#pragma once
#include "StateBase.hpp"
#include "StateController.hpp"

namespace FiniteSystem
{
    template<class TContext>
    struct State : StateBase<TContext>
    {
        State(StateCallback<TContext> enter, StateCallback<TContext> update, StateCallback<TContext> exit) : StateBase<TContext>(enter, update, exit)
        {

        }
    };

    template<class TContext>
    class StateMachine
    {
    public:
        explicit StateMachine(TContext* context) : controller(context)
        {

        }

        bool isCurrentState(State<TContext>& target) const
        {
            return controller.isCurrentState(target);
        }

        void update();
        void transitionTo(State<TContext>& target, bool immediate = false);

    private:
        void applyTransition();

        StateController<TContext, State<TContext>> controller;
    };
}

template<class TContext>
using FState = FiniteSystem::State<TContext>;

template<class TContext>
using FSM = FiniteSystem::StateMachine<TContext>;

template<class TContext>
void FiniteSystem::StateMachine<TContext>::transitionTo(FiniteSystem::State<TContext>& target, bool immediate)
{
    controller.schedule(target);

    if (immediate)
        applyTransition();
}

template<class TContext>
void FiniteSystem::StateMachine<TContext>::applyTransition()
{
    if (controller.isTransitionPending() == false)
        return;

    uint8_t const version = controller.getVersion();
    State<TContext>* const target = controller.take();
    State<TContext>* const state = controller.getActiveState();

    if (state && controller.exit(state, nullptr, version) == false)
        return;

    controller.setCurrentState(target);
    controller.enter(target, version);
}

template<class TContext>
void FiniteSystem::StateMachine<TContext>::update()
{
    uint8_t const version = controller.getVersion();

    if (controller.isTransitionPending())
    {
        applyTransition();

        if (controller.isStale(version))
            return;
    }

    if (State<TContext>* const active = controller.getActiveState())
        controller.update(active, version);
}
