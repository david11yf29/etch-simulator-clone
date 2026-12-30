#include <iostream>
#include "state_machine.h"

int main() {
    const State current = State::Idle;
    const auto next = nextState(current, Event::Start);

    if (!next) {
        std::cout << "Rejected\n";
        return 1;
    }

    std::cout << toString(current) << " -> " << toString(*next) << "\n";
    return 0;
}