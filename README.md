# C Lexical Analyzer

A lightweight lexical analyzer written in C that uses a two pointer sliding window algorithm to tokenize source code into keywords, identifiers, integers, operators, and unidentified tokens.

## What is a Lexical Analyzer?

A **lexical analyzer** (or scanner) is the first phase of a compiler. It reads raw source code character by character, separates lexemes using delimiters (like spaces, punctuation, and operators), and classifies each valid sequence into categorized **tokens** for the parser to use in the next phase.

```mermaid
flowchart LR
    A["Raw Source Code<br/>(int a = b + c)"] --> B["Lexical Analyzer<br/>(Two-Pointer Scanner)"]
    B -->|"Strips whitespace &<br/>classifies lexemes"| C["Token Stream<br/>Keyword: int<br/>Identifier: a, b, c<br/>Operator: =, +"]
    C --> D["Parser<br/>(Next Compiler Phase)"]
```

## How the Code Works

The implementation scans the input string using a **two-pointer technique (`left` and `right`)** along with modular helper functions:

### 1. Helper Functions
- **`isDelimiter(char)`**: Checks if a character is whitespace, punctuation (`;`, `,`, brackets), or an operator.
- **`isOperator(char)`**: Identifies arithmetic and comparison operators (`+`, `-`, `*`, `/`, `>`, `<`, `=`).
- **`getSubstring(str, start, end)`**: Dynamically allocates memory (`malloc`) to extract the exact slice of characters between `left` and `right - 1`.
- **`isKeyword(str)`**: Compares the extracted substring against all **32 standard C keywords** (`int`, `switch`, `return`, etc.).
- **`isInteger(str)`**: Verifies that every character in the substring is a numeric digit (`0–9`).
- **`isValidIdentifier(str)`**: Ensures the substring does not begin with a digit or delimiter (e.g., `ab` is valid, while `0y` is flagged as `Unidentified`).

### 2. Core Two-Pointer Engine (`lexicalAnalyzer`)
1. **Expand Window**: The `right` pointer advances across non-delimiter characters until it hits a delimiter or the end of the string.
2. **Single-Character Delimiters (`left == right`)**: If `right` lands directly on a delimiter, it checks `isOperator()` (printing it if true) and advances both `left` and `right`.
3. **Multi-Character Substrings (`left != right`)**: When a delimiter or end-of-string is reached after scanning characters, `getSubstring()` extracts the word between `left` and `right - 1` and classifies it in priority order: **Keyword $\rightarrow$ Integer $\rightarrow$ Valid Identifier $\rightarrow$ Unidentified**.

### Core Algorithm Flowchart

```mermaid
flowchart TD
    Start(["Start: left = 0, right = 0"]) --> Loop{"right <= len &&<br/>left <= right?"}
    Loop -- No --> End(["Return 0"])
    Loop -- Yes --> CheckDelim{"Is input[right]<br/>a delimiter?"}
    
    CheckDelim -- No --> IncRight["right++"] --> Loop
    CheckDelim -- Yes --> CheckEqual{"left == right?"}
    
    CheckEqual -- Yes --> IsOp{"isOperator(input[right])?"}
    IsOp -- Yes --> PrintOp["Print Operator"]
    IsOp -- No --> AdvanceBoth["right++, left = right"]
    PrintOp --> AdvanceBoth --> Loop
    
    CheckEqual -- No --> Extract["subStr = getSubstring(left, right - 1)"]
    Extract --> Class{"Classify subStr"}
    Class -->|"isKeyword()"| K["Print Keyword"]
    Class -->|"isInteger()"| Int["Print Integer"]
    Class -->|"isValidIdentifier()"| Id["Print Identifier"]
    Class -->|"Otherwise"| Unid["Print Unidentified"]
    K & Int & Id & Unid --> ResetLeft["left = right"] --> Loop
```

## Prerequisites
- C Compiler (`gcc` or `clang`)
- CMake (3.10+)
- `clang-format` & `cppcheck` *(optional, for formatting and static analysis)*

## Build & Run

#### 1. Generate the build system inside a 'build' folder
```bash
cmake -B build
```
#### 2. Compile the code
```bash
cmake --build build
```
#### Run
```bash
./build/app
```

## Format, Build & Lint Check

Run a full check for code formatting, compilation, and static analysis:

```bash
clang-format --dry-run --Werror main.c && \
cmake -B build && \
cmake --build build && \
cppcheck --enable=all --check-level=exhaustive --error-exitcode=1 --suppress=missingIncludeSystem --suppress=checkersReport main.c
```
