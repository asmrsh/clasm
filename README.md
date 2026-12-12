<div align="center">

# `clasm`

<!-- readmeter:views -->
![README](https://github.com/LIghtJUNction/gh-readmeter/releases/download/portfolio-readmeters/repo-1479785662.gif)![README views (estimated)](https://img.shields.io/badge/dynamic/json?url=https%3A%2F%2Fapi.github.com%2Frepos%2FLIghtJUNction%2Fgh-readmeter%2Freleases%2Fassets%2F872180789&query=%24.download_count&label=README%20%E6%9F%A5%E7%9C%8B%E6%AC%A1%E6%95%B0%EF%BC%88%E4%BC%B0%E7%AE%97%EF%BC%89&style=flat-square&labelColor=24292f&color=087f70)
<!-- /readmeter:views -->

**Command-Line Assembly — A general-purpose CLI framework for x86_64 Assembly.**

[![Registry](https://img.shields.io/badge/asmr--index-v0.1.0-7c3aed?style=for-the-badge)](https://asmrsh.github.io/asmr-index)
[![Arch](https://img.shields.io/badge/arch-x86__64-0ea5e9?style=for-the-badge)](https://github.com/asmrsh/asmr)
[![Assembler](https://img.shields.io/badge/assembler-GAS-10b981?style=for-the-badge)](https://github.com/asmrsh/asmr)
[![License: MIT](https://img.shields.io/badge/license-MIT-f59e0b?style=for-the-badge)](LICENSE)

</div>

---

`clasm` is a lightweight, zero-overhead CLI framework for writing command-line tools in assembly — and is used by **[`asmr`](https://github.com/asmrsh/asmr)** itself!

## Included Headers

| Header | Macros / Constants | Description |
| --- | --- | --- |
| `clasm/args.inc` | `clasm_parse_argc_argv`, `clasm_is_flag_body`, `clasm_streq`, `clasm_starts_with` | `argc`/`argv` extraction, flag detection (`-f` / `--flag`), prefix & exact subcommand matching |
| `clasm/ansi.inc` | `clasm_write_cstr` | NUL-terminated string output built on `std` syscalls |

Call `clasm_help_version_prefix %rdi, .Lhelp, .Lversion, .Lpositional, .Lshort, .Llong`
to route the current argument without changing registers. It recognizes prefixes
`-h`, `-V`, `--h`, and `--v`. The other three labels handle positional arguments,
other single-dash options, and other double-dash options. The macro is an
independent sparse export in new packages built from this source.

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
    clasm_write_cstr $STD_STDOUT, %r12
    std_exit $0
```

## Documentation

[Project documentation](https://asmrsh.github.io/clasm/) is generated from the package manifest and assembly source. Run `asmr docs` to open the same reference locally.
