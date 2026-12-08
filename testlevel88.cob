       IDENTIFICATION DIVISION.
       PROGRAM-ID. TEST-88.

       DATA DIVISION.
       WORKING-STORAGE SECTION.
       01  WS-EOF-FLAG         PIC X(1) VALUE "N".
           88  EINDE-BESTAND   VALUE "J".
           88  NOG-RECORDS     VALUE "N".

       01  WS-TELLER           PIC 9(2) VALUE 0.
       01  WS-AANTAL           PIC 9 value 5. 

       PROCEDURE DIVISION.
           PERFORM UNTIL EINDE-BESTAND
               ADD 1 TO WS-TELLER
               DISPLAY "Teller: " WS-TELLER
               IF WS-TELLER = 3
                   SET EINDE-BESTAND TO TRUE
               END-IF
           END-PERFORM.

           IF EINDE-BESTAND
               DISPLAY "Lus succesvol gestopt via 88-level!"
           END-IF.
           
           PERFORM 3 TIMES
                   DISPLAY "Hallo wereld!"
           END-PERFORM.
           
           PERFORM TOON-REGEL WS-AANTAL TIMES.
           
           STOP RUN.
       
       TOON-REGEL.
           DISPLAY "Hello there".
           