# LinCob — COBOL-to-C Compiler (`lincob-bin`)

**LinCob** is a lightweight COBOL compiler written in C using **Flex** and **Bison**. It translates COBOL source programs into clean, standalone C code (`output.c`) with fixed-point decimal arithmetic, sequential and indexed (B-Tree) file I/O, terminal screen handling, and subprogram linkage.

---

## Recent Updates

* **Full Decimal & Variable Support in Arithmetic Verbs (`ADD`, `SUBTRACT`, `MULTIPLY`, `DIVIDE`):**
  * Extended `ADD`, `SUBTRACT`, `MULTIPLY`, and `DIVIDE` beyond integer literals to support **decimal literals** (e.g., `12.50`, `1.025`), **variables**, and **indexed `OCCURS` table elements**.
  * Added full **`GIVING`** support across all four arithmetic statements (`ADD ... TO ... GIVING`, `SUBTRACT ... FROM ... GIVING`, `MULTIPLY ... BY ... GIVING`, `DIVIDE ... INTO ... GIVING`, and `DIVIDE ... BY ... GIVING`).
  * Automatic fixed-point scale alignment across operands with different decimal precisions (e.g., `V99` and `V999`).
* **Separate Sign Clauses (`SIGN IS LEADING SEPARATE` & `SIGN IS TRAILING SEPARATE`):**
  * Added full lexer, parser, and file I/O support for both `SIGN IS LEADING SEPARATE` and `SIGN IS TRAILING SEPARATE` (including optional `IS` and `CHARACTER` keywords) in both the `FILE SECTION` and `WORKING-STORAGE SECTION`.
  * Conflict-free Bison grammar (`var_clauses`) supporting arbitrary ordering of `SIGN`, `OCCURS`, `INDEXED BY`, and `VALUE` clauses.
* **Fixed-Width Column Alignment in `DISPLAY`:**
  * Updated `DISPLAY` code generation so alphanumeric fields (`PIC X(n)`) pad to their full declared `PIC` width and signed/unsigned decimal numbers align neatly in fixed-width columns.

---

## Supported COBOL Features

### 1. Divisions & Program Structure
* `IDENTIFICATION DIVISION` (`PROGRAM-ID`)
* `ENVIRONMENT DIVISION` (`INPUT-OUTPUT SECTION`, `FILE-CONTROL`, `SELECT ... ASSIGN TO`)
* `DATA DIVISION` (`FILE SECTION`, `WORKING-STORAGE SECTION`, `LINKAGE SECTION`, `SCREEN SECTION`)
* `PROCEDURE DIVISION` (with optional `USING` parameters, paragraphs, and inline statements)

### 2. Data Types & Memory Layout
* **Picture Clauses:** Alphanumeric (`PIC X(n)`), integer (`PIC 9(n)`), signed/unsigned fixed-point decimals (`PIC S9(n)V99`), and zero-suppressed edited numerics (`PIC Z(n)9.99`).
* **Explicit Signs:** `SIGN IS LEADING SEPARATE` and `SIGN IS TRAILING SEPARATE`.
* **Tables & Indexing:** `OCCURS n TIMES`, `INDEXED BY`, `SET idx TO n`, `SET idx UP/DOWN BY n`, and `SEARCH ... AT END ... WHEN ... END-SEARCH`.
* **Memory Overlays:** `REDEFINES` with automatic runtime synchronization between group records and underlying fields.
* **Condition Names:** Level `88` declarations with `IF cond-name`, `IF NOT cond-name`, and `SET cond-name TO TRUE`.
* **Initialization:** `VALUE` clauses (`SPACES`, `ZEROS`, numeric, decimal, and string literals) and `INITIALIZE` (automatically skipping `FILLER` items).

