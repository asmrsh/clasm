# clasm/args.inc — General-purpose x86_64 Linux GAS CLI argument & env parsing framework
# Namespace prefix: clasm_ / CLASM_

.ifndef CLASM_ARGS_INC
.equ CLASM_ARGS_INC, 1
.include "gas-macros/stack.inc"

.include "gas-macros/elf.inc"

.include "mem/mem.inc"

.equ CLASM_FLAG_CHAR, 0x2d

# Load argc -> %rdi, argv -> %rsi, envp -> %rdx at Linux _start entry
.macro clasm_parse_argc_argv
    movq (%rsp), %rdi
    leaq 8(%rsp), %rsi
    leaq 16(%rsp,%rdi,8), %rdx
.endm

# Route one C-string argument. These are prefix checks for short and long help/version forms.
# asmr-api: in: argument pointer register and five branch labels | clobber: flags | ret: branches to help, version, positional, other_short or other_long
.macro clasm_help_version_prefix arg, help, version, positional, other_short, other_long
    cmpb  $'-', 0(\arg)
    jne   \positional
    cmpb  $'h', 1(\arg)
    je    \help
    cmpb  $'V', 1(\arg)
    je    \version
    cmpb  $'-', 1(\arg)
    jne   \other_short
    cmpb  $'h', 2(\arg)
    je    \help
    cmpb  $'v', 2(\arg)
    je    \version
    jmp   \other_long
.endm

# SysV AMD64 body: rdi = const char *arg -> rax = 1 if arg starts with '-' and has len > 1 else 0
.macro clasm_is_flag_body
    xorl   %eax, %eax
    testq  %rdi, %rdi
    jz     1f
    cmpb   $CLASM_FLAG_CHAR, (%rdi)
    jne    1f
    cmpb   $0, 1(%rdi)
    je     1f
    movl   $1, %eax
1:
.endm

# Callable COMDAT functions (delegating string ops to mem)
.gas_comdat clasm_streq
.globl clasm_streq
clasm_streq: # asmr-api: in: rdi, rsi | clobber: rax, rcx, rsi, rdi | ret: rax
    jmp    mem_streq

.gas_comdat clasm_starts_with
.globl clasm_starts_with
clasm_starts_with: # asmr-api: in: rdi, rsi | clobber: rax, rcx, rsi, rdi | ret: rax
    jmp    mem_starts_with

.gas_comdat clasm_is_flag
.globl clasm_is_flag
clasm_is_flag: # asmr-api: in: rdi | clobber: rax | ret: rax
    clasm_is_flag_body
    ret

# rdi = char **envp, rsi = "KEY=" -> rax = pointer to value or 0
.gas_comdat clasm_getenv
.globl clasm_getenv
clasm_getenv:
    gas_push r12, r13, r14
    movq  %rdi, %r12
    movq  %rsi, %r13
    movq  %rsi, %rdi
    call  mem_strlen
    movq  %rax, %r14
1:
    movq  (%r12), %rdi
    testq %rdi, %rdi
    jz    2f
    movq  %r13, %rsi
    call  mem_starts_with
    testl %eax, %eax
    jnz   3f
    addq  $8, %r12
    jmp   1b
2:
    xorq  %rax, %rax
    jmp   4f
3:
    movq  (%r12), %rax
    addq  %r14, %rax
4:
    gas_pop r14, r13, r12
    ret

# Search argv with trailing value slots reserved. Jump to 1f on a match or 2f on a miss.
.macro clasm_find_argv trailing
    gas_push r12, r13, r14, r15
    subq  $8, %rsp
    movq  %rdi, %r12
    movq  %rsi, %r13
    movq  %rdx, %r14
    movq  $1, %r15
1:
    leaq  \trailing(%r15), %rax
    cmpq  %r12, %rax
    jge   2f
    movq  (%r13,%r15,8), %rdi
    movq  %r14, %rsi
    call  mem_streq
    testl %eax, %eax
    jnz   1f
    incq  %r15
    jmp   1b
.endm

# Keep the caller's result on success or return zero for a missing argument.
.macro clasm_finish_argv
    jmp   3f
2:
    xorl  %eax, %eax
3:
    addq  $8, %rsp
    gas_pop r15, r14, r13, r12
.endm

# rdi = argc, rsi = argv, rdx = flag_cstr -> rax = 1 if present else 0
.gas_comdat clasm_has_flag
.globl clasm_has_flag
clasm_has_flag:
    clasm_find_argv 0
1:
    movl  $1, %eax
    clasm_finish_argv
    ret

# rdi = argc, rsi = argv, rdx = opt_cstr (e.g. "--assembler") -> rax = next arg ptr or 0
.gas_comdat clasm_get_opt
.globl clasm_get_opt
clasm_get_opt:
    clasm_find_argv 1
1:
    movq  8(%r13,%r15,8), %rax
    clasm_finish_argv
    ret

.purgem clasm_find_argv
.purgem clasm_finish_argv
.text
.endif
