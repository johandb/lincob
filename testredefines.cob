       IDENTIFICATION DIVISION.
       PROGRAM-ID. TEST-REDEFINES.

       DATA DIVISION.
       WORKING-STORAGE SECTION.
       01  WS-DATUM-STR        PIC X(8).
       01  WS-DATUM-DELEN REDEFINES WS-DATUM-STR.
           05  WS-JAAR         PIC X(4).
           05  WS-MAAND        PIC X(2).
           05  WS-DAG          PIC X(2).

       PROCEDURE DIVISION.
           ACCEPT WS-DATUM-STR FROM DATE YYYYMMDD.
           DISPLAY "Volledig : " WS-DATUM-STR.
           DISPLAY "Jaar     : " WS-JAAR.
           DISPLAY "Maand    : " WS-MAAND.
           DISPLAY "Dag      : " WS-DAG.

           MOVE "2030" TO WS-JAAR.
           DISPLAY "Aangepast: " WS-DATUM-STR.
           STOP RUN.
