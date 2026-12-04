# clasm/ansi.inc — CLI output & ANSI helpers built on std
# Namespace prefix: clasm_ / CLASM_

.ifndef CLASM_ANSI_INC
.equ CLASM_ANSI_INC, 1

.include "gas-macros/elf.inc"

.include "std/syscall.inc"
.include "std/io.inc"
.include "clasm/args.inc"

# Write a NUL-terminated string in a register other than %rsp to fd.
# mem_strlen preserves %rsi (the string) and %rdx (the descriptor).
.macro clasm_write_cstr fd, ptr_reg
    pushq \fd
    movq \ptr_reg, %rsi
    movq %rsi, %rdi
    popq %rdx
    call mem_strlen
    movq %rdx, %rdi
    movq %rax, %rdx
    movq $STD_SYS_WRITE, %rax
    syscall
.endm

# Keep three writes and return the result of writing the trailing newline.
.macro clasm_print_line fd, text
    movq  %rdi, %r12
    movl  $\fd, %edi
    leaq  \text(%rip), %rsi
    movl  $(\text\()_end - \text), %edx
    call  std_write_all
    movq  %r12, %rdi
    call  mem_strlen
    movq  %rax, %rdx
    movq  %r12, %rsi
    movl  $\fd, %edi
    call  std_write_all
    movl  $\fd, %edi
    leaq  \text\()_end(%rip), %rsi
    movl  $1, %edx
.endm

.section .rodata.clasm_print_ok,"aG",@progbits,clasm_print_ok,comdat
.Lclasm_ok:     .ascii "\033[32m✓\033[0m "
.Lclasm_ok_end: .ascii "\n"

# rdi = cstr message -> prints "✓ <msg>\n" to stdout
.gas_comdat clasm_print_ok
.globl clasm_print_ok
clasm_print_ok:
    pushq %r12
    clasm_print_line STD_STDOUT, .Lclasm_ok
    popq  %r12
    jmp   std_write_all

.section .rodata.clasm_print_err,"aG",@progbits,clasm_print_err,comdat
.Lclasm_err:     .ascii "\033[31m✗\033[0m "
.Lclasm_err_end: .ascii "\n"

# rdi = cstr message -> prints "✗ <msg>\n" to stderr
.gas_comdat clasm_print_err
.globl clasm_print_err
clasm_print_err:
    pushq %r12
    clasm_print_line STD_STDERR, .Lclasm_err
    popq  %r12
    jmp   std_write_all

.purgem clasm_print_line
.text
.endif
