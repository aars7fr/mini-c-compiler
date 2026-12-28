# Mini C Compiler

A small compiler-style pipeline written from scratch in C for integer expressions and variables. It tokenizes source text, parses it into an Abstract Syntax Tree (AST) with operator precedence, stores variables in a Trie symbol table, prints stack-machine bytecode, and evaluates the result.

> Scope: integer arithmetic, variable assignment and multi-statement programs. The result of each statement is computed by evaluating the AST directly; the bytecode is generated and printed for inspection but not executed by a virtual machine. It does not support types, functions, `if`/`while` or the rest of C.

## Features
- **Lexer (`lexer.c`, `lexer.h`):** converts raw text into a linked list of tokens (integers, lowercase identifiers, `+ - * / %`, parentheses, `=` and `;`).
- **Recursive descent parser and AST (`parser.c`, `parser.h`):** builds an AST with standard operator precedence and parentheses, supports multi-statement programs, and checks for errors (undefined variables, division/modulo by zero, missing semicolons or parentheses).
- **Trie symbol table (`trie.c`, `trie.h`):** stores and looks up integer variables by name without scanning a list.
- **Bytecode generator (`codegen.c`, `codegen.h`):** emits stack instructions (`PUSH`, `LOAD`, `STORE`, `ADD`, `SUB`, `MUL`, `DIV`, `MOD`) by walking the AST in post-order.

## How it works
```
source text -> Lexer -> tokens -> Parser -> AST -> Code generator -> bytecode (printed)
                                             |
                                             +-> AST evaluator -> result
                                             +-> Trie symbol table (variables)
```

## The language
```
program   -> statement*
statement -> IDENT "=" expr ";"  |  expr ";"
expr      -> term (("+" | "-") term)*
term      -> factor (("*" | "/" | "%") factor)*
factor    -> INTEGER | IDENT | "(" expr ")"
```
Identifiers are lowercase letters only (up to 31 characters). Integers are 32-bit signed.

## Example
Input (in `main.c`):
```
x = 12;
y = 4;
result = x + y * (5 - 3);
result % 7;
```
Output:
```
Bytecode:
  PUSH 12
  STORE x
=> x = 12

Bytecode:
  PUSH 4
  STORE y
=> y = 4

Bytecode:
  LOAD x
  LOAD y
  PUSH 5
  PUSH 3
  SUB
  MUL
  ADD
  STORE result
=> result = 20

Bytecode:
  LOAD result
  PUSH 7
  MOD
=> 6
```

## Build and run
```
gcc main.c lexer.c parser.c trie.c codegen.c -o mini-c
./mini-c
```
The sample program is hardcoded in `main.c`; edit it and rebuild to try your own.

## Project structure
```
mini-c-compiler/
├── main.c       # entry point and sample program
├── lexer.c/h    # tokenizer (linked list)
├── parser.c/h   # recursive descent parser, AST and evaluator
├── trie.c/h     # Trie-based symbol table
└── codegen.c/h  # stack-machine bytecode emitter
```

## Limitations and next steps
- Integers and lowercase identifiers only. No unary minus (`-5` is a syntax error).
- No integer overflow checks: 32-bit arithmetic wraps around, and very large literals are not rejected.
- Errors stop the program with a short message and no line number.
- The bytecode is printed but not run. A small stack machine that executes it would make this a full compiler plus virtual machine.
- The program is hardcoded in `main.c`; reading a source file from the command line would be better.
- No automated tests yet.

## Credits
Built step by step as a learning project, with AI assistance (Gemini) for guidance and code review.