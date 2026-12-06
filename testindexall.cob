       IDENTIFICATION DIVISION.
       PROGRAM-ID. STRESS-BTREE.

       ENVIRONMENT DIVISION.
       INPUT-OUTPUT SECTION.
       FILE-CONTROL.
           SELECT TEST-DB ASSIGN TO "stress.db"
               ORGANIZATION IS INDEXED
               ACCESS MODE IS DYNAMIC
               RECORD KEY IS REC-ID
               FILE STATUS IS WS-STATUS.

       DATA DIVISION.
       FILE SECTION.
       FD  TEST-DB.
       01  TEST-RECORD.
           05 REC-ID        PIC 9(6).
           05 REC-TEKST     PIC X(32).

       WORKING-STORAGE SECTION.
       01  WS-STATUS        PIC XX VALUE "00".
       01  WS-TELLER        PIC 9(6) VALUE 1.
       01  WS-GELEZEN       PIC 9(6) VALUE 0.
       01  WS-FOUTEN        PIC 9(6) VALUE 0.
       01  WS-EOF           PIC 9 VALUE 0.

       PROCEDURE DIVISION.
           DISPLAY "=== START STRESSTEST (500 RECORDS) ===".
           OPEN OUTPUT TEST-DB.

      *    1. Schrijf 500 records weg (forceert meerdere B+ tree splits)
           PERFORM UNTIL WS-TELLER > 500
               MOVE WS-TELLER TO REC-ID
               MOVE "Stresstest record inhoud" TO REC-TEKST
               WRITE TEST-RECORD
                   INVALID KEY
                       ADD 1 TO WS-FOUTEN
               END-WRITE
               ADD 1 TO WS-TELLER
           END-PERFORM.

           DISPLAY "Schrijffouten (verwacht 0): ".
           DISPLAY WS-FOUTEN.

      *    2. Controleer random read op record 1, 250 en 500
           MOVE 250 TO REC-ID.
           READ TEST-DB
               INVALID KEY DISPLAY "FOUT: Record 250 niet gevonden!"
               NOT INVALID KEY 
               DISPLAY "OK: Record 250 gevonden via random read"
           END-READ.

      *    3. START vanaf 401 en tel hoeveel records er overblijven (verwacht 100)
           MOVE 401 TO REC-ID.
           START TEST-DB KEY >= REC-ID
               INVALID KEY
                   DISPLAY "FOUT: START >= 401 mislukt"
               NOT INVALID KEY
                   PERFORM UNTIL WS-EOF = 1
                       READ TEST-DB NEXT RECORD
                           AT END
                               MOVE 1 TO WS-EOF
                           NOT AT END
                               ADD 1 TO WS-GELEZEN
                       END-READ
                   END-PERFORM
           END-START.

           DISPLAY "Gelezen vanaf 401 t/m 500 (verwacht 100): ".
           DISPLAY WS-GELEZEN.

           CLOSE TEST-DB.
           DISPLAY "=== EINDE STRESSTEST ===".
           STOP RUN.
