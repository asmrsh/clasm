.include "clasm/ansi.inc"

.section .rodata
message: .asciz "clasm output\n"
.equ message_len, . - message - 1
option: .asciz "--option"
dangling: .asciz "--dangling"
.balign 8
argv: .quad message, option, message, dangling

.text
.globl _start
_start:
    leaq message(%rip), %rax
    movq $STD_STDOUT, %rsi
    clasm_write_cstr %rsi, %rax
    cmpq $message_len, %rax
    jne .Lfail
    movl $4, %edi
    leaq argv(%rip), %rsi
    leaq option(%rip), %rdx
    call clasm_get_opt
    leaq message(%rip), %rcx
    cmpq %rcx, %rax
    jne .Lfail

    movl $4, %edi
    leaq argv(%rip), %rsi
    leaq dangling(%rip), %rdx
    call clasm_get_opt
    testq %rax, %rax
    jnz .Lfail

    movl $4, %edi
    leaq argv(%rip), %rsi
    leaq dangling(%rip), %rdx
    call clasm_has_flag
    cmpq $1, %rax
    jne .Lfail
    std_exit $0
.Lfail:
    std_exit $1
