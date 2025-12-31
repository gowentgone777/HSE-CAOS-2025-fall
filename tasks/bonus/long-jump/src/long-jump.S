.intel_syntax noprefix
.section .note.GNU-stack

.text

.global SetJump
SetJump:
    mov [rdi], rbx
    mov [rdi + 8], rbp
    mov [rdi + 16], r12
    mov [rdi + 24], r13
    mov [rdi + 32], r14
    mov [rdi + 40], r15
    mov rax, rsp
    add rax, 8
    
    mov [rdi + 48], rax

    mov rax, [rsp]
    mov [rdi + 56], rax

    xor rax, rax
    ret

.global LongJump
LongJump:
    mov rax, rsi
    mov rcx, [rdi + 56]
    
    mov rbx, [rdi]
    mov rbp, [rdi + 8]
    mov r12, [rdi + 16]
    mov r13, [rdi + 24]
    mov r14, [rdi + 32]
    mov r15, [rdi + 40]
    mov rsp, [rdi + 48]

    jmp rcx
