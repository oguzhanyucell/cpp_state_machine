#include "StateMachine.hpp"

/** Array of state handler functions */
const StateMachine::StateHandler StateMachine::stateHandlers[] = {
    &StateMachine::stateIdle,
    &StateMachine::state1,
    &StateMachine::state2,
    &StateMachine::state3,
    &StateMachine::stateDone
}; 

/** Converts a state to a string representation */
const char* StateMachine::stateToString(State state)
{
    switch (state)
    {
        case State::IDLE: return "IDLE";
        case State::STATE1: return "STATE1";
        case State::STATE2: return "STATE2";
        case State::STATE3: return "STATE3";
        case State::DONE: return "DONE";
        default: return "UNKNOWN";
    }
}

/** Handler for the IDLE state */
StateResult StateMachine::stateIdle()
{
    LOG_INFO("Current State: %s ", stateToString(currentState));
    nextState = State::STATE1;
    LOG_INFO("Next State: %s -> %s", stateToString(currentState), stateToString(nextState));
    return StateResult::SUCCESS;
}

/** Handler for STATE1 */
StateResult StateMachine::state1()
{
    LOG_INFO("Current State: %s ", stateToString(currentState));
    nextState = State::STATE2;
    LOG_INFO("Next State: %s -> %s", stateToString(currentState), stateToString(nextState));
    return StateResult::SUCCESS;
}

/** Handler for STATE2 */
StateResult StateMachine::state2()
{
    LOG_INFO("Current State: %s ", stateToString(currentState));
    nextState = State::STATE3;
    LOG_INFO("Next State: %s -> %s", stateToString(currentState), stateToString(nextState));
    return StateResult::SUCCESS;
}

/** Handler for STATE3 */
StateResult StateMachine::state3()
{
    LOG_INFO("Current State: %s ", stateToString(currentState));
    nextState = State::DONE;
    LOG_INFO("Next State: %s -> %s", stateToString(currentState), stateToString(nextState));
    return StateResult::SUCCESS;
}

/** Handler for the DONE state */
StateResult StateMachine::stateDone()
{
    LOG_INFO("Current State: %s", stateToString(currentState));
    return StateResult::SUCCESS;
}

/** Returns the appropriate state handler function based on the current state */
StateMachine::StateHandler StateMachine::getStateFunction(State state)
{
    return stateHandlers[static_cast<int>(state)];
}

/** Executes the state machine until it reaches the DONE state */
void StateMachine::run()
{
    while (currentState != State::DONE)
    {
        StateHandler handler = getStateFunction(currentState);
        StateResult result = (this->*handler)();

        if (result == StateResult::SUCCESS)
        {
            currentState = nextState;
        }
        else
        {
            LOG_ERROR("State transition failed Error: %d", static_cast<int>(result));
            break;
        }
    }
}
