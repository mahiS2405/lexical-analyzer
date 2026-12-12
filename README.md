# Lexical Analyzer in C

A console-based **Lexical Analyzer** written in C (`-std=c11`) that scans a `.c` source file character by character, groups characters into **tokens**, prints an aligned token table, and catches common lexical errors with exact line numbers.

![Visual Tokenization Walkthrough](assets/tokenization-walkthrough.png)

---

## Why This Project Exists

In compiler design, **lexical analysis** is the first phase of compilation: turning raw source characters (`int count = 10;`) into meaningful classified units (`KEYWORD`, `IDENTIFIER`, `OPERATOR`, `INTEGER_CONSTANT`, `SPECIAL_SYMBOL`) while stripping comments/whitespace and flagging invalid input early.

This project implements that scanner cleanly from scratch using standard C file I/O (`fgetc` / `ungetc`) with buffer-bounds guards (`MAX_LEXEME = 100`, `MAX_TOKENS = 1000`).

---

## How It Works (Architecture)

![Lexical Analyzer Architecture and Scanner Pipeline](assets/architecture-pipeline.png)

### Processing Flow

1. **CLI & Input Validation (`main.c`):** Verifies `argc == 2`, checks that the filename ends with `.c` via `strrchr()`, opens the file with `fopen()`, and calls `analyze_file(fp)`.
2. **Sequential Character Scan (`analyze_file()` in `lexar.c`):** Reads characters sequentially with `fgetc()`, increments `line_number` on every `\n`, and uses 1-character lookahead (`ungetc()`) when a token boundary is reached.
3. **Token Dispatch & Error Reporting:** Matches identifiers/keywords, numeric constants, string/character literals, single/multi-line comments, 1- and 2-character operators, special symbols, and `#` preprocessor directives.
4. **Storage & Display (`add_token()` / `print_token()`):** Any `Lexical Error at line N: ...` message prints as encountered, and all stored `Token` entries (`tokens[1000]`) print in an aligned `LEXEME` / `TOKEN TYPE` table once scanning finishes.

---

## Supported Token Categories (`TokenType`)

Defined in [`lexar.h`](lexar.h) and classified in [`lexar.c`](lexar.c):

| Token Type | What Matches It | Examples |
| --- | --- | --- |
| `KEYWORD` | Any of the 32 ANSI C (C89) keywords checked in `is_keyword()` | `int`, `float`, `char`, `if`, `else`, `while`, `for`, `return`, `struct`, `void` |
| `IDENTIFIER` | Starts with `[a-zA-Z_]` followed by `[a-zA-Z0-9_]` (and not a keyword) | `main`, `count`, `price`, `grade`, `printf` |
| `INTEGER_CONSTANT` | Sequence of digits `[0-9]` with no decimal point or alphabetic suffix | `0`, `10`, `42` |
| `FLOATING_CONSTANT` | Digits with a single decimal point `.` and trailing digits | `12.50`, `3.14` |
| `CHARACTER_CONSTANT` | Single character or valid escape (`\n`, `\t`, `\r`, `\\`, `\'`, `\"`, `\0`) inside `'...'` | `'A'`, `'\n'` |
| `STRING_LITERAL` | Single-line double-quoted text supporting backslash escapes | `"Hello \"World\"\n"` |
| `OPERATOR` | Arithmetic, relational, logical, assignment, increment/decrement operators | `+`, `-`, `*`, `/`, `%`, `=`, `<`, `>`, `!`, `&`, `\|`, `++`, `+=`, `--`, `-=`, `*=`, `/=`, `%=`, `==`, `!=`, `<=`, `>=`, `&&`, `\|\|` |
| `SPECIAL_SYMBOL` | Delimiters and punctuation | `(`, `)`, `{`, `}`, `[`, `]`, `;`, `,`, `:`, `.` |
| `PREPROCESSOR_DIRECTIVE` | Lines beginning with `#` up to the newline | `#include <stdio.h>` |
| `INVALID` | Malformed numbers, bad/unclosed literals, length overflows, or unrecognized symbols | `12.3.4`, `.5`, `10abc`, `'\q'`, `"hello;`, `@` |

> **Comments skipped automatically:** Both single-line (`// ...`) and multi-line (`/* ... */`) comments are ignored cleanly during scanning (an unclosed `/*` prints `Lexical Error at line N: Unterminated comment`).

---

## Live Output & Error Detection

![Real CLI Output on input.c and Error Sample](assets/cli-demo-output.png)

### Errors Caught by the Scanner

- **Unterminated string literals:** `Lexical Error at line N: Unterminated string literal`
- **Invalid or unterminated character constants:** `Lexical Error at line N: Invalid character constant '...'`
- **Invalid leading-dot numbers (`.5`):** `Lexical Error at line N: Invalid number '.5'`
- **Unterminated block comments (`/* ...`):** `Lexical Error at line N: Unterminated comment`
- **Unrecognized characters (`@`, `$`, etc.):** `Lexical Error at line N: Invalid character '...'`
- **Buffer limit overflows (> 99 chars):** Flags long identifiers, numeric constants, or preprocessor directives as `INVALID` and prints a line-numbered length error
- **Malformed numbers (`12.3.4`, `10abc`, `12.`):** Classified directly as `INVALID` in the token output table

---

## Repository Structure

```text
lexical-analyzer/
├── main.c       # CLI argument & .c extension validation, opens file stream
├── lexar.h      # TokenType enum, Token struct, MAX_TOKENS/MAX_LEXEME, prototypes
├── lexar.c      # Keyword lookup, char-by-char scanner, escape checks, token printer
├── input.c      # Sample C source file covering common token categories
├── assets/      # Architecture, tokenization walkthrough, and CLI demo illustrations
├── .gitignore   # Ignores compiled executables and local editor artifacts
└── README.md    # Documentation
```

---

## Quick Start

### 1. Build

Compile with GCC (`-std=c11`):

```bash
gcc -Wall -Wextra -std=c11 main.c lexar.c -o lexar
```

### 2. Run on the Included Sample

```bash
./lexar input.c
```

### 3. Run on Any `.c` File

```bash
./lexar path/to/your_program.c
```

### CLI Validation Checks

```bash
./lexar
# Invalid number of arguments
# Usage : ./lexar <source_file.c>

./lexar notes.txt
# Invalid source file
# Usage : ./lexar <.c file>
```

---

## Known Scope & Constraints

- Targets the token classes and 32 keywords listed above rather than full C11/C23 lexical grammar.
- Lexeme buffer limit is `99` characters (`MAX_LEXEME = 100`) and run capacity is `1000` tokens (`MAX_TOKENS = 1000`).
- Numeric suffixes (`10u`, `3.14f`), scientific exponent notation (`1e-5`), leading-dot floats (`.5`), and shift/ternary/bitwise-XOR operators (`<<`, `>>`, `^`, `~`, `?`) are outside the current scanner table.

---

**Author:** Mahesh Sindam
