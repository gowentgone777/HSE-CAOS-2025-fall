.intel_syntax noprefix
.section .note.GNU-stack

.text

.global my.args.forward
.extern process
my.args.forward:
    push rbp
    mov rbp, rsp
    mov ecx, edx // v3
    mov eax, edi // v1
    mov rdx, rsi // v2
    mov edi, ecx
    mov esi, eax

    call process
    neg eax
    pop rbp
ret