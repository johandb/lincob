       IDENTIFICATION DIVISION.
       PROGRAM-ID. TEST-FILESTATUS.

       ENVIRONMENT DIVISION.
       INPUT-OUTPUT SECTION.
       FILE-CONTROL.
           SELECT KLANT-BESTAND ASSIGN TO "klanten.txt"
               ORGANIZATION IS LINE SEQUENTIAL
               FILE STATUS IS WS-FILE-STATUS.

       DATA DIVISION.
       FILE SECTION.
       FD  KLANT-BESTAND.
       01  KLANT-REGEL         PIC X(50).

       WORKING-STORAGE SECTION.
       01  WS-FILE-STATUS      PIC XX VALUE "00".

       PROCEDURE DIVISION.
           OPEN INPUT KLANT-BESTAND.
           IF WS-FILE-STATUS = "35"
               DISPLAY "Bestand klanten.txt bestaat niet!"
               STOP RUN
           END-IF.

           READ KLANT-BESTAND.
           PERFORM UNTIL WS-FILE-STATUS = "10"
               DISPLAY "Gelezen: " KLANT-REGEL
               READ KLANT-BESTAND
           END-PERFORM.

           CLOSE KLANT-BESTAND.
           STOP RUN.
