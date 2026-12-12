# LinCob — A COBOL-to-C Compiler

**LinCob** is a lightweight, fast COBOL-to-C transpiler written in C using **Flex** and **Bison**. It translates COBOL source code (including `COPY ... REPLACING` directives and multi-module subprograms) into clean, standalone C code and compiles it directly into native executables via GCC.

## Key Features

### Data Division & Storage
- **Fixed-Point Scaled Arithmetic (`long long`)**: Exact decimal math without floating-point rounding errors for `PIC 9` and `PIC S9` fields with implied decimal points (`V`) or edited decimal formats (`Z`, `.`).
- **Separate Sign Clauses**: Full support for both `SIGN IS LEADING SEPARATE` and `SIGN IS TRAILING SEPARATE` (including optional `IS` and `CHARACTER` keywords) in `FILE SECTION` and `WORKING-STORAGE SECTION`.
- **Group Records & `REDEFINES`**: Automatic synchronization between redefined group structures and underlying elementary fields.
- **Tables & Searching**: Single-dimensional arrays (`OCCURS n TIMES`) with `INDEXED BY`, `SET ... UP/DOWN BY`, and sequential `SEARCH ... WHEN ... END-SEARCH`.
- **Condition Names (`88`-levels) & Figurative Constants**: Conditional evaluation (`IF VALID-STATUS`, `IF NOT VALID-STATUS`), `SET ... TO TRUE`, and direct comparisons with `SPACES`, `ZEROS`, and `NOT` (`IF WS-FIELD = SPACES`, `IF WS-FIELD NOT SPACES`, `IF A NOT > B`).
- **Copybooks (`COPY`)**: Built-in preprocessor supporting nested `COPY` statements, `REPLACING ==...== BY ==...==`, and configurable search paths (`-I` / `COBOL_CPY_PATH`).

### Arithmetic, Strings & Control Flow
- **Full Arithmetic Suite**: `ADD`, `SUBTRACT`, `MULTIPLY`, `DIVIDE`, and `COMPUTE` supporting integers, decimal literals, variables, `OCCURS` table elements, and `GIVING` clauses across mixed decimal scales.
- **Structured Control Flow**: `IF / ELSE / END-IF`, `EVALUATE / WHEN / WHEN OTHER`, `EVALUATE TRUE`, `PERFORM` (`UNTIL`, `VARYING`, `N TIMES`, and paragraph calls), and `EXIT PARAGRAPH`.
- **String Manipulation & Intrinsic Functions**: `STRING ... DELIMITED BY`, `UNSTRING ... DELIMITED BY`, `INSPECT ... TALLYING / REPLACING` (`ALL`, `LEADING`, `FIRST`, `CHARACTERS`), reference modification `VAR(start:len)`, and intrinsic functions (`FUNCTION UPPER-CASE`, `LOWER-CASE`, `TRIM`, `LENGTH`, `NUMVAL`, `CURRENT-DATE`).

### File I/O & Bidirectional B-Tree Indexed Storage
- **`LINE SEQUENTIAL` Files**: Fixed-width record reading and writing (`OPEN INPUT/OUTPUT/EXTEND`, `READ ... AT END`, `WRITE`, `CLOSE`) with `FILE STATUS` tracking.
- **`INDEXED` Files & Alternate Keys**: Built-in doubly-linked paged B-Tree engine (`cobol_btree.c`) supporting `SEQUENTIAL`, `RANDOM`, and `DYNAMIC` access modes (`WRITE`, `REWRITE`, `DELETE`, `READ`, `READ ... KEY IS`, `READ NEXT`, `READ PREVIOUS`, `START` with `=`, `>`, `>=`, `<`, `<=`, and `INVALID KEY`), including COBOL-standard direction switching between `READ NEXT` and `READ PREVIOUS`.
- **1-to-N Relationships (`ALTERNATE RECORD KEY ... WITH DUPLICATES`)**: Supports up to 8 secondary B-Tree index files (`.idx0`–`.idx7`) per indexed file, automatically synchronized across `WRITE`, `REWRITE`, and `DELETE` operations.

## Screen Section & Interactive Overview Screens

`lincob` supports building responsive, flicker-free terminal interfaces directly in COBOL without external screen generators. Using `OCCURS` on `FROM` or `USING` fields combined with `REVERSE-VIDEO USING`, `cobol_screen.c` automatically spans the full inner row width (respecting surrounding `BOX` borders) to create seamless, full-row selection bars for scrollable record browsers and detail drill-downs.

![Customer Overview Screen](docs/overview.png)

![Order Overview Screen](docs/orders.png)

### Built-in Keyboard Status & Condition Names

`WS-CRT-STATUS` (`PIC 9(4)`) is automatically registered by the compiler along with ready-to-use Level-88 condition names:

