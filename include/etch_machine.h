#pragma once
#include "state_machine.h"

constexpr double kMaxPressureMTorr = 50.0;

class EtchMachine {
public:
    bool handleEvent(Event e);
    State state() const;

private:
    State state_ = State::Idle;
};