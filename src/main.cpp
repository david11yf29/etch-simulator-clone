#include <atomic>
#include <chrono>
#include <condition_variable>
#include <iostream>
#include <mutex>
#include <random>
#include <string>
#include <thread>
#include "etch_machine.h"
#include "event_queue.h"

constexpr std::chrono::milliseconds kSensorInterval{ 500 };

int main() {
    EventQueue queue;
    std::atomic<double> latestPressure{ 0.0 };
    std::atomic<State> latestState{ State::Idle };

    std::mutex stopMutex; // 保護 stopRequested
    std::condition_variable stopCv;
    bool stopRequested = false;

    std::mutex coutMutex;
    auto print = [&coutMutex](const std::string &text) {
        std::lock_guard<std::mutex> lock(coutMutex);
        std::cout << text << std::endl;
    };

    print("Commands: start, sense, state, reset, quit");

    // 唯一能改變機台狀態的 thread
    std::thread controlThread([&] {
        EtchMachine machine;

        while (const auto event = queue.pop()) {
            const State before = machine.currentState();
            const double pressure = latestPressure;

            if (*event == Event::Reset) machine.reset(pressure);
            else machine.handleEvent(*event);

            const State after = machine.currentState();
            latestState = after;

            if (after != before) {
                print(toString(before) + " -> " + toString(after));
            }
            else if (*event == Event::Start) {
                print("Rejected: start in " + toString(before));
            }
            else if (*event == Event::Reset && before == State::Alarm) {
                print("Interlock: pressure still " + std::to_string(pressure) + " mTorr, reset refused");
            }
            else if (*event == Event::Reset) {
                print("Rejected: reset in " + toString(before));
            }
            // 感測器事件沒有改變狀態時不印，否則每 500 ms 洗版一次
        }
    });

    std::thread sensorThread([&] {
        std::mt19937 rng{ std::random_device{}() };
        std::uniform_real_distribution<double> pressureDist{ 0.0, 60.0 };

        while (true) {
            const double reading = pressureDist(rng);
            latestPressure = reading; // 先更新壓力，再送事件
            queue.push(isPressureOverLimit(reading) ? Event::Fault : Event::PressureReady);

            std::unique_lock<std::mutex> lock(stopMutex);
            // 最多等 500 ms；收到停止通知就立刻醒來
            const bool stopping = stopCv.wait_for(lock, kSensorInterval, [&] {
                return stopRequested;
            });
            if (stopping) break;
        }
    });

    std::string line;
    while (std::getline(std::cin, line)) {
        if (line == "quit") break;

        // start、reset 只送事件；sense、state 只讀取最新值
        if (line == "start") {
            queue.push(Event::Start);
        }
        else if (line == "reset") {
            queue.push(Event::Reset);
        }
        else if (line == "sense") {
            print("Pressure: " + std::to_string(latestPressure) + " mTorr");
        }
        else if (line == "state") {
            print("State: " + toString(latestState));
        }
        else {
            print("Unknown command: " + line);
        }
    }

    // 先停產生事件的人，再停處理事件的人
    {
        std::lock_guard<std::mutex> lock(stopMutex);
        stopRequested = true;
    }
    stopCv.notify_one();
    sensorThread.join();

    queue.close();
    controlThread.join();

    return 0;
}