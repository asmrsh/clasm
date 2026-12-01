# clasm/args.inc — General-purpose x86_64 Linux GAS CLI argument & env parsing framework
# Namespace prefix: clasm_ / CLASM_

.ifndef CLASM_ARGS_INC
.equ CLASM_ARGS_INC, 1

.equ CLASM_FLAG_CHAR, 0x2d

# Load argc -> %rdi, argv -> %rsi, envp -> %rdx at Linux _start entry
.macro clasm_parse_argc_argv
    movq (%rsp), %rdi
    leaq 8(%rsp), %rsi
    leaq 16(%rsp,%rdi,8), %rdx
.endm

# SysV AMD64 body: rdi = const char *s -> rax = length (excluding NUL)
.macro clasm_strlen_body
    xorq %rax, %rax
1:
    cmpb $0, (%rdi,%rax,1)
    je   2f
    incq %rax
    jmp  1b
2:
.endm

# SysV AMD64 body: rdi = const char *a, rsi = const char *b -> rax = 1 if equal else 0
.macro clasm_streq_body
1:
    movzbl (%rdi), %eax
    movzbl (%rsi), %ecx
    cmpl   %ecx, %eax
    jne    2f
    testl  %eax, %eax
    jz     3f
    incq   %rdi
    incq   %rsi
    jmp    1b
2:
    xorl   %eax, %eax
    jmp    4f
3:
    movl   $1, %eax
4:
.endm

# SysV AMD64 body: rdi = const char *s, rsi = const char *prefix -> rax = 1 if starts with prefix else 0
.macro clasm_starts_with_body
1:
    movzbl (%rsi), %ecx
    testl  %ecx, %ecx
    jz     3f
    movzbl (%rdi), %eax
    cmpl   %ecx, %eax
    jne    2f
    incq   %rdi
    incq   %rsi
    jmp    1b
2:
    xorl   %eax, %eax
    jmp    4f
3:
    movl   $1, %eax
4:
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

# Callable COMDAT functions
.section .text.clasm_streq,"axG",@progbits,clasm_streq,comdat
.globl clasm_streq
clasm_streq:
    clasm_streq_body
    ret

.section .text.clasm_starts_with,"axG",@progbits,clasm_starts_with,comdat
.globl clasm_starts_with
clasm_starts_with:
    clasm_starts_with_body
    ret

.section .text.clasm_is_flag,"axG",@progbits,clasm_is_flag,comdat
.globl clasm_is_flag
clasm_is_flag:
    clasm_is_flag_body
    ret

# rdi = char **envp, rsi = "KEY=" -> rax = pointer to value or 0
.section .text.clasm_getenv,"axG",@progbits,clasm_getenv,comdat
.globl clasm_getenv
clasm_getenv:
    pushq %r12
    pushq %r13
    pushq %r14
    movq  %rdi, %r12
    movq  %rsi, %r13
    movq  %rsi, %rdi
    clasm_strlen_body
    movq  %rax, %r14
1:
    movq  (%r12), %rdi
    testq %rdi, %rdi
    jz    2f
    movq  %r13, %rsi
    call  clasm_starts_with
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
    popq  %r14
    popq  %r13
    popq  %r12
    ret

# rdi = argc, rsi = argv, rdx = flag_cstr -> rax = 1 if present else 0
.section .text.clasm_has_flag,"axG",@progbits,clasm_has_flag,comdat
.globl clasm_has_flag
clasm_has_flag:
    pushq %r12
    pushq %r13
    pushq %r14
    pushq %r15
    movq  %rdi, %r12
    movq  %rsi, %r13
    movq  %rdx, %r14
    movq  $1, %r15
1:
    cmpq  %r12, %r15
    jge   2f
    movq  (%r13,%r15,8), %rdi
    movq  %r14, %rsi
    call  clasm_streq
    testl %eax, %eax
    jnz   3f
    incq  %r15
    jmp   1b
2:
    xorl  %eax, %eax
    jmp   4f
3:
    movl  $1, %eax
4:
    popq  %r15
    popq  %r14
    popq  %r13
    popq  %r12
    ret

# rdi = argc, rsi = argv, rdx = opt_cstr (e.g. "--assembler") -> rax = next arg ptr or 0
.section .text.clasm_get_opt,"axG",@progbits,clasm_get_opt,comdat
.globl clasm_get_opt
clasm_get_opt:
    pushq %r12
    pushq %r13
    pushq %r14
    pushq %r15
    movq  %rdi, %r12
    movq  %rsi, %r13
    movq  %rdx, %r14
    movq  $1, %r15
1:
    leaq  1(%r15), %rax
    cmpq  %r12, %rax
    jge   2f
    movq  (%r13,%r15,8), %rdi
    movq  %r14, %rsi
    call  clasm_streq
    testl %eax, %eax
    jnz   3f
    incq  %r15
    jmp   1b
2:
    xorq  %rax, %rax
    jmp   4f
3:
    movq  8(%r13,%r15,8), %rax
4:
    popq  %r15
    popq  %r14
    popq  %r13
    popq  %r12
    ret

.text
.endif
