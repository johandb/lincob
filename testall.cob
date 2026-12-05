       IDENTIFICATION DIVISION.
       PROGRAM-ID. BANK-INTEGRATIE-TEST.

       ENVIRONMENT DIVISION.
       INPUT-OUTPUT SECTION.
       FILE-CONTROL.
           SELECT REK-BESTAND ASSIGN TO "rekeningen.dat"
               ORGANIZATION IS LINE SEQUENTIAL.

       DATA DIVISION.
       FILE SECTION.
       FD REK-BESTAND.
       01 REK-RECORD.
          05 REK-NR        PIC 9(4).
          05 REK-NAAM      PIC X(15).
          05 REK-SALDO     PIC S9(5).

       WORKING-STORAGE SECTION.
       01 WS-EOF           PIC X(1)      VALUE "N".
       01 WS-AANTAL-REK    PIC 9(3)      VALUE 0.
       01 WS-TOTAAL-SALDO  PIC S9(6)V99  VALUE 0.00.
       01 WS-HUIDIG-BEDRAG PIC S9(5)V99  VALUE 0.00.
       01 WS-RENTE         PIC 9(4)V99   VALUE 0.00.
       01 WS-OPGEMAAKT     PIC Z(5)9.99.
       01 WS-NEG-TEST      PIC S9(3)V99  VALUE -12.50.

       PROCEDURE DIVISION.
           PERFORM MAAK-TESTBESTAND.
           PERFORM VERWERK-BESTAND.
           PERFORM TEST-REKENEN-EN-LOGICA.
           DISPLAY "=== INTEGRATIETEST VOLTOOID ===".
           STOP RUN.

       MAAK-TESTBESTAND.
           DISPLAY "--- STAP 1: TESTBESTAND SCHRIJVEN ---".
           OPEN OUTPUT REK-BESTAND.

           MOVE 1001 TO REK-NR.
           MOVE "Jansen" TO REK-NAAM.
           MOVE 1500 TO REK-SALDO.
           WRITE REK-RECORD.

           MOVE 1002 TO REK-NR.
           MOVE "De Vries" TO REK-NAAM.
           MOVE -250 TO REK-SALDO.
           WRITE REK-RECORD.

           MOVE 1003 TO REK-NR.
           MOVE "Bakker" TO REK-NAAM.
           MOVE 4200 TO REK-SALDO.
           WRITE REK-RECORD.

           MOVE 1004 TO REK-NR.
           MOVE "Smit" TO REK-NAAM.
           MOVE 0 TO REK-SALDO.
           WRITE REK-RECORD.

           CLOSE REK-BESTAND.
           DISPLAY "4 records geschreven naar rekeningen.dat.".

       VERWERK-BESTAND.
           DISPLAY "--- STAP 2: BESTAND LEZEN EN BEREKENEN ---".
           MOVE "N" TO WS-EOF.
           OPEN INPUT REK-BESTAND.

           PERFORM UNTIL WS-EOF = "J"
               READ REK-BESTAND
                   AT END
                       MOVE "J" TO WS-EOF
                   NOT AT END
                       ADD 1 TO WS-AANTAL-REK
                       DISPLAY REK-NR
                       DISPLAY REK-NAAM
                       DISPLAY REK-SALDO

                       COMPUTE WS-HUIDIG-BEDRAG = REK-SALDO
                       COMPUTE WS-TOTAAL-SALDO = 
                               WS-TOTAAL-SALDO + WS-HUIDIG-BEDRAG

                       IF REK-SALDO < 0 AND REK-NAAM != "Smit"
                           DISPLAY "WAARSCHUWING: Roodstand detected!"
                       END-IF

                       IF REK-SALDO >= 4000 OR REK-NR = 1001
                           COMPUTE WS-RENTE = WS-HUIDIG-BEDRAG * 0.05
                           MOVE WS-RENTE TO WS-OPGEMAAKT
                           DISPLAY "Berekende bonusrente:"
                           DISPLAY WS-OPGEMAAKT
                       END-IF
               END-READ
           END-PERFORM.

           CLOSE REK-BESTAND.
           DISPLAY "Aantal verwerkte rekeningen:".
           DISPLAY WS-AANTAL-REK.
           DISPLAY "Gezamenlijk totaalsaldo:".
           DISPLAY WS-TOTAAL-SALDO.

       TEST-REKENEN-EN-LOGICA.
           DISPLAY "-- STAP 3: REKENOPERATIES & NEGATIEVE GETALLEN --".
           DISPLAY WS-NEG-TEST.
           ADD 20 TO WS-NEG-TEST.
           SUBTRACT 5 FROM WS-NEG-TEST.
           MULTIPLY WS-NEG-TEST BY 4.
           DIVIDE 2 INTO WS-NEG-TEST.
           DISPLAY "Resultaat na ADD/SUB/MUL/DIV (verwacht 5.00):".
           DISPLAY WS-NEG-TEST.

           IF (WS-NEG-TEST = 5.00 AND WS-AANTAL-REK = 4) OR WS-EOF = "X"
               DISPLAY "Logische samengestelde IF geslaagd!"
           ELSE
               DISPLAY "FOUT in logische IF!"
           END-IF.
