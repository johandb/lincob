       IDENTIFICATION DIVISION.
       PROGRAM-ID. MASTER-TEST.

       ENVIRONMENT DIVISION.
       INPUT-OUTPUT SECTION.
       FILE-CONTROL.
           SELECT LOG-BESTAND ASSIGN TO "master-test.log"
               ORGANIZATION IS LINE SEQUENTIAL
               FILE STATUS IS WS-FILE-STATUS.

       DATA DIVISION.
       FILE SECTION.
       FD  LOG-BESTAND.
       01  LOG-REGEL               PIC X(60).

       WORKING-STORAGE SECTION.
       01  WS-FILE-STATUS          PIC XX VALUE "00".
           88  FS-OK               VALUE "00".
           88  FS-EOF              VALUE "10".

       01  WS-SYSTEEM-DATUM        PIC X(8).
       01  WS-DATUM-DELEN REDEFINES WS-SYSTEEM-DATUM.
           05  WS-JAAR             PIC X(4).
           05  WS-MAAND            PIC X(2).
           05  WS-DAG              PIC X(2).
       01  WS-SYSTEEM-TIJD         PIC 9(8).

       01  WS-FACTUUR-REGEL.
           05  FILLER              PIC X(9) VALUE "Factuur: ".
           05  WS-KLANT-NAAM       PIC X(15) VALUE SPACES.
           05  FILLER              PIC X(11) VALUE " | Totaal: ".
           05  WS-TOTAAL-BEDRAG    PIC 9(4)V99 VALUE 0.

       01  WS-PRODUCT-TABEL.
           05  WS-PRODUCT          PIC X(12) OCCURS 4 TIMES INDEXED BY WS-IDX.

       01  WS-ZOEK-PRODUCT         PIC X(12) VALUE "Toetsenbord".
       01  WS-TELLER               PIC 9(2) VALUE 0.
       01  WS-AANTAL               PIC 9(3) VALUE 3.
       01  WS-STUKPRIJS            PIC 9(3)V99 VALUE 49.95.
       01  WS-KORTING-PCT          PIC 9(2) VALUE 10.
       01  WS-STATUS-VLAG          PIC X(1) VALUE "N".
           88  IS-VERWERKT         VALUE "J".
           88  NIET-VERWERKT       VALUE "N".

       01  WS-VOLLEDIGE-NAAM       PIC X(25) VALUE "Jan de Vries".
       01  WS-VOORNAAM             PIC X(10).
       01  WS-TUSSENVOEGSEL        PIC X(5).
       01  WS-ACHTERNAAM           PIC X(15).
       01  WS-AANTAL-E             PIC 9(2) VALUE 0.
       01  WS-SAMENVATTING         PIC X(60).

       PROCEDURE DIVISION.
       HOOFD-PROGRAMMA.
           PERFORM STAP-1-DATUM-TIJD.
           PERFORM STAP-2-TABEL-EN-SEARCH.
           PERFORM STAP-3-TEKST-BEWERKING.
           PERFORM STAP-4-REKENEN-EN-BESLISSEN.
           PERFORM STAP-5-BESTAND-SCHRIJVEN-LEZEN.
           PERFORM STAP-6-INITIALIZE-CHECK.
           DISPLAY "=== ALLE TESTS SUCCESVOL AFGEROND ===".
           STOP RUN.

       STAP-1-DATUM-TIJD.
           DISPLAY "--- 1. Datum, Tijd & REDEFINES ---".
           ACCEPT WS-SYSTEEM-DATUM FROM DATE YYYYMMDD.
           ACCEPT WS-SYSTEEM-TIJD  FROM TIME.
           DISPLAY "Datum (JJJJMMDD): " WS-SYSTEEM-DATUM.
           DISPLAY "Geformatteerd   : " WS-DAG "-" WS-MAAND "-" WS-JAAR.
           DISPLAY "Systeemtijd     : " WS-SYSTEEM-TIJD.

       STAP-2-TABEL-EN-SEARCH.
           DISPLAY "--- 2. Tabellen (OCCURS) & SEARCH ---".
           MOVE "Monitor"     TO WS-PRODUCT(1).
           MOVE "Muis"        TO WS-PRODUCT(2).
           MOVE "Toetsenbord" TO WS-PRODUCT(3).
           MOVE "Webcam"      TO WS-PRODUCT(4).

           PERFORM VARYING WS-TELLER FROM 1 BY 1 UNTIL WS-TELLER > 4
               DISPLAY "Product " WS-TELLER ": " WS-PRODUCT(WS-TELLER)
           END-PERFORM.

           SET WS-IDX TO 1.
           SEARCH WS-PRODUCT
               AT END
                   DISPLAY "Product niet gevonden!"
               WHEN WS-PRODUCT(WS-IDX) = WS-ZOEK-PRODUCT
                   DISPLAY "Gevonden via SEARCH: " WS-PRODUCT(WS-IDX) " op plek " WS-IDX
           END-SEARCH.

       STAP-3-TEKST-BEWERKING.
           DISPLAY "--- 3. UNSTRING, INSPECT & STRING ---".
           UNSTRING WS-VOLLEDIGE-NAAM DELIMITED BY SPACES
               INTO WS-VOORNAAM WS-TUSSENVOEGSEL WS-ACHTERNAAM
           END-UNSTRING.
           DISPLAY "Voornaam: " WS-VOORNAAM " | Achternaam: " WS-ACHTERNAAM.

           INSPECT WS-VOLLEDIGE-NAAM TALLYING WS-AANTAL-E FOR ALL "e".
           DISPLAY "Aantal keer letter 'e' in naam: " WS-AANTAL-E.

           INSPECT WS-VOLLEDIGE-NAAM REPLACING ALL " " BY "_".
           DISPLAY "Naam met underscores: " WS-VOLLEDIGE-NAAM.

           STRING WS-ACHTERNAAM DELIMITED BY SPACES
                  ", "          DELIMITED BY SIZE
                  WS-VOORNAAM   DELIMITED BY SPACES
                  INTO WS-SAMENVATTING
           END-STRING.
           DISPLAY "Samengevoegd: " WS-SAMENVATTING.

       STAP-4-REKENEN-EN-BESLISSEN.
           DISPLAY "--- 4. COMPUTE, EVALUATE, Geneste IF & 88-level ---".
           MOVE "De Vries" TO WS-KLANT-NAAM.
           COMPUTE WS-TOTAAL-BEDRAG = WS-AANTAL * WS-STUKPRIJS.

           EVALUATE TRUE
               WHEN WS-TOTAAL-BEDRAG > 100
                   DISPLAY "Grote order (> 100): 10% korting toegepast."
                   COMPUTE WS-TOTAAL-BEDRAG = WS-TOTAAL-BEDRAG - (WS-TOTAAL-BEDRAG * WS-KORTING-PCT / 100)
               WHEN OTHER
                   DISPLAY "Standaard order: geen extra korting."
           END-EVALUATE.

           IF NIET-VERWERKT
               IF WS-TOTAAL-BEDRAG > 0
                   SET IS-VERWERKT TO TRUE
                   DISPLAY "Status omgezet naar VERWERKT."
               END-IF
           END-IF.

           DISPLAY WS-FACTUUR-REGEL.

       STAP-5-BESTAND-SCHRIJVEN-LEZEN.
           DISPLAY "--- 5. Bestand I/O & FILE STATUS ---".
           OPEN OUTPUT LOG-BESTAND.
           MOVE "Regel 1: Start verwerking" TO LOG-REGEL.
           WRITE LOG-REGEL.
           MOVE "Regel 2: Factuur verwerkt" TO LOG-REGEL.
           WRITE LOG-REGEL.
           CLOSE LOG-BESTAND.

           OPEN INPUT LOG-BESTAND.
           READ LOG-BESTAND.
           PERFORM UNTIL FS-EOF
               DISPLAY "Uit bestand gelezen: " LOG-REGEL
               READ LOG-BESTAND
           END-PERFORM.
           CLOSE LOG-BESTAND.

       STAP-6-INITIALIZE-CHECK.
           DISPLAY "--- 6. INITIALIZE & PERFORM TIMES ---".
           INITIALIZE WS-FACTUUR-REGEL.
           DISPLAY "Na INITIALIZE -> '" WS-FACTUUR-REGEL "'".
           PERFORM 2 TIMES
               DISPLAY "Herhaling via PERFORM 2 TIMES"
           END-PERFORM.
