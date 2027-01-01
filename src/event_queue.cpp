#include "event_queue.h"

void EventQueue::push(Event e) {
    {
        std::lock_guard<std::mutex> lock(mutex_);
        if (closed_) return;
        queue_.push(e);
    } // 先解鎖再通知
    cv_.notify_one();
}

std::optional<Event> EventQueue::pop() {
    std::unique_lock<std::mutex> lock(mutex_);

    while (queue_.empty() && !closed_) {
        cv_.wait(lock); // 解鎖並休眠；被叫醒後重新上鎖
    }

    if (queue_.empty()) return std::nullopt;

    const Event e = queue_.front();
    queue_.pop();
    return e;
}

void EventQueue::close() {
    {
        std::lock_guard<std::mutex> lock(mutex_);
        closed_ = true;
    }
    cv_.notify_all();
}