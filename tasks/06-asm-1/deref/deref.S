.intel_syntax noprefix
.section .note.GNU-stack

.section .text

.global Deref

Deref:
    mov rax, rdi
for_:
    test rsi, rsi
    jz finish
    
    mov rax, [rax]
    dec rsi
    jmp for_
    
finish:
    ret