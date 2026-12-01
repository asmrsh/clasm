# clasm/ansi.inc — CLI output & ANSI helpers built on asmr-std
# Namespace prefix: clasm_ / CLASM_

.ifndef CLASM_ANSI_INC
.equ CLASM_ANSI_INC, 1

.include "asmr-std/syscall.inc"
.include "asmr-std/io.inc"
.include "clasm/args.inc"

# Write a NUL-terminated string in register `ptr_reg` to file descriptor `fd`
.macro clasm_write_cstr fd, ptr_reg
    movq \ptr_reg, %rdi
    clasm_strlen_body
    movq %rax, %rdx
    movq \ptr_reg, %rsi
    movq \fd, %rdi
    movq $ASMR_STD_SYS_WRITE, %rax
    syscall
.endm

.section .rodata.clasm_ansi_str,"aG",@progbits,clasm_ansi_str,comdat
.Lclasm_ok_pfx:  .asciz "\033[32m✓\033[0m "
.Lclasm_err_pfx: .asciz "\033[31m✗\033[0m "
.Lclasm_nl:      .asciz "\n"

# rdi = cstr message -> prints "✓ <msg>\n" to stdout
.section .text.clasm_print_ok,"axG",@progbits,clasm_print_ok,comdat
.globl clasm_print_ok
clasm_print_ok:
    pushq %rdi
    leaq  .Lclasm_ok_pfx(%rip), %rdi
    call  asmr_std_print
    popq  %rdi
    call  asmr_std_print
    leaq  .Lclasm_nl(%rip), %rdi
    jmp   asmr_std_print

# rdi = cstr message -> prints "✗ <msg>\n" to stderr
.section .text.clasm_print_err,"axG",@progbits,clasm_print_err,comdat
.globl clasm_print_err
clasm_print_err:
    pushq %rdi
    leaq  .Lclasm_err_pfx(%rip), %rdi
    call  asmr_std_eprint
    popq  %rdi
    call  asmr_std_eprint
    leaq  .Lclasm_nl(%rip), %rdi
    jmp   asmr_std_eprint

.text
.endif
