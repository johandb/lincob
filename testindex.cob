       IDENTIFICATION DIVISION.
       PROGRAM-ID. TEST-INDEXED.

       ENVIRONMENT DIVISION.
       INPUT-OUTPUT SECTION.
       FILE-CONTROL.
           SELECT KLANT-BESTAND ASSIGN TO "klanten.db"
               ORGANIZATION IS INDEXED
               ACCESS MODE IS DYNAMIC
               RECORD KEY IS KLANT-ID
               FILE STATUS IS WS-STATUS.

       DATA DIVISION.
       FILE SECTION.
       FD  KLANT-BESTAND.
       01  KLANT-RECORD.
           05 KLANT-ID      PIC 9(5).
           05 KLANT-NAAM    PIC X(20).

       WORKING-STORAGE SECTION.
       01  WS-STATUS        PIC X(2) VALUE "00".
       01  WS-EOF           PIC 9(1) VALUE 0.

       PROCEDURE DIVISION.
           DISPLAY "=== START TEST INDEXED FILE ===".
           OPEN I-O KLANT-BESTAND.

      *    1. RECORDS SCHRIJVEN (WRITE)
           MOVE 10030 TO KLANT-ID.
           MOVE "De Vries" TO KLANT-NAAM.
           WRITE KLANT-RECORD
               INVALID KEY DISPLAY "FOUT bij schrijven 10030"
               NOT INVALID KEY DISPLAY "Geschreven: 10030 De Vries"
           END-WRITE.

           MOVE 10010 TO KLANT-ID.
           MOVE "Jansen" TO KLANT-NAAM.
           WRITE KLANT-RECORD
               INVALID KEY DISPLAY "FOUT bij schrijven 10010"
               NOT INVALID KEY DISPLAY "Geschreven: 10010 Jansen"
           END-WRITE.

           MOVE 10020 TO KLANT-ID.
           MOVE "Bakker" TO KLANT-NAAM.
           WRITE KLANT-RECORD
               INVALID KEY DISPLAY "FOUT bij schrijven 10020"
               NOT INVALID KEY DISPLAY "Geschreven: 10020 Bakker"
           END-WRITE.

      *    Test dubbele sleutel (moet INVALID KEY triggeren)
           MOVE 10010 TO KLANT-ID.
           MOVE "Dubbel" TO KLANT-NAAM.
           WRITE KLANT-RECORD
               INVALID KEY DISPLAY "OK: Dubbele sleutel 10010 geweigerd"
               NOT INVALID 
               KEY DISPLAY "FOUT: Dubbele sleutel toegestaan"
           END-WRITE.

      *    2. RANDOM READ & REWRITE
           MOVE 10020 TO KLANT-ID.
           READ KLANT-BESTAND
               INVALID KEY
                   DISPLAY "FOUT: 10020 niet gevonden"
               NOT INVALID KEY
                   DISPLAY "Gevonden (Random): "
                   DISPLAY KLANT-NAAM
                   MOVE "Bakker-Nieuw" TO KLANT-NAAM
                   REWRITE KLANT-RECORD
                       INVALID KEY DISPLAY "FOUT bij REWRITE 10020"
                       NOT INVALID KEY 
                       DISPLAY "Bijgewerkt: 10020 Bakker-Nieuw"
                   END-REWRITE
           END-READ.

      *    3. DELETE RECORD
           MOVE 10010 TO KLANT-ID.
           DELETE KLANT-BESTAND RECORD
               INVALID KEY DISPLAY "FOUT bij verwijderen 10010"
               NOT INVALID KEY DISPLAY "Verwijderd: 10010"
           END-DELETE.

      *    4. START & SEQUENTIAL READ (NEXT)
           DISPLAY "--- Sequentieel lezen vanaf 10015 ---".
           MOVE 10015 TO KLANT-ID.
           START KLANT-BESTAND KEY >= KLANT-ID
               INVALID KEY
                   DISPLAY "Geen records gevonden >= 10015"
               NOT INVALID KEY
                   MOVE 0 TO WS-EOF
                   PERFORM UNTIL WS-EOF = 1
                       READ KLANT-BESTAND NEXT RECORD
                           AT END
                               MOVE 1 TO WS-EOF
                           NOT AT END
                               DISPLAY KLANT-ID
                               DISPLAY KLANT-NAAM
                       END-READ
                   END-PERFORM
           END-START.

           CLOSE KLANT-BESTAND.
           DISPLAY "=== EINDE TEST ===".
           STOP RUN.
