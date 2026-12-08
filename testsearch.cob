       IDENTIFICATION DIVISION.
       PROGRAM-ID. TEST-SEARCH.

       DATA DIVISION.
       WORKING-STORAGE SECTION.
       01  WS-LANDEN-TABEL.
           05  WS-LAND         PIC X(15) OCCURS 4 TIMES INDEXED BY WS-IDX.

       01  WS-ZOEK-LAND        PIC X(15) VALUE "Belgie".

       PROCEDURE DIVISION.
           MOVE "Nederland" TO WS-LAND(1).
           MOVE "Duitsland" TO WS-LAND(2).
           MOVE "Belgie"    TO WS-LAND(3).
           MOVE "Frankrijk" TO WS-LAND(4).

           SET WS-IDX TO 1.
           SEARCH WS-LAND
               AT END
                   DISPLAY "Land niet gevonden!"
               WHEN WS-LAND(WS-IDX) = WS-ZOEK-LAND
                   DISPLAY "Gevonden: " WS-LAND(WS-IDX) " op index " WS-IDX
           END-SEARCH.

           STOP RUN.
