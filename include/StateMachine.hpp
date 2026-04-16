#ifndef STATEMACHINE_HPP
#define STATEMACHINE_HPP

#include "ILogger.hpp"


/**
 * A simple state machine implementation with 5 states: IDLE, STATE1, STATE2, STATE3, DONE.
 * Each state has a corresponding handler function that logs the current state and the next state.
 */
enum class State
{
    IDLE,
    STATE1,
    STATE2,
    STATE3,
    DONE
};

/**
 * StateResult represents the result of executing a state handler function. It can be SUCCESS, FAILURE, or INVALID.
 */
enum class StateResult
{
    SUCCESS,
    FAILURE,
    INVALID
};

/**
 * StateMachine class manages the current state and transitions between states. It uses an array of function pointers to call the 
 * appropriate handler for each state. The run() method executes the state machine until it reaches the DONE state.
 */
class StateMachine
{
private:
    State currentState{State::IDLE};
    State nextState;

public:
    StateMachine() = default;
    ~StateMachine() = default;

    void run();

    StateResult stateIdle();
    StateResult state1();
    StateResult state2();
    StateResult state3();
    StateResult stateDone();

    using StateHandler = StateResult (StateMachine::*)();

    static const StateHandler stateHandlers[];
    StateHandler getStateFunction(State state);

    const char* stateToString(State state);
};


#endif // STATEMACHINE_HPP