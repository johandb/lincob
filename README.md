# lincob — COBOL-85 naar C Compiler voor Linux

**lincob** is een lichte, snelle COBOL-85 compiler voor Linux die COBOL-broncode vertaalt naar standaard C-code en deze direct compileert naar een native executable met GCC.

---

## Kenmerken

### Programmastructuur & Modulariteit
- **Standaard COBOL-85 divisies:** `IDENTIFICATION DIVISION`, `ENVIRONMENT DIVISION`, `DATA DIVISION` en `PROCEDURE DIVISION`.
- **Copybooks (`COPY`):** Ondersteunt `.cpy`-bestanden, recursieve nesting, zoekpaden via `-I` en meerregelige `REPLACING ==oud== BY ==nieuw==`-clausules.
- **Subprogramma's (`CALL`):** Aanroepen van externe COBOL- of C-routines met `USING BY REFERENCE` en `BY CONTENT` in combinatie met de `LINKAGE SECTION`.
- **Paragrafen:** Gestructureerde code-indeling met `PERFORM <paragraaf>` en `GOBACK` / `EXIT PROGRAM`.

### Datatypes & Geheugenindeling
- **Numeriek & Alfanumeriek:** `PIC 9`, `PIC S9` (signed), `PIC 9V99` (vaste-komma decimalen), `PIC Z` (zero-suppression) en `PIC X`.
- **Groepsrecords & `FILLER`:** Hiërarchische records (`01`, `05`, etc.) en naamloze `FILLER`-velden.
- **`REDEFINES`:** Gedeelde geheugenweergaven met automatische synchronisatie tussen hoofd- en subvelden.
- **Tabellen (`OCCURS`):** Eendimensionale arrays met statische of variabele indexering en `INDEXED BY`.
- **88-level conditienamen:** Leesbare booleaanse vlaggen met `SET <conditie> TO TRUE`.

### Statements & Besturing
- **Datamanipulatie:** `MOVE` (inclusief `SPACES` en `ZEROS`), `INITIALIZE` (behoudt `FILLER`-waarden), `STRING`, `UNSTRING` en `INSPECT` (`TALLYING` & `REPLACING` met `ALL`, `LEADING`, `FIRST`, `CHARACTERS`).
- **Rekenen:** `ADD`, `SUBTRACT`, `MULTIPLY`, `DIVIDE` en `COMPUTE` met automatische decimale schaling.
- **Beslissingen & Lussen:** Geneste `IF ... ELSE ... END-IF`, `EVALUATE` / `EVALUATE TRUE`, `PERFORM UNTIL`, `PERFORM VARYING`, `PERFORM ... TIMES` en lineair zoeken met `SEARCH`.

### Invoer, Uitvoer & Bestanden
- **Terminal I/O:** `DISPLAY` met meerdere argumenten en `WITH NO ADVANCING`, `ACCEPT` vanaf toetsenbord en systeemdatum/tijd (`DATE`, `DATE YYYYMMDD`, `TIME`, `DAY-OF-WEEK`).
- **Terminal UI (`SCREEN SECTION`):** Tekstgebaseerde schermen met kaders (`BOX`), kleuren en invoervelden via `ncurses`.
- **Bestandsverwerking:**
  - `LINE SEQUENTIAL` bestanden (`OPEN`, `READ`, `WRITE`, `CLOSE`) met volledige `FILE STATUS`-ondersteuning (`00`, `10`, `30`, `35`, `41`, `42`).
  - `INDEXED` bestanden op basis van een ingebouwde B-Tree engine (`RANDOM` en `DYNAMIC` access, `START`, `READ NEXT`, `REWRITE`, `DELETE` en `INVALID KEY`).

---

## Vereisten

Zorg dat de volgende pakketten op je Linux-systeem zijn geïnstalleerd:
- `gcc`
- `flex`
- `bison`
- `make`
- `libncurses-dev`

Op Debian/Ubuntu installeer je deze met:
```bash
sudo apt update && sudo apt install build-essential flex bison libncurses-dev
```

---

## Bouwen van de compiler

Clone of open de projectmap en compileer `lincob` met `make`:
```bash
make
```
Dit genereert de compiler-binary (`cobolc-bin`). Zorg ervoor dat het wrapper-script uitvoerbaar is:
```bash
chmod +x cobolc
```

---

## Gebruik

Compileer een COBOL-programma naar een Linux-executable:
```bash
./cobolc programma.cob
./programma
```

### Command-line opties
```bash
./cobolc <hoofdbestand.cob> [subprog1.cob ...] [-I <cpy_map>] [-o <uitvoerbestand>] [--keep-c]
```

| Optie | Beschrijving |
| :--- | :--- |
| `-I <map>` | Voegt een extra zoekmap toe voor `.cpy` copybooks (standaard worden `.`, `./cpy` en `<compiler_dir>/cpy` doorzocht). |
| `-o <naam>` | Geeft het uitvoerbestand een aangepaste naam. |
| `--keep-c` | Bewaart de gegenereerde `.gen.c` tussenbestanden na compilatie. |

### Voorbeeld met subprogramma en copybooks
```bash
./cobolc hoofdprog.cob subprog.cob -I ./mijn-copybooks -o mijn-app
./mijn-app
```

---

## Voorbeeldprogramma

```cobol
       IDENTIFICATION DIVISION.
       PROGRAM-ID. HALLO-LINCOB.

       DATA DIVISION.
       WORKING-STORAGE SECTION.
       01  WS-NAAM             PIC X(20).
       01  WS-DATUM            PIC X(8).

       PROCEDURE DIVISION.
           ACCEPT WS-DATUM FROM DATE YYYYMMDD.
           DISPLAY "Wat is je naam? " WITH NO ADVANCING.
           ACCEPT WS-NAAM.
           DISPLAY "Hallo " WS-NAAM ", vandaag is het " WS-DATUM ".".
           STOP RUN.
```

---

## Projectstructuur

| Bestand | Beschrijving |
| :--- | :--- |
| `preprocessor.c` | Verwerkt fixed-format kolommen, commentaarregels en `COPY ... REPLACING`. |
| `cobol.l` | Flex lexer voor COBOL-85 keywords, literals en `PIC`-patronen. |
| `cobol.y` | Bison parser en grammaticaregels. |
| `ast.h` / `ast.c` | Abstract Syntax Tree en C-codegenerator. |
| `symtab.h` / `symtab.c` | Symbol table voor variabelen, records, `REDEFINES` en 88-level condities. |
| `cobol_btree.h` / `.c` | B-Tree runtime voor `INDEXED`-bestanden. |
| `cobol_screen.h` / `.c` | `ncurses` runtime voor de `SCREEN SECTION`. |
| `cobol_string.h` / `.c` | Runtime-hulpfuncties voor `STRING`, `UNSTRING` en `INSPECT`. |
| `cobolc` | Bash build-script dat COBOL-bestanden en C-runtimes samenvoegt tot één binary. |
