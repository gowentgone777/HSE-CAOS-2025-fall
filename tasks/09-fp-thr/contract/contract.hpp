#pragma once

#include <condition_variable>
#include <mutex>
#include <optional>
#include <utility>

template <class T>
struct Future;

template <class T>
struct Contract {
    std::mutex mu;
    bool closed = false;
    std::condition_variable cv_;
    std::optional<T> val;
};

template <class T>
struct Promise {
    template <class U>
    friend std::pair<Future<U>, Promise<U>> CreateContract();

    Promise(std::shared_ptr<Contract<T>> st) : st_(std::move(st)) {
    }

    Promise(const Promise&) = delete;
    Promise& operator=(const Promise&) = delete;

    Promise(Promise&&) = default;
    Promise& operator=(Promise&&) = default;

    void Set(T value) && {
        std::unique_lock<std::mutex> lock(st_->mu);
        st_->val = std::move(value);
        st_->closed = true;
        st_->cv_.notify_one();
    }

  private:
    std::shared_ptr<Contract<T>> st_{};
};

template <class T>
struct Future {
    template <class U>
    friend std::pair<Future<U>, Promise<U>> CreateContract();

    Future(std::shared_ptr<Contract<T>> st) : st_(std::move(st)) {
    }

    Future(const Future&) = delete;
    Future& operator=(const Future&) = delete;

    Future(Future&&) = default;
    Future& operator=(Future&&) = default;

    T Get() && {
        std::unique_lock<std::mutex> lock(st_->mu);
        st_->cv_.wait(lock, [this] {
            return st_->closed;
        });
        return std::move(st_->val.value());
    }

  private:
    std::shared_ptr<Contract<T>> st_{};
};

template <class T>
std::pair<Future<T>, Promise<T>> CreateContract() {
    auto contract = std::make_shared<Contract<T>>();
    return {Future<T>(contract), Promise<T>(contract)};
}
