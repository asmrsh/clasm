# clasm/args.inc — General-purpose x86_64 Linux GAS CLI argument parsing framework
# Namespace prefix: clasm_ / CLASM_

.equ CLASM_FLAG_CHAR, 0x2d

# Load argc -> %rdi, argv -> %rsi at Linux _start entry
.macro clasm_parse_argc_argv
    movq (%rsp), %rdi
    leaq 8(%rsp), %rsi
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
