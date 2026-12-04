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
    call clasm_test_route
    cmpl $\expected, %eax
    jne .Lfail
.endm

.macro find_arg function, flag
    movl $4, %edi
    leaq argv(%rip), %rsi
    leaq \flag(%rip), %rdx
    call \function
.endm

.globl _start
_start:
    leaq message(%rip), %rax
    movq $STD_STDOUT, %rsi
    clasm_write_cstr %rsi, %rax
    cmpq $message_len, %rax
    jne .Lfail
    find_arg clasm_get_opt, option
    leaq message(%rip), %rcx
    cmpq %rcx, %rax
    jne .Lfail

    find_arg clasm_get_opt, dangling
    testq %rax, %rax
    jnz .Lfail

    find_arg clasm_has_flag, dangling
    cmpq $1, %rax
    jne .Lfail

    .irp route, "1, short_help", "1, long_help", "2, short_version", "2, long_version", "3, positional", "4, short_other", "5, long_other"
        check_route \route
    .endr
    std_exit $0
.Lfail:
    std_exit $1

.type clasm_test_route,@function
clasm_test_route:
    clasm_help_version_prefix %rdi, .Lhelp, .Lversion, .Lpositional, .Lshort, .Llong
.set .Lroute_value, 1
.irp route, help, version, positional, short, long
.L\route:
    movl $.Lroute_value, %eax
    ret
    .set .Lroute_value, .Lroute_value + 1
.endr
.size clasm_test_route,.-clasm_test_route
