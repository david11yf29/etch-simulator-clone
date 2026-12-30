#include <random>
#include <iostream>
#include <string>
#include "etch_machine.h"

int main() {
    EtchMachine machine; // State::Idle;
    std::mt19937 rng{ std::random_device{}() };
    std::uniform_real_distribution<double> pressureDist{ 0.0, 60.0 };
    double pressure = 0.0;

    std::cout << "Commands: start, sense, reset, quit\n";

    std::string line;
    while (std::getline(std::cin, line)) {
        if (line == "quit") break;

        const State before = machine.currentState();

        if (line == "sense") {
            pressure = pressureDist(rng);
            std::cout << "Pressure: " << pressure << " mTorr" << std::endl;

            if (machine.triggerFaultIfPressureOverLimit(pressure)) {
                std::cout << "Over limit! " << toString(before) << " -> " << toString(machine.currentState()) << std::endl;
            }
            continue;
        }

        if (line == "start") {
            machine.handleEvent(Event::Start);
        }
        else if (line == "reset") {
            machine.reset(pressure);
        }
        else {
            std::cout << "Unknown command: " << line << std::endl;
            continue;
        }

        const State after = machine.currentState();
        const bool changed = after != before;

        if (changed) {
            std::cout << toString(before) << " -> " << toString(after) << std::endl;
        }
        else if (line == "reset" && before == State::Alarm) {
            std::cout << "Interlock: pressure still " << pressure << " mTorr, reset refused" << std::endl;
        }
        else {
            std::cout << "Rejected: " << line << " in " << toString(before) << std::endl;
        }
    }

    return 0;
}