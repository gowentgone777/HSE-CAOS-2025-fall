.intel_syntax noprefix

.section .note.GNU-stack

.text

.global SwitchMachineContext
SwitchMachineContext:
    push rbx
    push rbp
    push r12
    push r13
    push r14
    push r15

    mov [rdi], rsp
    mov rsp, [rsi]

    pop r15
    pop r14
    pop r13
    pop r12
    pop rbp
    pop rbx

    ret

.global SetupMachineContext
SetupMachineContext:
    mov rax, rsi
    and rax, -16
    lea r8, [rip + Trampoline]

    mov qword ptr [rax - 8], 0
    mov qword ptr [rax - 16], r8
    mov qword ptr [rax - 24], rcx
    mov qword ptr [rax - 32], 0
    mov qword ptr [rax - 40], rdx
    mov qword ptr [rax - 48], 0
    mov qword ptr [rax - 56], 0
    mov qword ptr [rax - 64], 0

    lea r8, [rax - 64]
    mov [rdi], r8

    ret

Trampoline:
    mov rdi, rbx
    jmp r12
