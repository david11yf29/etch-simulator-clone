#pragma once
#include "state_machine.h"

constexpr double kMaxPressureMTorr = 50.0;

bool isPressureOverLimit(double mTorr);

class EtchMachine {
public:
    bool handleEvent(Event e);
    bool triggerFaultIfPressureOverLimit(double mTorr);
    bool reset(double mTorr);
    State currentState() const;

private:
    State state_ = State::Idle;
};