# clasm/ansi.inc — CLI output & ANSI helpers built on std
# Namespace prefix: clasm_ / CLASM_

.ifndef CLASM_ANSI_INC
.equ CLASM_ANSI_INC, 1

.include "gas-macros/elf.inc"

.include "std/syscall.inc"
.include "std/io.inc"
.include "clasm/args.inc"

# Write a NUL-terminated string in register `ptr_reg` to file descriptor `fd`
.macro clasm_write_cstr fd, ptr_reg
    movq \ptr_reg, %rdi
    clasm_strlen_body
    movq %rax, %rdx
    movq \ptr_reg, %rsi
    movq \fd, %rdi
    movq $STD_SYS_WRITE, %rax
    syscall
.endm

.gas_rodata_comdat clasm_ansi_str
.Lclasm_ok_pfx:  .asciz "\033[32m✓\033[0m "
.Lclasm_err_pfx: .asciz "\033[31m✗\033[0m "
.Lclasm_nl:      .asciz "\n"

# rdi = cstr message -> prints "✓ <msg>\n" to stdout
.gas_comdat clasm_print_ok
.globl clasm_print_ok
clasm_print_ok:
    pushq %rdi
    leaq  .Lclasm_ok_pfx(%rip), %rdi
    call  std_print
    popq  %rdi
    call  std_print
    leaq  .Lclasm_nl(%rip), %rdi
    jmp   std_print

# rdi = cstr message -> prints "✗ <msg>\n" to stderr
.gas_comdat clasm_print_err
.globl clasm_print_err
clasm_print_err:
    pushq %rdi
    leaq  .Lclasm_err_pfx(%rip), %rdi
    call  std_eprint
    popq  %rdi
    call  std_eprint
    leaq  .Lclasm_nl(%rip), %rdi
    jmp   std_eprint

.text
.endif
