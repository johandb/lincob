       IDENTIFICATION DIVISION.
       PROGRAM-ID. TEST-BTREE.

       ENVIRONMENT DIVISION.
       INPUT-OUTPUT SECTION.
       FILE-CONTROL.
           SELECT TEST-FILE ASSIGN TO "test_btree.dat"
               ORGANIZATION IS INDEXED
               ACCESS MODE IS DYNAMIC
               RECORD KEY IS T-ID
               FILE STATUS IS WS-STATUS.

       DATA DIVISION.
       FILE SECTION.
       FD TEST-FILE.
       01 TEST-REC.
          05 T-ID               PIC 9(4).
          05 T-OMSCHRIJVING     PIC X(20).

       WORKING-STORAGE SECTION.
       01 WS-STATUS             PIC X(2) VALUE SPACES.
       01 WS-I                  PIC 9(4) VALUE 0.
       01 WS-TELLER             PIC 9(2) VALUE 0.
       01 WS-EOF                PIC 9(1) VALUE 0.       

       PROCEDURE DIVISION.
           DISPLAY "=== 1. VULLEN VAN B-TREE (250 RECORDS) ===".
           OPEN OUTPUT TEST-FILE.
           PERFORM VARYING WS-I FROM 1 BY 1 UNTIL WS-I > 250
               MOVE WS-I TO T-ID
               MOVE "Record nummer" TO T-OMSCHRIJVING
               WRITE TEST-REC
                   INVALID KEY
                       DISPLAY "Fout bij schrijven van ID: " T-ID
               END-WRITE
           END-PERFORM.           CLOSE TEST-FILE.
           DISPLAY "Klaar met schrijven. Status: " WS-STATUS.

           OPEN INPUT TEST-FILE.

           DISPLAY " ".
           DISPLAY "=== 2. TEST START <= 9999 + 5x READ PREVIOUS ===".
           MOVE 9999 TO T-ID.
           MOVE 0 TO WS-EOF.
           MOVE 0 TO WS-TELLER.
           START TEST-FILE KEY <= T-ID
               INVALID KEY
                   DISPLAY "START <= 9999 mislukt! Status: " WS-STATUS
               NOT INVALID KEY
                   PERFORM UNTIL WS-EOF = 1 OR WS-TELLER >= 5
                       READ TEST-FILE PREVIOUS RECORD
                           AT END
                               MOVE 1 TO WS-EOF
                           NOT AT END
                               ADD 1 TO WS-TELLER
                               DISPLAY "  PREV: " T-ID " -> " T-OMSCHRIJVING
                       END-READ
                   END-PERFORM
           END-START.

           DISPLAY " ".
           DISPLAY "=== 3. TEST START < 105 + 5x READ PREVIOUS ===".
           MOVE 105 TO T-ID.
           MOVE 0 TO WS-EOF.
           MOVE 0 TO WS-TELLER.
           START TEST-FILE KEY < T-ID
               INVALID KEY
                   DISPLAY "START < 105 mislukt! Status: " WS-STATUS
               NOT INVALID KEY
                   PERFORM UNTIL WS-EOF = 1 OR WS-TELLER >= 5
                       READ TEST-FILE PREVIOUS RECORD
                           AT END
                               MOVE 1 TO WS-EOF
                           NOT AT END
                               ADD 1 TO WS-TELLER
                               DISPLAY "  PREV (<105): " T-ID " -> " T-OMSCHRIJVING
                       END-READ
                   END-PERFORM
           END-START.

           DISPLAY " ".
           DISPLAY "=== 4. RICHTING WISSELEN: 3x READ NEXT ===".
           MOVE 0 TO WS-EOF.
           MOVE 0 TO WS-TELLER.
           PERFORM UNTIL WS-EOF = 1 OR WS-TELLER >= 3
               READ TEST-FILE NEXT RECORD
                   AT END
                       MOVE 1 TO WS-EOF
                   NOT AT END
                       ADD 1 TO WS-TELLER
                       DISPLAY "  NEXT: " T-ID " -> " T-OMSCHRIJVING
               END-READ
           END-PERFORM.

           CLOSE TEST-FILE.
           STOP RUN.
