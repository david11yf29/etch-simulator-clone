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

TEST(StateMachine, PressureReadyMovesPumpingToProcessing) {
    EXPECT_EQ(nextState(State::Pumping, Event::PressureReady), State::Processing);
}

TEST(StateMachine, ProcessDoneMovesProcessingToIdle) {
    EXPECT_EQ(nextState(State::Processing, Event::ProcessDone), State::Idle);
}

TEST(StateMachine, ResetMovesAlarmToIdle) {
    EXPECT_EQ(nextState(State::Alarm, Event::Reset), State::Idle);
}

TEST(StateMachine, InvalidEventsAreRejected) {
    EXPECT_EQ(nextState(State::Idle, Event::ProcessDone), std::nullopt);
    EXPECT_EQ(nextState(State::Pumping, Event::Start), std::nullopt);
    EXPECT_EQ(nextState(State::Processing, Event::Reset), std::nullopt);
    EXPECT_EQ(nextState(State::Alarm, Event::Start), std::nullopt);
}

TEST(StateMachine, ToStringReturnsStateName) {
    EXPECT_EQ(toString(State::Idle), "Idle");
    EXPECT_EQ(toString(State::Pumping), "Pumping");
    EXPECT_EQ(toString(State::Processing), "Processing");
    EXPECT_EQ(toString(State::Alarm), "Alarm");
}