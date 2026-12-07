       IDENTIFICATION DIVISION.
       PROGRAM-ID. BESTAND-TEST.
       ENVIRONMENT DIVISION.
       INPUT-OUTPUT SECTION.
       FILE-CONTROL.
           SELECT MIJN-BESTAND ASSIGN TO "uitvoer.txt"
               ORGANIZATION IS LINE SEQUENTIAL.
       DATA DIVISION.
       FILE SECTION.
       FD MIJN-BESTAND.
       01 MIJN-RECORD PIC X(40).
       PROCEDURE DIVISION.
           OPEN OUTPUT MIJN-BESTAND.
           MOVE "Eerste regel in het bestand" TO MIJN-RECORD.
           WRITE MIJN-RECORD.
           MOVE "Tweede regel in het bestand" TO MIJN-RECORD.
           WRITE MIJN-RECORD.
           CLOSE MIJN-BESTAND.
           DISPLAY "Klaar met schrijven!".
           STOP RUN.

