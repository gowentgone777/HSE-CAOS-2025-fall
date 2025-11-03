.intel_syntax noprefix
.section .note.GNU-stack

.section .text

.global ArgSumShort
ArgSumShort:
    push r12
    mov rax, rdi
    add rax, [rsi]
    mov r12, [rdx]
    mov r12, [r12]
    add rax, r12
    pop r12
    ret



.global ArgSumLong

ArgSumLong:
    push r12
    mov rax, r9
    mov r10, [rsp+16]
    add rax, [r10]
    mov r12, [rsp+24]
    mov r12, [r12]
    add rax, [r12]
    pop r12
    ret