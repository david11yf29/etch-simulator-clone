#include <atomic>
#include <chrono>
#include <iostream>
#include <mutex>
#include <random>
#include <string>
#include <thread>
#include "etch_machine.h"

constexpr std::chrono::milliseconds kSensorInterval{ 500 };

int main() {
    std::mutex machineMutex; // 保護 machine、latestPressure 和 std::cout
    EtchMachine machine; // State::Idle;
    double latestPressure = 0.0;
    std::atomic<bool> stopRequested{ false };

    std::cout << "Commands: start, sense, state, reset, quit\n";

    std::thread sensorThread([&] {
        std::mt19937 rng{ std::random_device{}() };
        std::uniform_real_distribution<double> pressureDist{ 0.0, 60.0 };

        while (!stopRequested) {
            const double reading = pressureDist(rng);
            {
                std::lock_guard<std::mutex> lock(machineMutex);
                latestPressure = reading;

                const State before = machine.currentState();
                machine.triggerFaultIfPressureOverLimit(reading);
                const State after = machine.currentState();

                if (after != before) {
                    std::cout << "Over limit! " << reading << " mTorr, " << toString(before) << " -> " << toString(after) << std::endl;
                }
            } // 先解鎖再 sleep
            std::this_thread::sleep_for(kSensorInterval);
        }
    });

    std::string line;
    while (std::getline(std::cin, line)) {
        if (line == "quit") break;

        std::lock_guard<std::mutex> lock(machineMutex);
        const State before = machine.currentState();

        if (line == "sense") {
            std::cout << "Pressure: " << latestPressure << " mTorr" << std::endl;
            continue;
        }

        if (line == "state") {
            std::cout << "State: " << toString(before) << std::endl;
            continue;
        }

        if (line == "start") {
            machine.handleEvent(Event::Start);
        }
        else if (line == "reset") {
            machine.reset(latestPressure);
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
            std::cout << "Interlock: pressure still " << latestPressure << " mTorr, reset refused" << std::endl;
        }
        else {
            std::cout << "Rejected: " << line << " in " << toString(before) << std::endl;
        }
    }

    stopRequested = true;
    sensorThread.join();
    return 0;
}