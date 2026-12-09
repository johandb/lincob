       IDENTIFICATION DIVISION.
       PROGRAM-ID. TEST-GROEPS-OCCURS.

       DATA DIVISION.
       WORKING-STORAGE SECTION.
      * 1. Een 01-tabel met OCCURS en INDEXED BY
       01 KLANT-TABEL OCCURS 5 TIMES INDEXED BY K-IDX.
          05 KLANT-NR        PIC 9(4).
          05 KLANT-NAAM      PIC X(15).
          05 KLANT-SALDO     PIC 9(5)V99.

      * 2. Een geneste 05-groep met OCCURS binnen een 01-record
       01 FACTUUR-RECORD.
          05 FACTUUR-NR      PIC 9(6) VALUE 202601.
          05 FACTUUR-REGEL   OCCURS 3 TIMES.
             10 ART-CODE     PIC X(6).
             10 ART-AANTAL   PIC 9(2).
             10 ART-PRIJS    PIC 9(4)V99.
          05 FACTUUR-TOTAAL  PIC 9(6)V99 VALUE 0.

       01 WS-I               PIC 9(2) VALUE 1.
       01 WS-REGEL-BEDRAG    PIC 9(6)V99 VALUE 0.

       PROCEDURE DIVISION.
           DISPLAY "=== START TEST GROEPS-OCCURS ===".

      * --- DEEL 1: 01-tabel vullen en uitlezen ---
           INITIALIZE KLANT-TABEL.

           MOVE 1001 TO KLANT-NR(1).
           MOVE "JANSSEN" TO KLANT-NAAM(1).
           MOVE 250.50 TO KLANT-SALDO(1).

           MOVE 1002 TO KLANT-NR(2).
           MOVE "DE VRIES" TO KLANT-NAAM(2).
           MOVE 1499.95 TO KLANT-SALDO(2).

           MOVE 1003 TO KLANT-NR(3).
           MOVE "BAKKER" TO KLANT-NAAM(3).
           MOVE 75.00 TO KLANT-SALDO(3).

      * Kopieer rij 2 naar rij 4 als volledige groepsrij
           MOVE KLANT-TABEL(2) TO KLANT-TABEL(4).
           MOVE 1004 TO KLANT-NR(4).

           DISPLAY "--- Klantenlijst ---".
           PERFORM VARYING WS-I FROM 1 BY 1 UNTIL WS-I > 4
               DISPLAY "Rij " WS-I ": " KLANT-NR(WS-I) " - "
                       KLANT-NAAM(WS-I) " - EUR " KLANT-SALDO(WS-I)
           END-PERFORM.

      * --- DEEL 2: SEARCH op de 01 groeps-tabel ---
           SET K-IDX TO 1.
           SEARCH KLANT-TABEL
               AT END
                   DISPLAY "Klant 1003 niet gevonden!"
               WHEN KLANT-NR(K-IDX) = 1003
                   DISPLAY "SEARCH resultaat: " KLANT-NAAM(K-IDX)
                           " (saldo: " KLANT-SALDO(K-IDX) ")"
           END-SEARCH.

      * --- DEEL 3: Geneste 05-groep binnen 01-record ---
           MOVE "ART-01" TO ART-CODE(1).
           MOVE 2        TO ART-AANTAL(1).
           MOVE 19.95    TO ART-PRIJS(1).

           MOVE "ART-02" TO ART-CODE(2).
           MOVE 5        TO ART-AANTAL(2).
           MOVE 4.50     TO ART-PRIJS(2).

           MOVE "ART-03" TO ART-CODE(3).
           MOVE 1        TO ART-AANTAL(3).
           MOVE 99.00    TO ART-PRIJS(3).


      * Wis regel 3 om INITIALIZE op één groepsrij te testen
           INITIALIZE FACTUUR-REGEL(3).

           DISPLAY "--- Factuur " FACTUUR-NR " ---".
           PERFORM VARYING WS-I FROM 1 BY 1 UNTIL WS-I > 3
               COMPUTE WS-REGEL-BEDRAG = ART-AANTAL(WS-I) * ART-PRIJS(WS-I)
               ADD WS-REGEL-BEDRAG TO FACTUUR-TOTAAL
               DISPLAY "Regel " WS-I ": " ART-CODE(WS-I)
                       " x " ART-AANTAL(WS-I) " = " WS-REGEL-BEDRAG
           END-PERFORM.

           DISPLAY "Totaal factuur: " FACTUUR-TOTAAL.
           DISPLAY "=== EINDE TEST ===".
           STOP RUN.
