#include "syscalls.hpp"

#include <sys/syscall.h>
#include <unistd.h>

int Pipe2(int* pipes, int flags) {
    long res;
    asm volatile(
        "mov rax, %[func] \n\t"
        "mov rdi, %[pipes] \n\t"
        "mov rsi, %[flags] \n\t"
        "syscall \n\t"
        "mov %[res], rax \n\t"
        : [res] "=r"(res)
        : [func] "i"(SYS_pipe2), [pipes] "r"(pipes), [flags] "r"((long)flags)
        : "rax", "rdi", "rsi", "r11", "memory");
    return res;
}

int Open(const char* filename, int flags, mode_t mode) {
    long res;
    asm volatile("mov rax, %[func] \n\t"
                 "mov rdi, %[filename] \n\t"
                 "mov rsi, %[flags] \n\t"
                 "mov rdx, %[mode] \n\t"
                 "syscall \n\t"
                 "mov %[res], rax \n\t"
                 : [res] "=r"(res)
                 : [func] "i"(SYS_open), [filename] "r"(filename),
                   [flags] "r"((long)flags), [mode] "r"((long)mode)
                 : "rax", "rdi", "rsi", "rdx", "r11", "memory");
    return res;
}

int Close(int fd) {
    long res;
    asm volatile("\n\t"
                 "mov rax, %[func] \n\t"
                 "mov rdi, %[fd] \n\t"
                 "syscall \n\t"
                 "mov %[res], rax \n\t"
                 : [res] "=r"(res)
                 : [func] "i"(SYS_close), [fd] "r"((long)fd)
                 : "rax", "r11", "memory");
    return res;
}

ssize_t Write(int fd, const char* buf, size_t count) {
    ssize_t res;
    asm volatile("mov rax, %[func] \n\t"
                 "mov rdi, %[fd] \n\t"
                 "mov rsi, %[buf] \n\t"
                 "mov rdx, %[count] \n\t"
                 "syscall \n\t"
                 "mov %[res], rax \n\t"
                 : [res] "=r"(res)
                 : [func] "i"(SYS_write), [fd] "r"((long)fd), [buf] "r"(buf),
                   [count] "r"(count)
                 : "rax", "rdi", "rsi", "rdx", "r11", "memory");
    return res;
}

ssize_t Read(int fd, char* buf, size_t count) {
    ssize_t res;
    asm volatile("mov rax, %[func] \n\t"
                 "mov rdi, %[fd] \n\t"
                 "mov rsi, %[buf] \n\t"
                 "mov rdx, %[count] \n\t"
                 "syscall \n\t"
                 "mov %[res], rax \n\t"
                 : [res] "=r"(res)
                 : [func] "i"(SYS_read), [fd] "r"((long)fd), [buf] "r"(buf),
                   [count] "r"((long)count)
                 : "rax", "rdi", "rsi", "rdx", "r11", "memory");
    return res;
}

void* MMap(void* mem, size_t len, int prot, int flags, int fd, off_t offset) {
    void* res;
    register int r10 asm("r10") = flags;
    register int r8 asm("r8") = fd;
    register off_t r9 asm("r9") = offset;
    asm volatile("mov rax, %[func] \n\t"
                 "mov rdi, %[mem] \n\t"
                 "mov rsi, %[len] \n\t"
                 "mov rdx, %[prot] \n\t"
                 "syscall \n\t"
                 "mov %[res], rax \n\t"
                 : [res] "=r"(res)
                 : [func] "i"(SYS_mmap), [mem] "r"(mem), [len] "r"((long)len),
                   [prot] "r"((long)prot), "r"(r10), "r"(r8), "r"(r9)
                 : "rax", "rdi", "rsi", "rdx", "r11", "memory");
    return res;
}

int MUnMap(void* addr, size_t len) {
    long res;
    asm volatile(
        "mov rax, %[func] \n\t"
        "mov rdi, %[addr] \n\t"
        "mov rsi, %[len] \n\t"
        "syscall \n\t"
        "mov %[res], rax \n\t"
        : [res] "=r"(res)
        : [func] "i"(SYS_munmap), [addr] "r"(addr), [len] "r"((long)len)
        : "rax", "rdi", "rsi", "r11", "memory");
    return res;
}
