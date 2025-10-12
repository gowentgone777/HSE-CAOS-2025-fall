#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <unistd.h>

int main(int argc, char** argv) {
    if (argc < 4) {
        return 1;
    }

    pid_t pid = fork();

    if (pid == 0) {
        int fd1 = open(argv[2], O_RDONLY, 0666);
        dup2(fd1, STDIN_FILENO);
        close(fd1);
        int fd2 = open(argv[3], O_CREAT | O_WRONLY | O_TRUNC, 0666);
        dup2(fd2, STDOUT_FILENO);
        close(fd2);
        execlp(argv[1], argv[1], NULL);
    }
    waitpid(pid, NULL, 0);
    return 0;
}
