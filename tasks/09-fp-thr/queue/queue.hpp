#pragma once

#include <condition_variable>
#include <mutex>
#include <optional>
#include <queue>

template <class T>
struct Queue {
    void Push(T value) {
        std::lock_guard<std::mutex> lock(mu);
        q.push(std::move(value));
        cv_.notify_one();
    }

    std::optional<T> Pop() {
        std::unique_lock<std::mutex> lock(mu);
        cv_.wait(lock, [this]() {
            return !q.empty() || closed;
        });
        if (q.empty()) {
            return std::nullopt;
        }
        T v = std::move(q.front());
        q.pop();
        return v;
    }

    void Close() {
        std::lock_guard<std::mutex> lock(mu);
        closed = true;
        cv_.notify_all();
    }

  private:
    std::queue<T> q;
    bool closed = false;
    std::mutex mu;
    std::condition_variable cv_;
};
