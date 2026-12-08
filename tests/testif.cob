       IDENTIFICATION DIVISION.
       PROGRAM-ID. TEST-NESTED-IF.

       DATA DIVISION.
       WORKING-STORAGE SECTION.
       01  WS-LEEFTIJD         PIC 9(3) VALUE 25.
       01  WS-ABONNEMENT       PIC X(1) VALUE "J".
           88  HEEFT-ABO       VALUE "J".

       PROCEDURE DIVISION.
           IF WS-LEEFTIJD >= 18
               DISPLAY "Stap 1: Meerderjarig."
               IF HEEFT-ABO
                   DISPLAY "Stap 2: Toegang verleend (met abonnement)."
               ELSE
                   DISPLAY "Stap 2: Geen abonnement gevonden."
               END-IF
           ELSE
               DISPLAY "Stap 1: Minderjarig, geen toegang."
           END-IF.

           STOP RUN.
