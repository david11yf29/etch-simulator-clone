#include "etch_machine.h"

bool EtchMachine::handleEvent(Event e) {
    const auto next = nextState(state_, e);
    if (!next) return false; // 被拒絕：state_ 不變

    state_ = *next; // 成功：更新 state_
    return true;
}

State EtchMachine::state() const {
    return state_;
}