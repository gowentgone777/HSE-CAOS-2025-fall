.intel_syntax noprefix

.section .note.GNU-stack

.text

.global AtomicStore
AtomicStore:
    xchg qword ptr [rdi], rsi
    ret

.global AtomicLoad
AtomicLoad:
    mov rax, [rdi]
    ret

.global AtomicFetchAdd
AtomicFetchAdd:
    mov rax, rsi
    lock xadd [rdi], rax
    ret

.global AtomicExchange
AtomicExchange:
    xchg rax, rsi
    xchg [rdi], rax

    ret