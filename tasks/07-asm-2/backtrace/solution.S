.intel_syntax noprefix
.section .note.GNU-stack

.text
.extern puts
.extern foo
.extern bar
.extern main
.global print_tb

print_tb:
    enter 0, 0
    push r12
    push r13
    push r14
    push r15
    lea rdi, [rip + print_print_tb]
    call puts
    mov r12, rbp

find_loop:
    mov r13, [r12 + 8]
    sub r14, r14 # обнуляем наилучший адрес и текущий ret
    sub r15, r15
    lea rax, [rip + main]
    cmp r13, rax
    jb goto_bar
    lea r15, [rip + print_main]
    mov r14, rax
    
goto_bar:
    lea rax, [rip + bar]
    cmp r13, rax
    jb goto_foo
    cmp rax, r14
    jb goto_foo
    lea r15, [rip + print_bar]
    mov r14, rax
    
goto_foo:
    lea rax, [rip + foo]
    cmp r13, rax
    jb put_func
    cmp rax, r14
    jb put_func
    lea r15, [rip + print_foo]
    
put_func:
    mov rdi, r15
    call puts
    lea rax, [rip + print_main]
    cmp r15, rax # в main
    je done
    mov r12, [r12] # предыдущий rbp
    jmp find_loop

done:
    pop r15
    pop r14
    pop r13
    pop r12
    leave
    ret

print_print_tb:
    .asciz "print_tb"
print_main:
    .asciz "main"
print_foo:
    .asciz "foo"
print_bar:
    .asciz "bar"
