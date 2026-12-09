       IDENTIFICATION DIVISION.
       PROGRAM-ID. VAR-OPS-TEST.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       01 WS-A PIC 9(3).
       01 WS-B PIC 9(3).
       01 WS-STATUS PIC X(10).
       01 WS-KOPIE PIC X(10).
       01 WS-GETAL PIC ZZZ9.
       PROCEDURE DIVISION.
           MOVE 10 TO WS-A.
           MOVE WS-A TO WS-B.
           MOVE 10 TO WS-GETAL.
           DISPLAY WS-GETAL.
           ADD 5 TO WS-B.
           IF WS-B > WS-A
               DISPLAY "WS-B is groter dan WS-A"
           END-IF.
           MOVE "ACTIEF" TO WS-STATUS.
           MOVE WS-STATUS TO WS-KOPIE.
           IF WS-KOPIE = "ACTIEF"
               DISPLAY WS-KOPIE
           END-IF.
           STOP RUN.                                                    

