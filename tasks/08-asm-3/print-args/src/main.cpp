#include <cstddef>
#include <stdio.h>
#include <sys/syscall.h>
#include <unistd.h>

ssize_t write(int fd, const char* buf, size_t count) {
    long res = 0;

    asm volatile("mov rax, %[func] \n\t"
                 "mov rdi, %[fd] \n\t"
                 "mov rsi, %[buf] \n\t"
                 "mov rdx, %[count]\n\t"
                 "syscall \n\t"
                 "mov %[res], rax \n\t"
                 : [res] "=r"(res)

                 : [func] "i"(SYS_write), [fd] "r"((long)fd), [buf] "r"(buf),
                   [count] "r"((long)count)
                 : "rax", "rdi", "rsi", "rdx", "rcx", "r11", "memory");
    return res;
}

int len(const char* buf) {
    int i = 0;
    while (buf[i]) {
        ++i;
    }
    return i;
}

int main(int argc, char** argv, char** environ) {
    for (int i = 0; i < argc; ++i) {
        write(1, argv[i], len(argv[i]));
        write(1, "\n", 1);
    }

    write(1, "\n", 1);

    for (char** env = environ; *env; ++env) {
        write(1, *env, len(*env));
        write(1, "\n", 1);
    }

    return 0;
}