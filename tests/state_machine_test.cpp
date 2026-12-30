#include <gtest/gtest.h>
#include "state_machine.h"

TEST(StateMachine, StartMovesIdleToPumping) {
    EXPECT_EQ(nextState(State::Idle, Event::Start), State::Pumping);
}

TEST(StateMachine, FaultAlwaysGoesToAlarm) {
    for (State s : {State::Idle, State::Pumping, State::Processing, State::Alarm}) {
        EXPECT_EQ(nextState(s, Event::Fault), State::Alarm);
    }
}