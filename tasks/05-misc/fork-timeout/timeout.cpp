#include <cstdlib>
#include <cstring>
#include <ctype.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string_view>
#include <sys/wait.h>
#include <unistd.h>

int main(int argc, char* argv[]) {
    if (argc < 3) {
        const char* msg = "usage: timeout duration command [args ...]\n";
        if (write(2, msg, strlen(msg)) < 0) {
            return 1;
        }
    }

    std::string_view flag = argv[1];
    for (auto& ch : flag) {
        if (!isdigit(ch)) {
            return 125;
        }
    }
    int interval = atoi(argv[1]);
    int pipefd[2];
    if (pipe(pipefd)) {
        return 100;
    }

    pid_t pid1 = fork();
    if (pid1 == 0) {
        close(pipefd[0]);
        close(pipefd[1]);
        execvp(argv[2], &argv[2]);
        exit(125);
    }

    pid_t pid2 = fork();
    if (pid2 == 0) {
        close(pipefd[0]);
        sleep(interval);
        exit(0);
    }

    close(pipefd[0]);
    close(pipefd[1]);

    int status;
    pid_t done = wait(&status);
    if (done == pid2) {
        kill(pid1, SIGTERM);
        waitpid(pid1, NULL, 0);
        return 124;
    }
    kill(pid2, SIGTERM);
    waitpid(pid2, NULL, 0);
    if (WIFEXITED(status)) {
        return WEXITSTATUS(status);
    }
    return 125;
}