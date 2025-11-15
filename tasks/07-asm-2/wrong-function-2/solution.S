.intel_syntax noprefix
.section .note.GNU-stack

.text

.global Solve
.extern Process

Solve:
    mov     r10, rbp
    mov     r11, [rsp]
    mov     rax, qword ptr [rsp + 8]
    mov     qword ptr [rsp], rax
    lea     rbp, [rip + shift_back]
    jmp     Process


shift_back:
    mov     [rsp], r11
    mov     rbp, r10

    ret
