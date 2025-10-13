#pragma once
#include <algorithm>
#include <cstdint>
#include <sys/wait.h>
#include <unistd.h>
#include <vector>
#define ls 8

template <class F>
uint64_t SeqPrefReduce(uint64_t from, uint64_t to, F&& f) {
    if (from >= to) {
        return 0;
    }
    uint64_t slice = from;
    for (uint64_t i = from + 1; i < to; ++i) {
        slice = f(slice, i);
    }
    return slice;
}

inline void WaitPids(std::vector<pid_t> pids) {
    for (size_t i = 0; i < pids.size(); i++) {
        waitpid(pids[i], NULL, 0);
    }
}

template <class F>
uint64_t SeqSimpleReduce(uint64_t from, uint64_t to, uint64_t init, F&& f) {
    if (from >= to) {
        return init;
    }
    uint64_t slice = init;
    for (uint64_t i = from + 1; i < to; ++i) {
        slice = f(slice, i);
    }
    return slice;
}

template <class F>
uint64_t Reduce(uint64_t from, uint64_t to, uint64_t init, F&& f,
                size_t max_parallelism) {

    std::vector<int> fd;
    std::vector<pid_t> pids;
    std::vector<std::pair<uint64_t, uint64_t>> prefs;
    uint64_t n = to - from;
    if (max_parallelism <= 1 || n < 100000) {

        return SeqSimpleReduce(from, to, init, f);
    }

    size_t parts = std::min<uint64_t>(max_parallelism, n);

    uint64_t cur = from;

    for (size_t i = 0; i < parts; ++i) {
        if (i < n % parts) {
            prefs.emplace_back(cur, cur + n / parts + 1);
            cur += n / parts + 1;
        } else {
            prefs.emplace_back(cur, cur + n / parts);
            cur += n / parts;
        }
    }

    for (auto [l, r] : prefs) {
        int pipefd[2];
        if (pipe(pipefd) == -1) {
            return SeqSimpleReduce(from, to, init, f);
        }

        pid_t pid = fork();
        if (pid == 0) {
            close(pipefd[0]);
            uint64_t part = SeqPrefReduce(l, r, f);

            ssize_t wret = write(pipefd[1], &part, ls);
            if (wret < 0) {
                return 1;
            }

            close(pipefd[1]);
            exit(0);
        }
        close(pipefd[1]);
        fd.push_back(pipefd[0]);
        pids.push_back(pid);
    }
    WaitPids(pids);
    std::vector<uint64_t> partials;
    for (size_t i = 0; i < fd.size(); i++) {
        uint64_t val = 0;
        if (read(fd[i], &val, sizeof(val)) == ls) {
            partials.push_back(val);
        }
        close(fd[i]);
    }

    uint64_t res = init;
    for (size_t i = 0; i < partials.size(); i++) {
        res = f(res, partials[i]);
    }
    return res;
}