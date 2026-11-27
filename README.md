# C Compiler Implementation

A compiler implementation for a subset of the C programming language, which covers the fundamental phases of compiler construction, from symbol table management and lexical analysis to syntax and semantic analysis, and finally assembly code generation.

## Compiler Pipeline

```
    A["C Source Code"] --> B["Symbol Table"]
    B --> C["Lexical Analysis (Flex)"]
    C --> D["Syntax Analysis (ANTLR4)"]
    D --> E["Parse Tree"]
    E --> F["Semantic Analysis"]
    F --> G["Intermediate Code Generation"]
    G --> H["32-bit x86 Assembly (FASM)"]
    H --> I["Executable"]
```

## Implemented Features

### 1. Symbol Table
- Hash table implementation using separate chaining.
- Hierarchical scope management and nested scopes.
- Symbol insertion, deletion, lookup, and scope traversal.

### 2. Lexical Analysis — Flex
- Token recognition for C keywords, identifiers, operators, constants, and punctuators.
- Integer, floating-point, character, and string literal handling.
- Escape sequences and single-line/multiline comments.
- Line tracking and lexical error reporting.
- Integration with the symbol table.

### 3. Syntax Analysis — ANTLR4
- Grammar implementation for a subset of C.
- Parse-tree generation and traversal using the Visitor pattern.
- Grammar rule logging and syntax error reporting.
- Handling of grammar ambiguities, including dangling `else`.

### 4. Semantic Analysis
Implemented through custom ANTLR4 Visitors.

- Type checking and type compatibility.
- Variable declaration and scope resolution.
- Duplicate and undeclared identifier detection.
- Array declaration and indexing validation.
- Function declaration/definition consistency.
- Function parameter, argument, and return-type validation.

### 5. Intermediate Code Generation
Generation of 32-bit x86 assembly compatible with FASM through parse-tree traversal.

- Arithmetic, relational, and logical expression translation.
- Conditional statements and loops.
- Short-circuit Boolean expression evaluation.
- Variable and array operations.
- Function calls, parameter passing, and recursion.
- Stack-based local variable management.

## Technologies Used

| Technology | Purpose |
|---|---|
| C / C++ | Core implementation |
| Flex | Lexical analysis |
| ANTLR4 | Grammar and parser generation |
| ANTLR4 C++ Runtime | Parse-tree traversal |
| FASM | 32-bit x86 assembly |
| Bash | Build and execution automation |

## Getting Started

### Clone the Repository

```bash
git clone <repository-url>
cd C-Compiler-Implementation
```

### Build and Run

Refer to the individual scripts for component-specific execution instructions.

## Current Limitations

- Supports a subset of C, not the complete ISO C standard.
- Parsing is currently handled by ANTLR4; parsing algorithms have not yet been independently implemented.
- Floating-point assembly code generation is not supported.
- Peephole optimization is not yet implemented.

## Future Work

- Independent implementation of parsing algorithms.
- Peephole optimization of generated assembly.
- Integration of all compiler phases into a unified pipeline.
- Interactive interface to inspect each compilation phase, from source code to executable.

## Acknowledgements

Developed as part of the **CSE 310: Compiler Sessional** course, Department of CSE, Bangladesh University of Engineering and Technology (BUET).
