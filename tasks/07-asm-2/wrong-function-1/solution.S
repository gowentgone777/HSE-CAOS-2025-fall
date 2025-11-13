.intel_syntax noprefix
.section .note.GNU-stack
.text
.extern Process
.extern printf
.global Solve

Solve:
    push rbp
    mov rbp, rsp

    sub rsp, 16
    lea rax, [rip + done]
    push rax

    push rbp
    mov rbp, rsp
    jmp Process


done:
    mov rsi, rax
    add rsp, 16
    lea rdi, [rip + fmt]

    xor rax, rax
    call printf

    xor rax, rax
    leave
    ret


fmt:
    .asciz "%ld\n"

