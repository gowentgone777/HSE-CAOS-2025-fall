.intel_syntax noprefix
.section .note.GNU-stack

.text
# uint64_t Indirect.Call(
#     uint64_t (*rax)(uint64_t, uint64_t),
#     uint64_t (*rbx)(),
#     uint64_t (*rcx)()
# );
.global Indirect.Call
Indirect.Call:

    push rbx
    push rcx
    push rdx
    push rsi
    push rdi
    push rbp
    push r8
    push r9
    push r10
    push r11
    push r12
    push r13
    push r14
    push r15
    
    mov r12, rax
    mov r13, rbx
    mov r14, rcx
    
    sub rsp, 8
    call r13
    add rsp, 8
    mov r15, rax


    sub rsp, 8
    call r14
    add rsp, 8
    
    mov rdi, r15
    mov rsi, rax
    
    sub rsp, 8
    call r12
    add rsp, 8 
    
    pop r15
    pop r14
    pop r13
    pop r12
    pop r11
    pop r10
    pop r9
    pop r8
    pop rbp
    pop rdi
    pop rsi
    pop rdx
    pop rcx
    pop rbx
    
    ret