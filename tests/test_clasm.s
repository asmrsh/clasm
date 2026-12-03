.include "clasm/ansi.inc"

.section .rodata
message: .asciz "clasm output\n"
.equ message_len, . - message - 1

.text
.globl _start
_start:
    leaq message(%rip), %rax
    movq $STD_STDOUT, %rsi
    clasm_write_cstr %rsi, %rax
    cmpq $message_len, %rax
    jne .Lfail
    std_exit $0
.Lfail:
    std_exit $1
