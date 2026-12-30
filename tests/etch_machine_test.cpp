#include <gtest/gtest.h>
#include "etch_machine.h"

TEST(EtchMachine, StartsInIdle) {
    const EtchMachine machine;
    EXPECT_EQ(machine.currentState(), State::Idle);
}

TEST(EtchMachine, ValidEventUpdatesState) {
    EtchMachine machine;
    EXPECT_TRUE(machine.handleEvent(Event::Start));
    EXPECT_EQ(machine.currentState(), State::Pumping);
}

TEST(EtchMachine, InvalidEventKeepsState) {
    EtchMachine machine;
    ASSERT_TRUE(machine.handleEvent(Event::Start));

    EXPECT_FALSE(machine.handleEvent(Event::ProcessDone));
    EXPECT_EQ(machine.currentState(), State::Pumping);
}

TEST(EtchMachine, FullCycleReturnsToIdle) {
    EtchMachine machine;
    EXPECT_TRUE(machine.handleEvent(Event::Start));
    EXPECT_EQ(machine.currentState(), State::Pumping);
    EXPECT_TRUE(machine.handleEvent(Event::PressureReady));
    EXPECT_EQ(machine.currentState(), State::Processing);
    EXPECT_TRUE(machine.handleEvent(Event::ProcessDone));
    EXPECT_EQ(machine.currentState(), State::Idle);
}

TEST(EtchMachine, NormalPressureKeepsState) {
    EtchMachine machine;
    ASSERT_TRUE(machine.handleEvent(Event::Start));

    EXPECT_FALSE(machine.triggerFaultIfPressureOverLimit(30.0));
    EXPECT_EQ(machine.currentState(), State::Pumping);
}

TEST(EtchMachine, ExactLimitIsStillOk) {
    EtchMachine machine;
    ASSERT_TRUE(machine.handleEvent(Event::Start));

    EXPECT_FALSE(machine.triggerFaultIfPressureOverLimit(50.0));
    EXPECT_EQ(machine.currentState(), State::Pumping);
}

TEST(EtchMachine, OverLimitGoesToAlarm) {
    EtchMachine machine;
    ASSERT_TRUE(machine.handleEvent(Event::Start));

    EXPECT_TRUE(machine.triggerFaultIfPressureOverLimit(50.1));
    EXPECT_EQ(machine.currentState(), State::Alarm);
}

TEST(EtchMachine, PressureOverLimitBoundary) {
    EXPECT_FALSE(isPressureOverLimit(50.0));
    EXPECT_TRUE(isPressureOverLimit(50.1));
}

TEST(EtchMachine, ResetAllowedWhenPressureNormal) {
    EtchMachine machine;
    ASSERT_TRUE(machine.handleEvent(Event::Fault));

    EXPECT_TRUE(machine.reset(30.0));
    EXPECT_EQ(machine.currentState(), State::Idle);
}

TEST(EtchMachine, ResetRefusedWhenPressureTooHigh) {
    EtchMachine machine;
    ASSERT_TRUE(machine.handleEvent(Event::Fault));

    EXPECT_FALSE(machine.reset(50.1));
    EXPECT_EQ(machine.currentState(), State::Alarm);
}