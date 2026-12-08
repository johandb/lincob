       IDENTIFICATION DIVISION.
       PROGRAM-ID. TEST-INVOER.

       DATA DIVISION.
       WORKING-STORAGE SECTION.
       01  WS-NAAM             PIC X(20).
       01  WS-GETAL            PIC 9(4).
       01  WS-BEDRAG           PIC 9(4)V99.

       PROCEDURE DIVISION.
           DISPLAY "Wat is je naam? " WITH NO ADVANCING.
           ACCEPT WS-NAAM.

           DISPLAY "Voer een geheel getal in: " WITH NO ADVANCING.
           ACCEPT WS-GETAL.

           DISPLAY "Voer een bedrag in (bijv. 12.50): " WITH NO ADVANCING.
           ACCEPT WS-BEDRAG.

           DISPLAY "Hallo " WS-NAAM ", getal = " WS-GETAL ", bedrag = " WS-BEDRAG.
           STOP RUN.
