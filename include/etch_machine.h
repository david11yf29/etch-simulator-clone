#pragma once
#include "state_machine.h"

constexpr double kMaxPressureMTorr = 50.0;

class EtchMachine {
public:
    bool handleEvent(Event e);
    bool faultIfOverLimit(double mTorr);
    State state() const;

private:
    State state_ = State::Idle;
};