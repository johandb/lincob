       IDENTIFICATION DIVISION.
       PROGRAM-ID. TEST-INSPECT.

       DATA DIVISION.
       WORKING-STORAGE SECTION.
       01  WS-PERSOON.
           05  WS-ID           PIC 9(4) VALUE 9999.
           05  WS-NAAM         PIC X(20) VALUE "Oude Naam".
           05  WS-SALDO        PIC 9(4)V99 VALUE 123.45.

       01  WS-TEKST            PIC X(30) VALUE "bananen en ananassen".
       01  WS-DATUM            PIC X(10) VALUE "08-12-2026".
       01  WS-CODE             PIC X(10) VALUE "0000123045".
       01  WS-TELLER           PIC 9(4) VALUE 0.

       PROCEDURE DIVISION.
           DISPLAY "=== 1. TEST INITIALIZE ===".
           DISPLAY "Voor INITIALIZE : " WS-ID " | " WS-NAAM " | " WS-SALDO.
           INITIALIZE WS-PERSOON.
           DISPLAY "Na INITIALIZE   : " WS-ID " | '" WS-NAAM "' | " WS-SALDO.

           DISPLAY "=== 2. TEST INSPECT TALLYING ===".
           INSPECT WS-TEKST TALLYING WS-TELLER FOR ALL "a".
           DISPLAY "Aantal 'a' in tekst : " WS-TELLER.

           INITIALIZE WS-TELLER.
           INSPECT WS-TEKST TALLYING WS-TELLER FOR CHARACTERS.
           DISPLAY "Aantal tekens totaal: " WS-TELLER.

           INITIALIZE WS-TELLER.
           INSPECT WS-CODE TALLYING WS-TELLER FOR LEADING "0".
           DISPLAY "Aantal voorloopnullen: " WS-TELLER.

           DISPLAY "=== 3. TEST INSPECT REPLACING ===".
           INSPECT WS-DATUM REPLACING ALL "-" BY "/".
           DISPLAY "Datum na ALL '-' -> '/'    : " WS-DATUM.

           INSPECT WS-CODE REPLACING LEADING "0" BY " ".
           DISPLAY "Code na LEADING '0' -> ' ' : '" WS-CODE "'".

           INSPECT WS-TEKST REPLACING FIRST "an" BY "AN".
           DISPLAY "Tekst na FIRST 'an' -> 'AN': " WS-TEKST.

           STOP RUN.
