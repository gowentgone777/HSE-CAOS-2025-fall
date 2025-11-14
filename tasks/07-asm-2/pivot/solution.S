.intel_syntax noprefix
.section .note.GNU-stack

.text
.global Partition
Partition:
    push rbp
    mov rbp, rsp

    lea rcx, [rbx + rsi * 2] 
    sub rcx, 2
    # последний элеент массива в rcx int16_t 2 байта
    
    mov rdx, rbx
    # первый элемент массива

loop:
    cmp rdx, rcx
    jg done
    cmp word ptr [rdx], di
    jl inc_left_ptr

right_ptr:
    cmp rdx, rcx
    jg done
    cmp word ptr [rcx], di
    jge dec_right_ptr
    # не попали в метку
    jmp swap

swap:
    mov ax, word ptr [rdx]
    xchg ax, word ptr [rcx] # swap [rdx] [rcx]
    mov [rdx], ax

    add rdx, 2
    sub rcx, 2
    jmp loop

dec_right_ptr:
    sub rcx, 2
    jmp right_ptr

inc_left_ptr:
    add rdx, 2
    jmp loop

done:
    # mid
    sub rdx, rbx
    shr rdx, 1
    mov rsp, rbp
    pop rbp
    ret