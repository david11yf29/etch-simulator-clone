#include <iostream>
#include "state_machine.h"

int main() {
    const auto next = nextState(State::Idle, Event::Start);

    if (next == State::Pumping) {
        std::cout << "Idle -> Pumping\n";
        return 0;
    }

    std::cout << "Rejected\n";
    return 1;
}