       IDENTIFICATION DIVISION.
       PROGRAM-ID. TEST-COPY.

       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "klant-rec.cpy"
           REPLACING ==:PREFIX:== BY ==WS==
                     ==SPACES==   BY =="Onbekend"==.

       COPY "klant-rec.cpy"
           REPLACING ==:PREFIX:== BY ==BACKUP==.

       PROCEDURE DIVISION.
           MOVE 1042 TO WS-KLANT-ID.
           MOVE "Jansen" TO WS-KLANT-NAAM.
           MOVE 250.75 TO WS-SALDO.

           MOVE WS-KLANT-RECORD TO BACKUP-KLANT-RECORD.

           COPY toon-klant.

           DISPLAY "Naam: " WITH NO ADVANCING.
           DISPLAY WS-KLANT-NAAM.

           DISPLAY "Backup naam: " BACKUP-KLANT-NAAM.
           STOP RUN.
