#pragma once
#include <condition_variable>
#include <map>
#include <memory>
#include <mutex>

struct Limbo {
    void Wait(int h) {
        std::unique_lock<std::mutex> lock(mu_);
        if (height_ >= h) {
            return;
        }

        std::shared_ptr<std::condition_variable>& cv = wait_map_[h];
        if (cv == nullptr) {
            cv = std::make_shared<std::condition_variable>();
        }

        std::shared_ptr<std::condition_variable> cv_copy = cv;

        cv_copy->wait(lock, [&] {
            return height_ >= h;
        });
    }

    void Raise(int h) {
        std::unique_lock<std::mutex> lock(mu_);
        height_ = h;

        auto it = wait_map_.begin();
        for (; it != wait_map_.end();) {
            if (it->first <= h) {
                it->second->notify_all();
                it = wait_map_.erase(it);
            } else {
                ++it;
            }
        }
    }

  private:
    std::mutex mu_;
    int height_ = 0;
    std::map<int, std::shared_ptr<std::condition_variable>> wait_map_;
};