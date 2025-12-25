#include <cstdlib>
#include <cstring>
#include <fcntl.h>
#include <iostream>
#include <signal.h>
#include <unistd.h>

volatile sig_atomic_t sgtrm = 0;
volatile sig_atomic_t tmp = -1;
volatile sig_atomic_t is_file = -1;

void sigterm_(int) {
    sgtrm = 1;
}

void sigrt_(int sig) {
    is_file = sig - SIGRTMIN;
}

int main(int argc, char* argv[]) {
    int num_files = argc - 1;
    int fds[42];
    int res[42];

    for (int i = 0; i < num_files; i++) {
        fds[i] = open(argv[i + 1], O_RDONLY);
        res[i] = 0;
    }

    std::cout << getpid() << std::endl;

    struct sigaction sa_term = {};
    sa_term.sa_handler = sigterm_;

    sigaction(SIGTERM, &sa_term, NULL);

    struct sigaction sig_rt = {};
    sig_rt.sa_handler = sigrt_;
    for (int i = 0; i < num_files; i++) {
        sigaction(SIGRTMIN + i, &sig_rt, NULL);
    }

    sigset_t mask, prev;
    sigemptyset(&mask);
    sigaddset(&mask, SIGTERM);
    for (int i = 0; i < num_files; i++) {
        sigaddset(&mask, SIGRTMIN + i);
    }
    sigprocmask(SIG_BLOCK, &mask, &prev);

    while (!sgtrm) {
        if (is_file != -1) {
            tmp = is_file;
            is_file = -1;
        }

        if (tmp < 0 || tmp >= num_files || fds[tmp] < 0) {
            sigsuspend(&prev);
            continue;
        }

        char buf[128];

        sigprocmask(SIG_SETMASK, &prev, NULL);
        ssize_t n = read(fds[tmp], buf, 16);
        sigprocmask(SIG_BLOCK, &mask, NULL);

        if (sgtrm) {
            break;
        }

        if (is_file != -1) {
            if (n > 0) {
                buf[n] = '\0';
                res[tmp] += atoll(buf);
            }
            continue;
        }

        if (n == 0) {
            close(fds[tmp]);
            fds[tmp] = -1;
            tmp = -1;
            continue;
        }
        //

        if (n < 0) {
            continue;
        }
        buf[n] = '\0';

        res[tmp] += atoi(buf);
    }

    for (int i = 0; i < num_files; i++) {
        if (fds[i] >= 0) {
            close(fds[i]);
        }
        std::cout << res[i] << std::endl;
    }

    return 0;
}