#include <condition_variable>
#include <cstdint>
#include <iostream>
#include <mutex>
#include <optional>
#include <queue>
#include <thread>
#include <vector>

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

struct Task {
    uint32_t a;
    uint32_t n;
    uint32_t m;
    int id;
};

class SyncPool {
  public:
    SyncPool(size_t thread) {
        for (size_t i = 0; i < thread; ++i) {
            workers_.emplace_back([this] {
                Thread();
            });
        }
    }

    ~SyncPool() {
        tasks_.Close();
        for (auto& worker : workers_) {
            worker.join();
        }
    }

    void AddTask(Task task) {
        tasks_.Push(std::move(task));
    }

  private:
    uint64_t Compute(uint32_t a, uint32_t n, uint32_t m) {
        uint64_t res = static_cast<uint64_t>(a) % m;
        for (uint32_t i = 0; i < n; ++i) {
            res = (res * res) % m;
        }
        return res;
    }

    void Thread() {
        while (true) {
            std::optional<Task> task_opt = tasks_.Pop();
            if (!task_opt.has_value()) {
                return;
            }

            Task task = std::move(task_opt.value());
            uint64_t res = Compute(task.a, task.n, task.m);

            {
                std::lock_guard<std::mutex> lock(mu_);
                std::cout << "<" << task.id << "> " << res << "\n";
            }
        }
    }

    std::vector<std::thread> workers_;
    Queue<Task> tasks_;
    std::mutex mu_;
};

int main() {
    SyncPool pool(4);
    uint32_t a, n, m;
    int id = 1;

    while (std::cin >> a >> n >> m) {
        pool.AddTask({a, n, m, id++});
    }

    return 0;
}