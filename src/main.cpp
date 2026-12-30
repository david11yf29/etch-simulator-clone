#include <iostream>
#include <optional>
#include <string>
#include "etch_machine.h"

int main() {
    EtchMachine machine; // State::Idle;

    std::cout << "Commands: start, reset, quit\n";

    std::string line;
    while (std::getline(std::cin, line)) {
        if (line == "quit") break;

        const State before = machine.state();

        if (line == "start") {
            machine.handle(Event::Start);
        }
        else if (line == "reset") {
            machine.handle(Event::Reset);
        }
        else {
            std::cout << "Unknown command: " << line << std::endl;
            continue;
        }

        const State after = machine.state();
        const bool changed = after != before;

        if (changed) {
            std::cout << toString(before) << " -> " << toString(after) << std::endl;
        }
        else {
            std::cout << "Rejected: " << line << " in " << toString(before) << std::endl;
        }
    }

    return 0;
}