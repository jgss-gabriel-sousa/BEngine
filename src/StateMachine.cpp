#include "StateMachine.h"
#include <utility>

void StateMachine::AddState(StateRef newState, bool isReplacing){
    if(!newState){
        return;
    }

    this->isAdding = true;
    this->isReplacing = isReplacing;

    this->newState = std::move(newState);
}

void StateMachine::RemoveState(){
    isRemoving = true;
}

void StateMachine::Clear(){
    while(!states.empty()){
        states.pop();
    }
    newState.reset();
    isRemoving = false;
    isAdding = false;
    isReplacing = false;
}

void StateMachine::ProcessStateChanges(){
    if(isRemoving){
        isRemoving = false;
        if(!states.empty()){
            states.pop();
            if(!states.empty()){
                states.top()->Resume();
            }
        }
    }
    if(isAdding){
        isAdding = false;
        if(newState){
            if(!states.empty()){
                if(isReplacing){
                    states.pop();
                }else{
                    states.top()->Pause();
                }
            }
            states.push(std::move(newState));
            states.top()->Init();
        }
    }
}

StateRef &StateMachine::GetActiveState(){
    return states.top();
}

