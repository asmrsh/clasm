<div align="center">

# `clasm`

**Command-Line Assembly — A general-purpose CLI framework for x86_64 Assembly.**

[![Registry](https://img.shields.io/badge/asmr--index-v0.1.0-7c3aed?style=for-the-badge)](https://lightjunction.github.io/asmr-index)
[![Arch](https://img.shields.io/badge/arch-x86__64-0ea5e9?style=for-the-badge)](https://github.com/LIghtJUNction/asmr)
[![Assembler](https://img.shields.io/badge/assembler-GAS-10b981?style=for-the-badge)](https://github.com/LIghtJUNction/asmr)
[![License: MIT](https://img.shields.io/badge/license-MIT-f59e0b?style=for-the-badge)](LICENSE)

</div>

---

`clasm` is a lightweight, zero-overhead CLI framework for writing command-line tools in assembly — and is used by **[`asmr`](https://github.com/LIghtJUNction/asmr)** itself!

## Included Headers

| Header | Macros / Constants | Description |
| --- | --- | --- |
| `clasm/args.inc` | `clasm_parse_argc_argv`, `clasm_strlen_body`, `clasm_streq_body`, `clasm_starts_with_body`, `clasm_is_flag_body` | `argc`/`argv` extraction, flag detection (`-f` / `--flag`), prefix & exact subcommand matching |
| `clasm/ansi.inc` | `clasm_write_cstr` | NUL-terminated string output built on `asmr-std` syscalls |

## Quick Start

```bash
asmr add clasm
```

```gas
.include "clasm/ansi.inc"

.section .text
.globl _start
_start:
    clasm_parse_argc_argv       # %rdi = argc, %rsi = argv
    movq (%rsi), %r12           # argv[0]
    clasm_write_cstr $ASMR_STD_STDOUT, %r12
    asmr_std_exit $0
```
