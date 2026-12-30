#include <gtest/gtest.h>
#include "etch_machine.h"

TEST(EtchMachine, StartsInIdle) {
    const EtchMachine machine;
    EXPECT_EQ(machine.state(), State::Idle);
}

TEST(EtchMachine, ValidEventUpdatesState) {
    EtchMachine machine;
    EXPECT_TRUE(machine.handleEvent(Event::Start));
    EXPECT_EQ(machine.state(), State::Pumping);
}

TEST(EtchMachine, InvalidEventKeepsState) {
    EtchMachine machine;
    ASSERT_TRUE(machine.handleEvent(Event::Start));

    EXPECT_FALSE(machine.handleEvent(Event::ProcessDone));
    EXPECT_EQ(machine.state(), State::Pumping);
}

TEST(EtchMachine, FullCycleReturnsToIdle) {
    EtchMachine machine;
    EXPECT_TRUE(machine.handleEvent(Event::Start));
    EXPECT_EQ(machine.state(), State::Pumping);
    EXPECT_TRUE(machine.handleEvent(Event::PressureReady));
    EXPECT_EQ(machine.state(), State::Processing);
    EXPECT_TRUE(machine.handleEvent(Event::ProcessDone));
    EXPECT_EQ(machine.state(), State::Idle);
}

TEST(EtchMachine, NormalPressureKeepsState) {
    EtchMachine machine;
    ASSERT_TRUE(machine.handleEvent(Event::Start));

    EXPECT_FALSE(machine.faultIfOverLimit(30.0));
    EXPECT_EQ(machine.state(), State::Pumping);
}

TEST(EtchMachine, ExactLimitIsStillOk) {
    EtchMachine machine;
    ASSERT_TRUE(machine.handleEvent(Event::Start));

    EXPECT_FALSE(machine.faultIfOverLimit(50.0));
    EXPECT_EQ(machine.state(), State::Pumping);
}

TEST(EtchMachine, OverLimitGoesToAlarm) {
    EtchMachine machine;
    ASSERT_TRUE(machine.handleEvent(Event::Start));

    EXPECT_TRUE(machine.faultIfOverLimit(50.1));
    EXPECT_EQ(machine.state(), State::Alarm);
}