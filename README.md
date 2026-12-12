# Lexical Analyzer

A console-based Lexical Analyzer in C that reads a source file, identifies C tokens, and reports common lexical errors with line numbers.

## Features

- **Keyword & Identifier Recognition:** Identifies C keywords and user-defined identifiers.
- **Constant & Literal Recognition:** Detects integer, floating-point, character, and string constants.
- **Operator Recognition:** Identifies supported single-character and two-character operators.
- **Special Symbol Recognition:** Detects brackets, braces, separators, and other supported symbols.
- **Preprocessor Directive Recognition:** Reads directives beginning with `#`.
- **Comment Handling:** Skips single-line (`//`) and multi-line (`/* ... */`) comments.
- **Lexical Error Detection:** Reports invalid characters, malformed constants, and unterminated strings or comments with line numbers.

## Technology Stack

| Category | Technology / Tool | Purpose |
| --- | --- | --- |
| Language | C (`-std=c11`) | Lexical scanning and token classification |
| Standard Libraries | `stdio.h`, `stdlib.h`, `string.h`, `ctype.h` | File handling, string operations, and character classification |
| Data Structure | Fixed-size `Token` array | Stores lexemes and their token types |
| Compiler | GCC (`gcc`) | Building the executable |

## Project Folder Structure

```text
lexical-analyzer/
├── main.c       # Entry point and command-line argument validation
├── lexar.h      # Token types, structures, constants, and function declarations
├── lexar.c      # Keyword checking, token storage, and lexical analysis
├── input.c      # Sample C source file for testing
└── README.md    # Project documentation
```

## Installation and Setup

### Prerequisites

- C compiler: `gcc`
- Terminal: Linux, macOS, WSL, or Windows with a GCC toolchain

### Build

Compile the project from the repository root:

```bash
gcc -Wall -Wextra -std=c11 main.c lexar.c -o lexar
```

## How to Run

Pass the C source file as a command-line argument:

```bash
./lexar input.c
```

The program validates the `.c` extension, reads the source file, and prints each lexeme with its token type.

## Sample Output

```text
LEXEME                         TOKEN TYPE
----------------------------------------------------------
#include <stdio.h>             PREPROCESSOR_DIRECTIVE
int                            KEYWORD
main                           IDENTIFIER
(                              SPECIAL_SYMBOL
void                           KEYWORD
)                              SPECIAL_SYMBOL
{                              SPECIAL_SYMBOL
int                            KEYWORD
count                          IDENTIFIER
=                              OPERATOR
10                             INTEGER_CONSTANT
;                              SPECIAL_SYMBOL
```

## Project Architecture

1. **CLI Driver (`main.c`):** Validates the command-line arguments and `.c` file extension, opens the source file, and calls `analyze_file()`.
2. **Token Definitions (`lexar.h`):** Defines `TokenType`, the `Token` structure, maximum token limits, and function prototypes.
3. **Lexical Analyzer (`lexar.c`):** Checks keywords, scans the source file, classifies lexemes, stores tokens, and reports lexical errors.
4. **Sample Input (`input.c`):** Contains a small C program covering common token categories for a quick test.

## Limitations

- The lexer supports the token categories and operators implemented in this project; it is not a complete implementation of the C language lexical specification.
- Each stored lexeme is limited to 99 characters, and the analyzer stores up to 1000 tokens per run.
- Numeric suffixes, exponent notation, wide-character/string prefixes, and some multi-character operators are not handled as complete C tokens.
- Floating-point constants that begin with a dot (for example, `.5`) are reported as invalid by the current scanner logic.