| Condition Name | `WS-CRT-STATUS` | Key |
| :--- | :---: | :--- |
| `KEY-ENTER` | `0` | Enter |
| `KEY-F1` .. `KEY-F12` | `1001` .. `1012` | Function keys F1–F12 |
| `KEY-UP` | `2001` | Up Arrow |
| `KEY-DOWN` | `2002` | Down Arrow |
| `KEY-PAGEUP` | `2003` | Page Up |
| `KEY-PAGEDOWN` | `2004` | Page Down |
| `KEY-ESC` | `2005` | Escape |

### Example: Scrollable Overview Screen with Full-Row Reverse Selection

```cobol
       SCREEN SECTION.
       01  OVERZICHT-SCHERM.
           05  BLANK SCREEN.
           05  BOX LINE 1 COLUMN 2 WIDTH 78 HEIGHT 24
               FOREGROUND-COLOR 6.
           05  LINE 2 COLUMN 4 VALUE "CUSTOMER VIEW"
               FOREGROUND-COLOR 3 HIGHLIGHT.
           05  LINE 2 COLUMN 56 VALUE "Total:"
               FOREGROUND-COLOR 7.
           05  LINE 2 COLUMN 64 PIC 9(4) FROM WS-TOTAAL-RECORDS
               FOREGROUND-COLOR 6.
           05  HLINE LINE 3 COLUMN 3 WIDTH 76 FOREGROUND-COLOR 6.
           05  LINE 4 COLUMN 4
               VALUE "Cust #   Name                           City                 Amount   St"
               FOREGROUND-COLOR 6.
           05  LINE 5 COLUMN 4 PIC 9(08) FROM WS-S-ID(1) OCCURS 18
               BLANK WHEN ZERO FOREGROUND-COLOR 7 REVERSE-VIDEO USING WS-IS-SEL.
           05  LINE 5 COLUMN 13 PIC X(30) FROM WS-S-NAAM(1) OCCURS 18
               FOREGROUND-COLOR 7 REVERSE-VIDEO USING WS-IS-SEL.
           05  LINE 5 COLUMN 44 PIC X(20) FROM WS-S-PLAATS(1) OCCURS 18
               FOREGROUND-COLOR 7 REVERSE-VIDEO USING WS-IS-SEL.
           05  LINE 5 COLUMN 65 PIC S9(07)V99 FROM WS-S-SALDO(1) OCCURS 18
               BLANK WHEN ZERO FOREGROUND-COLOR 7 REVERSE-VIDEO USING WS-IS-SEL.
           05  LINE 5 COLUMN 77 PIC X(01) FROM WS-S-STATUS(1) OCCURS 18
               FOREGROUND-COLOR 7 REVERSE-VIDEO USING WS-IS-SEL.
           05  LINE 24 COLUMN 4
               VALUE "UP/DOWN = Line | PgUp/PgDn = Page | ENTER = Detail | ESC = Stop"
               FOREGROUND-COLOR 6.
```

In the `PROCEDURE DIVISION`, navigation can be handled cleanly using the built-in Level-88 condition names and `EXIT PARAGRAPH`:

```cobol
           PERFORM UNTIL KEY-ESC
               PERFORM VUL-SCHERM-VENSTER
               DISPLAY OVERZICHT-SCHERM
               ACCEPT OVERZICHT-SCHERM

               EVALUATE TRUE
                   WHEN KEY-UP
                       PERFORM GA-OMHOOG
                   WHEN KEY-DOWN
                       PERFORM GA-OMLAAG
                   WHEN KEY-PAGEUP
                       PERFORM PAGINA-OMHOOG
                   WHEN KEY-PAGEDOWN
                       PERFORM PAGINA-OMLAAG
                   WHEN KEY-ENTER
                       PERFORM TOON-KLANT-DETAILS
                       SET KEY-ENTER TO TRUE
               END-EVALUATE
           END-PERFORM.
```

### Terminal UI & Subprograms
- **Rich `SCREEN SECTION` Controls**: Powered by `ncurses` (`cobol_screen.c`), supporting `BLANK SCREEN`, `BLANK LINE` (box-aware), `BLANK WHEN ZERO`, `BOX`, `HLINE`, labels, `USING` (input), `FROM` (output), `FOREGROUND-COLOR` / `BACKGROUND-COLOR`, automatic full-row `REVERSE-VIDEO`, `HIGHLIGHT`, `BLINK`, `SECURE` (masked password input), and `AUTO` / `AUTO-SKIP` (automatic field advance when full).
- **Aligned Console Output**: `DISPLAY` automatically pads alphanumeric fields to their `PIC` width and right-aligns signed decimal numbers into clean columns.
- **Modular Subprograms**: `LINKAGE SECTION`, `PROCEDURE DIVISION USING`, `CALL ... USING BY REFERENCE / BY CONTENT`, `EXIT PROGRAM`, `EXIT PARAGRAPH`, and `GOBACK`.

---
## PACE — Data Dictionary & Application Builder

LinCob includes a Wang VS–inspired **PACE** (Professional Application Creation Environment) written entirely in COBOL (`pace.cob`, `pace_dict.cob`, `app_builder.cob`) for managing databases, table schemas, relational keys, and generating full-stack CRUD applications.

