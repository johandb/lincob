       IDENTIFICATION DIVISION.
       PROGRAM-ID. UITGEBREID-TEST.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       01 WS-SALDO     PIC S9(4)V99 VALUE -50.25.
       01 WS-BONUS     PIC 9(3)V99  VALUE 100.00.
       01 WS-STATUS    PIC X(10)    VALUE "ACTIEF".
       PROCEDURE DIVISION.
           DISPLAY WS-SALDO.
           ADD 25 TO WS-SALDO.
           SUBTRACT 10 FROM WS-SALDO.
           MULTIPLY WS-SALDO BY 2.
           DIVIDE 2 INTO WS-SALDO.
           DISPLAY WS-SALDO.

           IF WS-SALDO < 0 AND WS-STATUS = "ACTIEF"
               DISPLAY "Negatief saldo op actieve rekening"
           END-IF.
           STOP RUN.
