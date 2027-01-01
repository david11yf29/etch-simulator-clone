#pragma once
#include <condition_variable>
#include <mutex>
#include <optional>
#include <queue>
#include "state_machine.h"

class EventQueue {
public:
    void push(Event e);
    std::optional<Event> pop(); // 沒資料時等待；關閉且取完後回傳 std::nullopt
    void close();

private:
    std::mutex mutex_;  // 保護 queue_ 和 closed_
    std::condition_variable cv_;
    std::queue<Event> queue_;
    bool closed_ = false;
};