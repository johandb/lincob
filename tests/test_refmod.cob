       IDENTIFICATION DIVISION.
       PROGRAM-ID. TEST-REFMOD.

       DATA DIVISION.
       WORKING-STORAGE SECTION.
       01 WS-DATUM             PIC X(8)  VALUE "20261209".
       01 WS-JAAR              PIC X(4)  VALUE SPACES.
       01 WS-MAAND             PIC X(2)  VALUE SPACES.
       01 WS-DAG               PIC X(2)  VALUE SPACES.

       01 WS-REGEL             PIC X(20) VALUE "HALLO WERELD        ".
       01 WS-NAAM              PIC X(12) VALUE "JAN DE VRIES".
       01 WS-INITIAAL-NAAM     PIC X(20) VALUE SPACES.

       01 WS-POS               PIC 9(2)  VALUE 7.
       01 WS-LEN               PIC 9(2)  VALUE 6.

       PROCEDURE DIVISION.
           DISPLAY "=== START TEST REFERENCE MODIFICATION ===".

      * 1. Substrings uitlezen met vaste getallen (MOVE & DISPLAY)
           MOVE WS-DATUM(1:4) TO WS-JAAR.
           MOVE WS-DATUM(5:2) TO WS-MAAND.
           MOVE WS-DATUM(7:2) TO WS-DAG.
           DISPLAY "Datum gesplitst: " WS-DAG "-" WS-MAAND "-" WS-JAAR.

      * 2. Variabele startpositie en lengte
           DISPLAY "Variabel bereik (7:6): [" WS-REGEL(WS-POS:WS-LEN) "]".

      * 3. Weggelaten lengte: VAR(start:) tot einde van veld
           DISPLAY "Vanaf positie 7 tot eind: [" WS-REGEL(7:) "]".

      * 4. Schrijven naar een substring (rest van veld blijft behouden)
           MOVE "COBOL " TO WS-REGEL(7:6).
           DISPLAY "Na overschrijven (7:6): [" WS-REGEL "]".

      * 5. Vergelijken in IF-statement (beide kanten met refmod)
           IF WS-DATUM(1:2) = "20" AND WS-REGEL(1:5) = "HALLO"
               DISPLAY "IF-test 1 geslaagd: eeuw en groet kloppen!"
           ELSE
               DISPLAY "IF-test 1 MISLUKT!"
           END-IF.

           IF WS-DATUM(5:2) = WS-MAAND
               DISPLAY "IF-test 2 geslaagd: maand komt overeen!"
           ELSE
               DISPLAY "IF-test 2 MISLUKT!"
           END-IF.

      * 6. Gebruik binnen STRING-statement
           STRING WS-NAAM(1:1) ". " WS-NAAM(8:5)
               DELIMITED BY SIZE
               INTO WS-INITIAAL-NAAM.
           DISPLAY "Samengevoegde naam: [" WS-INITIAAL-NAAM "]".

      * 7. Deel van een veld wissen met SPACES
           MOVE SPACES TO WS-REGEL(1:6).
           DISPLAY "Na wissen (1:6): [" WS-REGEL "]".

           DISPLAY "=== EINDE TEST ===".
           STOP RUN.
