.intel_syntax noprefix
.section .note.GNU-stack
.section .text
.global IncRef
IncRef:
    test rdi, rdi
    jz done_null
    inc qword ptr [rdi + 8]
done_null:
    ret
.global DecRef
DecRef:
    test rdi, rdi
    jz done_without_push
    push rbx
loop_dec_start: 
    dec qword ptr [rdi + 8]
    jnz dec_done
    mov rbx, qword ptr [rdi]
    sub rsp, 8
    call free
    add rsp, 8
    mov rdi, rbx
    test rdi, rdi
    jz dec_done
    jmp loop_dec_start
dec_done:
    pop rbx
done_without_push:
    ret
.global Push
Push:
    push rbx
    push r12
    mov rbx, rdi
    mov r12, rsi
    mov rdi, 8*3
    call malloc
    test rax, rax
    jz fake_push
    mov qword ptr [rax], rbx
    mov qword ptr [rax + 8], 1 #ref cnt
    mov qword ptr [rax + 16], r12
    test rbx, rbx
    jz fake_push
    inc qword ptr [rbx +8]
fake_push:
    pop r12
    pop rbx
    ret