       IDENTIFICATION DIVISION.
       PROGRAM-ID. MAINPROG.

       DATA DIVISION.
       WORKING-STORAGE SECTION.
       01 KLANT-RECORD.
          05 WS-KLANT-NAAM    PIC X(20) VALUE "JAN DE VRIES".
          05 WS-SALDO         PIC 9(5)  VALUE 100.

       PROCEDURE DIVISION.
           DISPLAY "--- Start hoofdprogramma ---".
           DISPLAY "Voor aanroep 1:".
           DISPLAY WS-KLANT-NAAM.
           DISPLAY WS-SALDO.
           
           INITIALIZE KLANT-RECORD.
           DISPLAY WS-KLANT-NAAM " : " WS-SALDO.

           CALL "SUBPROG" USING WS-KLANT-NAAM WS-SALDO.

           DISPLAY "Na aanroep 1:".
           DISPLAY WS-KLANT-NAAM.
           DISPLAY WS-SALDO.

           CALL "SUBPROG" USING BY CONTENT WS-KLANT-NAAM
                                BY REFERENCE WS-SALDO.

           DISPLAY "Na aanroep 2:".
           DISPLAY WS-KLANT-NAAM.
           DISPLAY WS-SALDO.
           STOP RUN.
