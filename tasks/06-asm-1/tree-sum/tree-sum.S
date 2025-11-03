.intel_syntax noprefix
.section .note.GNU-stack

.section .text

.global TreeSum

TreeSum:
    test rdi, rdi
    jz nul
    
    push rbp
    push rbx
    mov rbx, rdi
    mov rbp, [rbx]
    
    mov rdi, [rbx + 8]
    call TreeSum
    add rbp, rax
    mov rdi, [rbx + 16]
    call TreeSum
    add rbp, rax
    mov rax, rbp
    
    pop rbx
    pop rbp
    ret

nul:
    sub rax,rax
    ret