### Key Capabilities
- **Database & Schema Management (`PACE` & `PACE-DICT`)**:
  - Manage multiple data dictionaries (`DICTLIST.DAT`), tables (`DICTTABL.DAT`), and field definitions (`DICTFLDS.DAT`).
  - Define field types (`X` alphanumeric, `9` numeric), lengths, decimal precision (`V99`), key types (`J` = Primary Key, `A` = Alternate Key `WITH DUPLICATES`, `U` = Unique Alternate Key, `N` = Non-key), and foreign-key parent table references (`RELATIE TABEL`).
- **Relational CRUD Code Generator (`APP-BUILDER`)**:
  - Automatically generates standalone, ready-to-compile COBOL CRUD programs (`<table_name>_crud.cob`) directly from dictionary metadata.
  - **Referential Integrity Checks**: Child tables automatically validate foreign-key values against the referenced parent `.DAT` file before inserting or updating records.
  - **Master-Detail Navigation (`F5=Details`)**: Parent tables with linked child tables automatically include an `F5` drill-down screen powered by `ALTERNATE RECORD KEY ... WITH DUPLICATES` (`START` + `READ NEXT`).
  - **Inline Child Creation (`F2=Nieuw` in Details)**: Users can add new child records directly from the parent's `F5` detail screen with the foreign key pre-populated and read-only (`FROM`).
  - **Input Validation**: Enforces mandatory primary keys on add/edit operations and clean screen formatting (`BLANK WHEN ZERO`).

### Building and Running PACE

See the full [PACE User Guide & Relational Schema Tutorial](pace/README.md) for a step-by-step walkthrough.

```bash
./lincob pace.cob pace_dict.cob app_builder.cob -o pace
./pace
```

Once a CRUD program (e.g., `klant_crud.cob` or `orders_crud.cob`) is generated via `F6` (Application Builder), compile and run it as a standalone executable:
```bash
./lincob klant_crud.cob -o klant_crud
./klant_crud
```

---

## Companion Developer Tools

LinCob includes two C++ utilities to speed up screen design and full-stack COBOL application scaffolding:

### 1. CRUD Application Generator (`crud_gen.cpp`)
Generates a complete, ready-to-compile COBOL CRUD application from a COBOL record copybook (`.cpy`) or interactive field definition. The generated program includes:
- **Overview Screen (`OVERZICHT-SCHERM`)**: 12-row scrollable list with full-row reverse selection, `BLANK WHEN ZERO` formatting on empty rows, and pagination (`PgUp`/`PgDn`) backed by `READ NEXT` and `READ PREVIOUS`.
- **Create & Edit Screen (`DETAIL-SCHERM`)**: Input form for adding new records (`F2`, `WRITE`) and updating existing records (`F3`, `REWRITE`) with duplicate-key validation.
- **Delete Confirmation Screen (`VERWIJDER-SCHERM`)**: Confirmation dialog (`F4`) using `AUTO` `J/N` input and B-Tree `DELETE`.

**Build and run `crud_gen`:**
```bash
g++ -std=c++17 -O2 -Wall -Wextra crud_gen.cpp -o crud_gen

# Generate from an existing copybook:
./crud_gen klant_rec.cpy

# Or define fields interactively:
./crud_gen

# Compile and run the generated COBOL program:
./lincob klant_crud.cob
./klant_crud
```

### 2. Visual ncurses Screen Editor (`screen_editor.cpp`)
An interactive terminal UI designer that lets you place, move, resize, and style `BOX`, `HLINE`, `LABEL`, `INPUT` (`USING`), and `OUTPUT` (`FROM`) elements (including `OCCURS` tables and block selection/movement) and export both the `WORKING-STORAGE SECTION` and `SCREEN SECTION` directly to a `.cpy` file:
```bash
g++ -std=c++17 -O2 -Wall -Wextra screen_editor.cpp -lncurses -o screen_editor
./screen_editor mijn_scherm.cpy
```

---

## Prerequisites

Ensure you have the following tools and libraries installed on your Linux system:

- `gcc` / `g++`
- `bison`
- `flex`
- `make`
- `libncurses-dev` (for `SCREEN SECTION` terminal UI and `screen_editor`)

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
├── cobol_btree.h/.c   # Doubly-linked B-Tree runtime for INDEXED file organization
├── cobol_screen.h/.c  # ncurses runtime for SCREEN SECTION
├── cobol_string.h/.c  # Runtime helpers for STRING, UNSTRING, INSPECT, and intrinsic functions
├── crud_gen.cpp       # C++ CRUD COBOL program & screen generator
└── screen_editor.cpp  # C++ ncurses visual SCREEN SECTION designer

├── pace/              # PACE Data Dictionary & Relational CRUD Application Builder
│   ├── pace.cob       # Main Data Dictionary Manager (DICTLIST.DAT)
│   ├── pace_dict.cob  # Table & Field Schema Manager (DICTTABL.DAT / DICTFLDS.DAT)
│   └── app_builder.cob# COBOL CRUD & Master-Detail Code Generator

```
