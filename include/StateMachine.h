#pragma once

#include <memory>
#include <stack>

#include "State.h"

typedef std::unique_ptr<State> StateRef;

class StateMachine{
    public:
        StateMachine() = default;
        ~StateMachine() = default;

        void AddState(StateRef newState, bool isReplacing = true);
        void RemoveState();
        void Clear();

        void ProcessStateChanges();

        StateRef &GetActiveState();
        bool IsEmpty() const { return states.empty(); }

    private:
        std::stack<StateRef> states;
        StateRef newState;

        bool isRemoving = false;
        bool isAdding = false;
        bool isReplacing = false;
};
