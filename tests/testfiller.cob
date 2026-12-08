       IDENTIFICATION DIVISION.
       PROGRAM-ID. TEST-FILLER.

       DATA DIVISION.
       WORKING-STORAGE SECTION.
       01  WS-PRINT-REGEL.
           05  FILLER          PIC X(7) VALUE "Klant: ".
           05  WS-KLANT-NAAM   PIC X(15) VALUE "De Vries".
           05  FILLER          PIC X(10) VALUE " | Saldo: ".
           05  WS-SALDO        PIC 9(4)V99 VALUE 125.50.

       PROCEDURE DIVISION.
           DISPLAY WS-PRINT-REGEL.
           STOP RUN.
