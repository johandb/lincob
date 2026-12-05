       IDENTIFICATION DIVISION.
       PROGRAM-ID. KLANTEN-BEHEER.
       ENVIRONMENT DIVISION.
       INPUT-OUTPUT SECTION.
       FILE-CONTROL.
           SELECT KLANT-BESTAND ASSIGN TO "klanten.dat"
               ORGANIZATION IS LINE SEQUENTIAL.
       DATA DIVISION.
       FILE SECTION.
       FD KLANT-BESTAND.
       01 KLANT-RECORD.
          05 KLANT-ID      PIC 9(4).
          05 KLANT-NAAM    PIC X(15).
       WORKING-STORAGE SECTION.
       01 WS-EOF           PIC X(1).
       PROCEDURE DIVISION.
           OPEN OUTPUT KLANT-BESTAND.
           MOVE 1001 TO KLANT-ID.
           MOVE "Jansen" TO KLANT-NAAM.
           WRITE KLANT-RECORD.
           MOVE 1002 TO KLANT-ID.
           MOVE "De Vries" TO KLANT-NAAM.
           WRITE KLANT-RECORD.
           CLOSE KLANT-BESTAND.

           MOVE "N" TO WS-EOF.
           OPEN INPUT KLANT-BESTAND.
           PERFORM UNTIL WS-EOF = "J"
               READ KLANT-BESTAND
                   AT END
                       MOVE "J" TO WS-EOF
                   NOT AT END
                       DISPLAY KLANT-ID
                       DISPLAY KLANT-NAAM
               END-READ
           END-PERFORM.
           CLOSE KLANT-BESTAND.
           STOP RUN.