### 3. Arithmetic & Fixed-Point Precision
All numeric values are stored internally as scaled 64-bit integers (`long long`) to guarantee exact financial and decimal calculations without floating-point rounding drift:
* `ADD <operand> TO <target> [GIVING <dest>]`
* `SUBTRACT <operand> FROM <target> [GIVING <dest>]`
* `MULTIPLY <target> BY <operand> [GIVING <dest>]`
* `DIVIDE <operand> INTO <target> [GIVING <dest>]`
* `DIVIDE <target> BY <operand> GIVING <dest>`
* `COMPUTE <target> = <expression>` (supports `+`, `-`, `*`, `/`, and nested parentheses)

### 4. File I/O
* **Line Sequential Files (`ORGANIZATION IS LINE SEQUENTIAL`):**
  * `OPEN INPUT`, `OPEN OUTPUT`, `OPEN EXTEND`, `CLOSE`
  * `READ <file> AT END ... NOT AT END ... END-READ`
  * `WRITE <record>`
  * Optional `FILE STATUS` tracking (`"00"`, `"10"`, `"30"`, `"35"`, `"41"`, `"42"`)
* **Indexed Files (`ORGANIZATION IS INDEXED` via B-Tree runtime):**
  * `ACCESS MODE IS SEQUENTIAL`, `RANDOM`, or `DYNAMIC` with `RECORD KEY`
  * `OPEN I-O`, `WRITE`, `REWRITE`, `DELETE`, `READ` (random key lookup), `READ NEXT`, and `START` (`=`, `>`, `>=`) with `INVALID KEY` handling

### 5. Control Flow, Strings, Screen I/O & Subprograms
* **Conditionals & Loops:**
  * `IF ... ELSE ... END-IF` with `AND`, `OR`, parentheses, and relational operators (`=`, `>`, `<`, `>=`, `<=`, `<>`, `!=`)
  * `EVALUATE <var>` and `EVALUATE TRUE` with `WHEN` and `WHEN OTHER`
  * `PERFORM <paragraph>`, `PERFORM UNTIL`, `PERFORM VARYING`, and `PERFORM <n> TIMES`
* **String Manipulation:**
  * `STRING ... DELIMITED BY [SIZE | SPACE | literal] INTO <dest>`
  * `UNSTRING <src> DELIMITED BY [SPACES | literal] INTO <targets...>`
  * `INSPECT ... TALLYING` (`ALL`, `LEADING`, `FIRST`, `CHARACTERS`) and `INSPECT ... REPLACING`
* **Console & Screen Section:**
  * `DISPLAY` (with `WITH NO ADVANCING` and fixed-width column formatting)
  * `ACCEPT` (standard input, `SCREEN` forms, and system `DATE`, `DATE YYYYMMDD`, `TIME`, `DAY-OF-WEEK`)
  * `SCREEN SECTION` with `BLANK SCREEN`, `BOX`, labels, `USING` inputs, `FROM` outputs, and foreground/background colors
* **Subprograms:**
  * `CALL "<program>" [USING [BY REFERENCE | BY CONTENT] <args...>]`, `EXIT PROGRAM`, and `GOBACK`

---

## Building the Compiler

Ensure `bison`, `flex`, and `gcc` are installed, then compile `lincob-bin`:

```bash
bison -d cobol.y
flex cobol.l
gcc -Wall -Wextra -g -c cobol.tab.c -o cobol.tab.o
gcc -Wall -Wextra -g -c lex.yy.c -o lex.yy.o
gcc -Wall -Wextra -g -c ast.c -o ast.o
gcc -Wall -Wextra -g -c symtab.c -o symtab.o
gcc -Wall -Wextra -g -c preproc.c -o preproc.o
gcc -Wall -Wextra -g -o lincob-bin cobol.tab.o lex.yy.o ast.o symtab.o preproc.o
```

---

## Compiling & Running a COBOL Program

1. Translate a `.cob` file into C (`output.c`):
   ```bash
   ./lincob-bin program.cob
   ```
2. Compile the generated C file together with the LinCob runtime libraries (`cobol_btree.c`, `cobol_screen.c`, `cobol_string.c`):
   ```bash
   gcc -Wall -Wextra -O2 output.c cobol_btree.c cobol_screen.c cobol_string.c -o program
   ```
3. Run the resulting executable:
   ```bash
   ./program
   ```
