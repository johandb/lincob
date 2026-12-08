# LinCob — A COBOL-to-C Compiler

**LinCob** is a lightweight, fast COBOL-to-C transpiler written in C using **Flex** and **Bison**. It translates COBOL source code (including `COPY` directives and multi-module subprograms) into clean, standalone C code and compiles it directly into native executables via GCC.

## Key Features

### Data Division & Storage
- **Fixed-Point Scaled Arithmetic (`long long`)**: Exact decimal math without floating-point rounding errors for `PIC 9` and `PIC S9` fields with implied decimal points (`V`) or edited decimal formats (`Z`, `.`).
- **Separate Sign Clauses**: Full support for both `SIGN IS LEADING SEPARATE` and `SIGN IS TRAILING SEPARATE` (including optional `IS` and `CHARACTER` keywords) in `FILE SECTION` and `WORKING-STORAGE SECTION`.
- **Group Records & `REDEFINES`**: Automatic synchronization between redefined group structures and underlying elementary fields.
- **Tables & Searching**: Single-dimensional arrays (`OCCURS n TIMES`) with `INDEXED BY`, `SET ... UP/DOWN BY`, and sequential `SEARCH ... WHEN ... END-SEARCH`.
- **Condition Names (`88`-levels)**: Conditional evaluation (`IF VALID-STATUS`, `IF NOT VALID-STATUS`) and `SET ... TO TRUE`.
- **Copybooks (`COPY`)**: Built-in preprocessor supporting `COPY` statements with configurable search paths (`-I` / `COBOL_CPY_PATH`).

### Arithmetic & Control Flow
- **Full Arithmetic Suite**: `ADD`, `SUBTRACT`, `MULTIPLY`, `DIVIDE`, and `COMPUTE` supporting integers, decimal literals, variables, `OCCURS` table elements, and `GIVING` clauses across mixed decimal scales.
- **Structured Control Flow**: `IF / ELSE / END-IF`, `EVALUATE / WHEN / WHEN OTHER`, `EVALUATE TRUE`, and `PERFORM` (`UNTIL`, `VARYING`, `N TIMES`, and paragraph calls).

### File I/O & B-Tree Indexed Storage
- **`LINE SEQUENTIAL` Files**: Fixed-width record reading and writing (`OPEN INPUT/OUTPUT/EXTEND`, `READ ... AT END`, `WRITE`, `CLOSE`) with `FILE STATUS` tracking.
- **`INDEXED` Files**: Built-in B-Tree engine (`cobol_btree.c`) supporting `SEQUENTIAL`, `RANDOM`, and `DYNAMIC` access modes (`WRITE`, `REWRITE`, `DELETE`, `READ`, `READ NEXT`, `START` with `=`, `>`, `>=`, and `INVALID KEY`).

### Terminal UI, Strings & Subprograms
- **`SCREEN SECTION`**: Full terminal forms powered by `ncurses` (`cobol_screen.c`) supporting `BLANK SCREEN`, `BOX`, labels, colored fields (`FOREGROUND-COLOR` / `BACKGROUND-COLOR`), `USING` (input), and `FROM` (output).
- **Aligned Console Output**: `DISPLAY` automatically pads alphanumeric fields to their `PIC` width and right-aligns signed decimal numbers into clean columns.
- **String Manipulation**: `STRING ... DELIMITED BY`, `UNSTRING ... DELIMITED BY`, and `INSPECT ... TALLYING / REPLACING` (`ALL`, `LEADING`, `FIRST`, `CHARACTERS`).
- **Modular Subprograms**: `LINKAGE SECTION`, `PROCEDURE DIVISION USING`, `CALL ... USING BY REFERENCE / BY CONTENT`, `EXIT PROGRAM`, and `GOBACK`.

---

## Prerequisites

Ensure you have the following tools and libraries installed on your Linux system:

- `gcc`
- `bison`
- `flex`
- `make`
- `libncurses-dev` (for `SCREEN SECTION` terminal UI)

On Debian/Ubuntu:
```bash
sudo apt update && sudo apt install build-essential bison flex libncurses-dev
```

---

## Building the Compiler

Clone the repository and run `make` to build `lincob-bin` and make the `lincob` driver script executable:

```bash
make
```

To clean all build artifacts and temporary `.gen.c` files:

```bash
make clean
```

---

## Usage

Use the `./lincob` wrapper script to transpile and compile one or more COBOL files into a native binary:

```bash
./lincob <main.cob> [subprogram1.cob ...] [-I <copybook_dir>] [-o <output_binary>] [--keep-c]
```

### Command-Line Options

| Option | Description |
| :--- | :--- |
| `<main.cob>` | Primary COBOL source file containing the main program. |
| `[subprogram.cob ...]` | Optional additional COBOL subprograms linked via `CALL`. |
| `-I <copybook_dir>` | Add a directory to the copybook search path (`COBOL_CPY_PATH`). Defaults to `.`, `./cpy`, and `<install_dir>/cpy`. |
| `-o <output_binary>` | Specify the name of the resulting executable (defaults to the base name of `<main.cob>`). |
| `--keep-c` | Retain the intermediate `.gen.c` files generated during compilation for inspection. |

### Examples

**Compile and run a single program:**
```bash
./lincob klantenlijst.cob
./klantenlijst
```

**Compile a multi-module application with a custom copybook folder and keep the generated C code:**
```bash
./lincob main_app.cob sub_calc.cob -I ./copybooks -o app --keep-c
./app
```

---

## Project Structure

```text
.
├── lincob             # Compiler driver script (transpiles + links runtime & ncurses)
├── Makefile           # Build configuration for lincob-bin
├── cobol.l            # Flex lexical analyzer
├── cobol.y            # Bison grammar and symbol/AST construction
├── ast.h / ast.c      # Abstract Syntax Tree and C code generator
├── symtab.h / symtab.c# Symbol table, 88-levels, REDEFINES, and file registry
├── preproc.c          # Preprocessor for COPY statements and source normalization
├── cobol_btree.h/.c   # B-Tree runtime for INDEXED file organization
├── cobol_screen.h/.c  # ncurses runtime for SCREEN SECTION
└── cobol_string.h/.c  # Runtime helpers for STRING, UNSTRING, and INSPECT
```
