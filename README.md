# Mini C Compiler

A modular arithmetic and variable expression compiler written from scratch in C. It tokenizes input source code, parses expressions with operator precedence into an Abstract Syntax Tree (AST), stores variables in a Trie symbol table, generates stack-machine bytecode, and evaluates the result.

## Features
- **Lexer (`lexer.c`, `lexer.h`):** Converts raw text into a linked list of tokens (integers, lowercase identifiers, `+`, `-`, `*`, `/`, `%`, parentheses, `=`, and `;`).
- **Recursive Descent Parser & AST (`parser.c`, `parser.h`):** Builds an AST enforcing standard operator precedence and parentheses, with support for multi-statement programs and error checks (undefined variables, division/modulo by zero, missing semicolons).
- **Trie Symbol Table (`trie.c`, `trie.h`):** Stores and retrieves integer variables efficiently without linear string scans.
- **Bytecode Generator (`codegen.c`, `codegen.h`):** Emits stack-based instructions (`PUSH`, `LOAD`, `STORE`, `ADD`, `SUB`, `MUL`, `DIV`, `MOD`) via post-order AST traversal.

## Project Structure
```text
mini-c-compiler/
├── main.c       # Entry point and sample program
├── lexer.c/h    # Tokenizer (linked list)
├── parser.c/h   # Recursive descent parser, AST, and evaluator
├── trie.c/h     # Trie-based symbol table
└── codegen.c/h  # Stack-machine bytecode emitter