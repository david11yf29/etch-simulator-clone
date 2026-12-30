#pragma once
#include "state_machine.h"

constexpr double kMaxPressureMTorr = 50.0;

class EtchMachine {
public:
    bool handleEvent(Event e);
    bool triggerFaultIfPressureOverLimit(double mTorr);
    State currentState() const;

private:
    State state_ = State::Idle;
};