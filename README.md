lincob# lincob — COBOL-85 to C Compiler for Linux

**lincob** is a lightweight, fast COBOL-85 compiler for Linux that translates COBOL source code into standard C code and compiles it directly into a native executable using GCC.

---

## Features

### Program Structure & Modularity
- **Standard COBOL-85 Divisions:** `IDENTIFICATION DIVISION`, `ENVIRONMENT DIVISION`, `DATA DIVISION`, and `PROCEDURE DIVISION`.
- **Copybooks (`COPY`):** Supports `.cpy` files, recursive nesting, custom search paths via `-I`, and multi-line `REPLACING ==old== BY ==new==` clauses.
- **Subprograms (`CALL`):** Invokes external COBOL or C routines using `USING BY REFERENCE` and `BY CONTENT` paired with the `LINKAGE SECTION`.
- **Paragraphs:** Structured program flow with `PERFORM <paragraph>` and `GOBACK` / `EXIT PROGRAM`.

### Data Types & Memory Layout
- **Numeric & Alphanumeric:** `PIC 9`, `PIC S9` (signed), `PIC 9V99` (fixed-point decimals), `PIC Z` (zero-suppression), and `PIC X`.
- **Group Records & `FILLER`:** Hierarchical records (`01`, `05`, etc.) and unnamed `FILLER` fields.
- **`REDEFINES`:** Shared memory views with automatic synchronization between main fields and subfields.
- **Tables (`OCCURS`):** One-dimensional arrays with static or variable indexing and `INDEXED BY`.
- **88-Level Condition Names:** Readable boolean flags with `SET <condition> TO TRUE`.

### Statements & Control Flow
- **Data Manipulation:** `MOVE` (including `SPACES` and `ZEROS`), `INITIALIZE` (preserves `FILLER` values), `STRING`, `UNSTRING`, and `INSPECT` (`TALLYING` & `REPLACING` with `ALL`, `LEADING`, `FIRST`, `CHARACTERS`).
- **Arithmetic:** `ADD`, `SUBTRACT`, `MULTIPLY`, `DIVIDE`, and `COMPUTE` with automatic decimal scaling.
- **Conditionals & Loops:** Nested `IF ... ELSE ... END-IF`, `EVALUATE` / `EVALUATE TRUE`, `PERFORM UNTIL`, `PERFORM VARYING`, `PERFORM ... TIMES`, and linear table searching with `SEARCH`.

### Input, Output & File Handling
- **Terminal I/O:** `DISPLAY` with multiple arguments and `WITH NO ADVANCING`, `ACCEPT` from keyboard, and system date/time (`DATE`, `DATE YYYYMMDD`, `TIME`, `DAY-OF-WEEK`).
- **Terminal UI (`SCREEN SECTION`):** Text-based user interfaces with borders (`BOX`), colors, and input fields powered by `ncurses`.
- **File I/O:**
  - `LINE SEQUENTIAL` files (`OPEN`, `READ`, `WRITE`, `CLOSE`) with full `FILE STATUS` support (`00`, `10`, `30`, `35`, `41`, `42`).
  - `INDEXED` files backed by a built-in B-Tree engine (`RANDOM` and `DYNAMIC` access, `START`, `READ NEXT`, `REWRITE`, `DELETE`, and `INVALID KEY`).

---

## Prerequisites

Make sure the following packages are installed on your Linux system:
- `gcc`
- `flex`
- `bison`
- `make`
- `libncurses-dev`

On Debian/Ubuntu, install them with:
```bash
sudo apt update && sudo apt install build-essential flex bison libncurses-dev
```

---

## Building the Compiler

Clone or open the project directory and build `lincob` using `make`:
```bash
make
```
This builds the compiler binary (`lincob-bin`). Ensure the wrapper script is executable:
```bash
chmod +x lincob
```

---

## Usage

Compile a COBOL program into a Linux executable:
```bash
./lincob program.cob
./program
```

### Command-Line Options
```bash
./lincob <mainfile.cob> [subprog1.cob ...] [-I <cpy_dir>] [-o <output_binary>] [--keep-c]
```

| Option | Description |
| :--- | :--- |
| `-I <dir>` | Adds an additional search directory for `.cpy` copybooks (by default, `.`, `./cpy`, and `<compiler_dir>/cpy` are searched). |
| `-o <name>` | Sets a custom name for the output executable. |
| `--keep-c` | Keeps the intermediate `.gen.c` files after compilation. |

### Example with Subprogram and Copybooks
```bash
./lincob mainprog.cob subprog.cob -I ./my-copybooks -o my-app
./my-app
```

---

## Example Program

```cobol
       IDENTIFICATION DIVISION.
       PROGRAM-ID. HELLO-LINCOB.

       DATA DIVISION.
       WORKING-STORAGE SECTION.
       01  WS-NAME             PIC X(20).
       01  WS-DATE             PIC X(8).

       PROCEDURE DIVISION.
           ACCEPT WS-DATE FROM DATE YYYYMMDD.
           DISPLAY "What is your name? " WITH NO ADVANCING.
           ACCEPT WS-NAME.
           DISPLAY "Hello " WS-NAME ", today is " WS-DATE ".".
           STOP RUN.
```

---

## Project Structure

| File | Description |
| :--- | :--- |
| `preprocessor.c` | Handles fixed-format columns, comment lines, and `COPY ... REPLACING`. |
| `cobol.l` | Flex lexer for COBOL-85 keywords, literals, and `PIC` patterns. |
| `cobol.y` | Bison parser and grammar rules. |
| `ast.h` / `ast.c` | Abstract Syntax Tree and C code generator. |
| `symtab.h` / `symtab.c` | Symbol table for variables, records, `REDEFINES`, and 88-level conditions. |
| `cobol_btree.h` / `.c` | B-Tree runtime engine for `INDEXED` files. |
| `cobol_screen.h` / `.c` | `ncurses` runtime for the `SCREEN SECTION`. |
| `cobol_string.h` / `.c` | Runtime helpers for `STRING`, `UNSTRING`, and `INSPECT`. |
| `lincob` | Bash build script that compiles COBOL files and links C runtimes into a single binary. |
