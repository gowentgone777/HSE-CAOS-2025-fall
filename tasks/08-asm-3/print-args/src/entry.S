#include <sys/syscall.h>

.intel_syntax noprefix
.section .note.GNU-stack
.text

.global _start

_start:

    mov rdi, [rsp]
    lea rsi, [rsp + 8]
    lea rdx, [rsi + rdi*8 +8]
    call main
    mov rdi, rax
    mov rax, 60
    syscall
    