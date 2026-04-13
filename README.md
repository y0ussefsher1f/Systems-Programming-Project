# Systems Programming Compiler Project

## Introduction
This repository contains a C++ implementation of a custom compiler, covering the five phases of compilation as part of the 12th Project for the Systems Programming course.

## Project Phases
The compiler is designed to handle custom statements, variable declarations, and expressions, going through the following phases:

1. **Context-Free Grammar (CFG)**: Developed to process the desired language constructs, structured systematically in `CFG.txt`.
2. **Lexical Analysis (Scanner)**: Breaks down input source code into tokens while stripping whitespaces and comments (`Lexer.cpp`, `Lexer.h`).
3. **Syntax Analysis (Parser)**: Validates token sequences to build an Abstract Syntax Tree (AST), outputted as a JSON format dump (`Parser.cpp`, `Parser.h`, `ast.json`).
4. **Semantic Analysis**: Responsible for checking logical constraints of the program (`SemanticAnalyzer.cpp`, `SemanticAnalyzer.h`). Ensures that:
   - All variables are declared before use.
   - No variables are redeclared.
   - Variables within expressions are type-compatible.
   - Symbol Table generation is properly executed.
5. **Optimized Intermediate Code Generation**: Converts the AST to Three-Address Code (TAC) and applies optimization strategies. *(Pending/In progress based on project division)*

## Contributors & Task Division
This project is broken down among team members as follows:

- **Omar Ahmed**: Context-Free Grammar generation & Lexical Analyzer
- **Youssef Sherif**: Syntax Analyzer & Semantic Analyzer
- **Ahmed Tarek**: Optimized Intermediate Code Generation using TAC


## Build & Execution Instructions
To compile and run the project locally, you will need a C++ compiler (`g++` via MinGW or similar).

**1. Compilation**
Run the following command in your terminal from the root of the project to build the executable:
```bash
g++ -o compiler main.cpp Lexer.cpp Parser.cpp SemanticAnalyzer.cpp
```

**2. Execution**
Once compiled, you can run the generated `.exe` file:
```bash
./compiler
```

## Structure
- `Lexer.h` / `Lexer.cpp`: Deals with Token generation.
- `Parser.h` / `Parser.cpp`: Constructs the Abstract Syntax Tree.
- `SemanticAnalyzer.h` / `SemanticAnalyzer.cpp`: Symbol Table management and constraint validation.
- `ASTNode.h`: Shared data structures.
- `main.cpp`: Entry point tying the phases together.
- `ast.json`: A generated visual dump of the parse tree.

---
*This repository is intended for academic evaluation.*
