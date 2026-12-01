# clasm/ansi.inc — CLI output & ANSI helpers built on asmr-std
# Namespace prefix: clasm_ / CLASM_

.include "asmr-std/syscall.inc"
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
