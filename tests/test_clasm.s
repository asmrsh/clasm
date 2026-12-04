.include "clasm/ansi.inc"

.section .rodata
message: .asciz "clasm output\n"
.equ message_len, . - message - 1
option: .asciz "--option"
dangling: .asciz "--dangling"
positional: .asciz "input"
short_help: .asciz "-h"
long_help: .asciz "--help"
short_version: .asciz "-V"
long_version: .asciz "--version"
short_other: .asciz "-"
long_other: .asciz "--"
.balign 8
argv: .quad message, option, message, dangling

.text
.macro check_route expected, argument
    leaq \argument(%rip), %rdi
    call .Lroute
    cmpl $\expected, %eax
    jne .Lfail
.endm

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

    .irp route, "1, short_help", "1, long_help", "2, short_version", "2, long_version", "3, positional", "4, short_other", "5, long_other"
        check_route \route
    .endr
    std_exit $0
.Lfail:
    std_exit $1

.Lroute:
    clasm_help_version_prefix %rdi, .Lhelp, .Lversion, .Lpositional, .Lshort, .Llong
.Lhelp:
    movl $1, %eax
    ret
.Lversion:
    movl $2, %eax
    ret
.Lpositional:
    movl $3, %eax
    ret
.Lshort:
    movl $4, %eax
    ret
.Llong:
    movl $5, %eax
    ret
