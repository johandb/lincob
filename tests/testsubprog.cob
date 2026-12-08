       IDENTIFICATION DIVISION.
       PROGRAM-ID. SUBPROG.

       DATA DIVISION.
       LINKAGE SECTION.
       01 LS-NAAM          PIC X(20).
       01 LS-BEDRAG        PIC 9(5).

       PROCEDURE DIVISION USING LS-NAAM LS-BEDRAG.
           DISPLAY "In SUBPROG ontvangen naam:".
           DISPLAY LS-NAAM.
           DISPLAY "In SUBPROG ontvangen bedrag:".
           DISPLAY LS-BEDRAG.

           ADD 50 TO LS-BEDRAG.
           MOVE "AANGEPAST" TO LS-NAAM.

           EXIT PROGRAM.
