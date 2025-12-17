#include "implication.hpp"

#include <thread>

struct Case {
    bool first_true;
    bool second_false;
};

const int threadcnt = 4;

bool Implication(const std::vector<bool>& input) {

    const int block = (input.size() + threadcnt) / threadcnt;

    if (input.size() <=
        static_cast<size_t>(block)) {  // чтобы прошел бенч на малых данных
        bool res = true;
        for (size_t i = 0; i < input.size(); ++i) {
            res = (!res || input[i]);
        }
        return res;
    }

    std::vector<std::thread> threads;

    std::vector<Case> pairs(threadcnt);

    for (int t = 0; t < threadcnt; ++t) {
        threads.emplace_back([&, t]() {
            size_t start = t * block;
            size_t end = std::min(start + block, input.size());

            bool first = true;
            bool second = false;

            for (size_t i = start; i < end; ++i) {
                first = (!first || input[i]);
                second = (!second || input[i]);
            }

            pairs[t] = {second, first};
        });
    }

    for (auto& thread : threads) {
        thread.join();
    }

    bool res = true;
    for (int t = 0; t < threadcnt; ++t) {
        if (static_cast<size_t>(t * block) >= input.size()) {
            break;
        }
        if (res == true) {
            res = pairs[t].second_false;
            continue;
        }

        res = pairs[t].first_true;
    }

    return res;
}
