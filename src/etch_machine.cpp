#include "etch_machine.h"

bool isPressureOverLimit(double mTorr) {
    return mTorr > kMaxPressureMTorr;
}

bool EtchMachine::handleEvent(Event e) {
    const auto next = nextState(state_, e);
    if (!next) return false; // 被拒絕：state_ 不變

    state_ = *next; // 成功：更新 state_
    return true;
}

bool EtchMachine::triggerFaultIfPressureOverLimit(double mTorr) {
    if (!isPressureOverLimit(mTorr)) return false;

    handleEvent(Event::Fault);
    return true;
}

bool EtchMachine::reset(double mTorr) {
    if (isPressureOverLimit(mTorr)) return false;
    return handleEvent(Event::Reset);
}

State EtchMachine::currentState() const {
    return state_;
}