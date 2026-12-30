#include <gtest/gtest.h>
#include "etch_machine.h"

TEST(EtchMachine, StartsInIdle) {
    const EtchMachine machine;
    EXPECT_EQ(machine.state(), State::Idle);
}

TEST(EtchMachine, ValidEventUpdatesState) {
    EtchMachine machine;
    EXPECT_TRUE(machine.handle(Event::Start));
    EXPECT_EQ(machine.state(), State::Pumping);
}

TEST(EtchMachine, InvalidEventKeepsState) {
    EtchMachine machine;
    ASSERT_TRUE(machine.handle(Event::Start));

    EXPECT_FALSE(machine.handle(Event::ProcessDone));
    EXPECT_EQ(machine.state(), State::Pumping);
}

TEST(EtchMachine, FullCycleReturnsToIdle) {
    EtchMachine machine;
    EXPECT_TRUE(machine.handle(Event::Start));
    EXPECT_EQ(machine.state(), State::Pumping);
    EXPECT_TRUE(machine.handle(Event::PressureReady));
    EXPECT_EQ(machine.state(), State::Processing);
    EXPECT_TRUE(machine.handle(Event::ProcessDone));
    EXPECT_EQ(machine.state(), State::Idle);
}