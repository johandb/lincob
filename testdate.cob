       IDENTIFICATION DIVISION.
       PROGRAM-ID. TEST-DATUM.

       DATA DIVISION.
       WORKING-STORAGE SECTION.
       01  WS-DATUM-KORT       PIC 9(6).
       01  WS-DATUM-LANG       PIC 9(8).
       01  WS-TIJD             PIC 9(8).
       01  WS-WEEKDAG          PIC 9(1).

       PROCEDURE DIVISION.
           ACCEPT WS-DATUM-KORT FROM DATE.
           ACCEPT WS-DATUM-LANG FROM DATE YYYYMMDD.
           ACCEPT WS-TIJD       FROM TIME.
           ACCEPT WS-WEEKDAG    FROM DAY-OF-WEEK.

           DISPLAY "Datum (JJMMDD)   : " WS-DATUM-KORT.
           DISPLAY "Datum (JJJJMMDD) : " WS-DATUM-LANG.
           DISPLAY "Tijd  (UUMMSSH)  : " WS-TIJD.
           DISPLAY "Dag van de week  : " WS-WEEKDAG.
           STOP RUN.
