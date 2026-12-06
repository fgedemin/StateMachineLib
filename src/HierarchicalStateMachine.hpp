#pragma once
#include "StateBase.hpp"
#include "StateController.hpp"

namespace HierarchicalSystem
{
    template<class TContext>
    struct State : StateBase<TContext>
    {
        State* const parent;

        State(State* parent, StateCallback<TContext> enter, StateCallback<TContext> update, StateCallback<TContext> exit) : StateBase<TContext>(enter, update, exit), parent(parent)
        {

        }
    };

    template<class TContext, uint8_t depth>
    class StateMachine
    {
        static_assert(depth > 0, "HSM depth must be at least 1.");

    public:
        explicit StateMachine(TContext* context, bool handleAncestorReentry = false) : controller(context), handleAncestorReentry(handleAncestorReentry)
        {

        }

        bool isCurrentState(State<TContext>& target) const
        {
            return controller.isCurrentState(target);
        }

        void update();
        void transitionTo(State<TContext>& target, bool immediate = false);

    private:
        static State<TContext>* findLeastCommonAncestorState(State<TContext>* const s1, State<TContext>* const s2);
        static uint8_t buildStateStack(State<TContext>* state, State<TContext>* const ancestor, State<TContext>** stateStack);

        void applyTransition();

        StateController<TContext, State<TContext>> controller;
        bool const handleAncestorReentry;
    };
}

template<class TContext>
using HState = HierarchicalSystem::State<TContext>;

template<class TContext, uint8_t depth>
using HSM = HierarchicalSystem::StateMachine<TContext, depth>;

template<class TContext, uint8_t depth>
HierarchicalSystem::State<TContext>* HierarchicalSystem::StateMachine<TContext, depth>::findLeastCommonAncestorState(HierarchicalSystem::State<TContext>* const s1, HierarchicalSystem::State<TContext>* const s2)
{
    if (s1 == nullptr || s2 == nullptr)
        return nullptr;

    if (s1 == s2)
        return s1->parent;

    if (s1->parent == s2)
        return s2;

    if (s2->parent == s1)
        return s1;

    auto c1 = s1, c2 = s2;

    while (c1 != c2)
    {
        c1 = c1 ? c1->parent : s2;
        c2 = c2 ? c2->parent : s1;
    }

    return c1;
}

template<class TContext, uint8_t depth>
uint8_t HierarchicalSystem::StateMachine<TContext, depth>::buildStateStack(State<TContext> *state, State<TContext> *const ancestor, State<TContext> **stateStack)
{
    uint8_t top = 0;

    while (state && state != ancestor && top < depth)
    {
        stateStack[top++] = state;
        state = state->parent;
    }

    return top;
}

template<class TContext, uint8_t depth>
void HierarchicalSystem::StateMachine<TContext, depth>::transitionTo(HierarchicalSystem::State<TContext>& target, bool immediate)
{
    controller.schedule(target);

    if (immediate)
        applyTransition();
}

template<class TContext, uint8_t depth>
void HierarchicalSystem::StateMachine<TContext, depth>::applyTransition()
{
    if (controller.isTransitionPending() == false)
        return;

    uint8_t const version = controller.getVersion();
    State<TContext>* const target = controller.take();

    State<TContext>* lca = findLeastCommonAncestorState(controller.getActiveState(), target);

    if (handleAncestorReentry && lca == target)
        lca = lca->parent;

    while (State<TContext>* const state = controller.getActiveState())
    {
        if (state == lca)
            break;

        if (controller.exit(state, state->parent, version) == false)
            return;
    }

    controller.setCurrentState(target);

    State<TContext>* stack[depth];
    uint8_t count = buildStateStack(target, lca, stack);

    while (count > 0)
    {
        if (controller.enter(stack[--count], version) == false)
            return;
    }
}

template<class TContext, uint8_t depth>
void HierarchicalSystem::StateMachine<TContext, depth>::update()
{
    uint8_t const version = controller.getVersion();

    if (controller.isTransitionPending())
    {
        applyTransition();

        if (controller.isStale(version))
            return;
    }

    State<TContext>* const active = controller.getActiveState();

    if (active == nullptr)
        return;

    State<TContext>* stack[depth];
    uint8_t count = buildStateStack(active, nullptr, stack);

    while (count > 0)
    {
        if (controller.update(stack[--count], version) == false)
            return;
    }
}
