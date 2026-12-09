       IDENTIFICATION DIVISION.
       PROGRAM-ID. ORDERS-SCR.

       ENVIRONMENT DIVISION.
       INPUT-OUTPUT SECTION.
       FILE-CONTROL.
           SELECT ORDER-FILE ASSIGN TO "orders.dat"
               ORGANIZATION IS INDEXED
               ACCESS MODE IS DYNAMIC
               RECORD KEY IS ORD-KEY
               FILE STATUS IS WS-ORD-STATUS.

       DATA DIVISION.
       FILE SECTION.
       FD ORDER-FILE.
       01 ORDER-REC.
          05 ORD-KEY            PIC 9(8).
          05 ORD-CUST-ID        PIC 9(4).
          05 ORD-ID             PIC 9(4).
          05 ORD-DATUM          PIC X(10).
          05 ORD-DESC           PIC X(22).
          05 ORD-AANTAL         PIC 9(3).
          05 ORD-PRIJS          PIC 9(4)V99.

       WORKING-STORAGE SECTION.
       01 WS-ORD-STATUS         PIC X(2) VALUE SPACES.
       01 WS-EOF                PIC 9(1) VALUE 0.
       01 WS-I                  PIC 9(2) VALUE 0.
       01 WS-TOTAAL             PIC 9(6)V99 VALUE 0.
       01 WS-REGEL-BEDRAG       PIC 9(6)V99 VALUE 0.

       01 WS-DISP-CUST-ID       PIC 9(4)  VALUE 0.
       01 WS-DISP-CUST-NAAM     PIC X(22) VALUE SPACES.
       01 WS-DISP-TOTAAL        PIC Z(5)9.99 VALUE 0.

       01 TBL-ORD-ID            PIC X(4)  OCCURS 10 TIMES.
       01 TBL-ORD-DATUM         PIC X(10) OCCURS 10 TIMES.
       01 TBL-ORD-DESC          PIC X(22) OCCURS 10 TIMES.
       01 TBL-ORD-AANTAL        PIC X(4)  OCCURS 10 TIMES.
       01 TBL-ORD-PRIJS         PIC X(8)  OCCURS 10 TIMES.
       01 TBL-ORD-TOTAAL        PIC X(9)  OCCURS 10 TIMES.

      * Hulpvelden voor getal-naar-tekst conversie
       01 WS-CIJFERS            PIC X(10) VALUE "0123456789".
       01 WS-GETAL-IN           PIC 9(6)V99 VALUE 0.
       01 WS-HEEL               PIC 9(6) VALUE 0.
       01 WS-DEC                PIC 9(2) VALUE 0.
       01 WS-REST               PIC 9(6) VALUE 0.
       01 WS-CIJFER             PIC 9(2) VALUE 0.
       01 WS-K                   PIC 9(2) VALUE 0.
       01 WS-GESTART            PIC 9(1) VALUE 0.
       01 WS-DELER              PIC 9(6) VALUE 0.
       01 WS-TXT-HEEL           PIC X(6) VALUE SPACES.
       01 WS-TXT-DEC            PIC X(2) VALUE SPACES.
       01 WS-TXT-BEDRAG         PIC X(9) VALUE SPACES.

       LINKAGE SECTION.
       01 LK-CUST-ID            PIC 9(4).
       01 LK-CUST-NAAM          PIC X(22).

       SCREEN SECTION.
       01 ORDER-SCHERM.
          05 BLANK SCREEN.
          05 BOX LINE 1 COLUMN 2 WIDTH 76 HEIGHT 20 FOREGROUND-COLOR 3.
          05 LINE 2 COLUMN 4 VALUE "ORDEROVERZICHT KLANT:" FOREGROUND-COLOR 6.
          05 LINE 2 COLUMN 26 PIC 9(4) FROM WS-DISP-CUST-ID FOREGROUND-COLOR 7.
          05 LINE 2 COLUMN 32 PIC X(22) FROM WS-DISP-CUST-NAAM FOREGROUND-COLOR 7.
          05 HLINE LINE 3 COLUMN 3 WIDTH 74 FOREGROUND-COLOR 3.
          05 LINE 4 COLUMN 4  VALUE "ORD-ID" FOREGROUND-COLOR 2.
          05 LINE 4 COLUMN 12 VALUE "DATUM" FOREGROUND-COLOR 2.
          05 LINE 4 COLUMN 24 VALUE "OMSCHRIJVING" FOREGROUND-COLOR 2.
          05 LINE 4 COLUMN 48 VALUE "AANT" FOREGROUND-COLOR 2.
          05 LINE 4 COLUMN 55 VALUE "PRIJS" FOREGROUND-COLOR 2.
          05 LINE 4 COLUMN 66 VALUE "BEDRAG" FOREGROUND-COLOR 2.
          05 HLINE LINE 5 COLUMN 3 WIDTH 74 FOREGROUND-COLOR 3.

          05 LINE 6 COLUMN 4  PIC X(4)  FROM TBL-ORD-ID     OCCURS 10.
          05 LINE 6 COLUMN 12 PIC X(10) FROM TBL-ORD-DATUM  OCCURS 10.
          05 LINE 6 COLUMN 24 PIC X(22) FROM TBL-ORD-DESC   OCCURS 10.
          05 LINE 6 COLUMN 48 PIC X(4)  FROM TBL-ORD-AANTAL OCCURS 10.
          05 LINE 6 COLUMN 54 PIC X(8)  FROM TBL-ORD-PRIJS  OCCURS 10.
          05 LINE 6 COLUMN 65 PIC X(9)  FROM TBL-ORD-TOTAAL OCCURS 10.

          05 HLINE LINE 17 COLUMN 3 WIDTH 74 FOREGROUND-COLOR 3.
          05 LINE 18 COLUMN 48 VALUE "TOTAAL EUR:" FOREGROUND-COLOR 6.
          05 LINE 18 COLUMN 64 PIC Z(5)9.99 FROM WS-DISP-TOTAAL FOREGROUND-COLOR 2.
          05 LINE 19 COLUMN 4 VALUE "Druk op ENTER of ESC om terug te keren naar klantenoverzicht" FOREGROUND-COLOR 3.

       PROCEDURE DIVISION USING LK-CUST-ID LK-CUST-NAAM.
           MOVE LK-CUST-ID   TO WS-DISP-CUST-ID.
           MOVE LK-CUST-NAAM TO WS-DISP-CUST-NAAM.

           INITIALIZE TBL-ORD-ID.
           INITIALIZE TBL-ORD-DATUM.
           INITIALIZE TBL-ORD-DESC.
           INITIALIZE TBL-ORD-AANTAL.
           INITIALIZE TBL-ORD-PRIJS.
           INITIALIZE TBL-ORD-TOTAAL.
           MOVE 0 TO WS-TOTAAL.
           MOVE 0 TO WS-I.
           MOVE 0 TO WS-EOF.

           OPEN INPUT ORDER-FILE.
           COMPUTE ORD-KEY = WS-DISP-CUST-ID * 10000.

           START ORDER-FILE KEY >= ORD-KEY
               INVALID KEY
                   MOVE 1 TO WS-EOF
           END-START.

           PERFORM UNTIL WS-EOF = 1 OR WS-I >= 10
               READ ORDER-FILE NEXT RECORD
                   AT END
                       MOVE 1 TO WS-EOF
                   NOT AT END
                       IF ORD-CUST-ID = WS-DISP-CUST-ID
                           ADD 1 TO WS-I
                           MOVE ORD-DATUM TO TBL-ORD-DATUM(WS-I)
                           MOVE ORD-DESC  TO TBL-ORD-DESC(WS-I)

                           MOVE ORD-ID TO WS-HEEL
                           PERFORM FORMAT-HEEL-NAAR-TXT
                           MOVE WS-TXT-HEEL(3:4) TO TBL-ORD-ID(WS-I)

                           MOVE ORD-AANTAL TO WS-HEEL
                           PERFORM FORMAT-HEEL-NAAR-TXT
                           MOVE WS-TXT-HEEL(3:4) TO TBL-ORD-AANTAL(WS-I)

                           MOVE ORD-PRIJS TO WS-GETAL-IN
                           PERFORM FORMAT-BEDRAG-NAAR-TXT
                           MOVE WS-TXT-BEDRAG(2:8) TO TBL-ORD-PRIJS(WS-I)

                           COMPUTE WS-REGEL-BEDRAG = ORD-AANTAL * ORD-PRIJS
                           ADD WS-REGEL-BEDRAG TO WS-TOTAAL
                           MOVE WS-REGEL-BEDRAG TO WS-GETAL-IN
                           PERFORM FORMAT-BEDRAG-NAAR-TXT
                           MOVE WS-TXT-BEDRAG TO TBL-ORD-TOTAAL(WS-I)
                       ELSE
                           MOVE 1 TO WS-EOF
                       END-IF
               END-READ
           END-PERFORM.

           CLOSE ORDER-FILE.

           MOVE WS-TOTAAL TO WS-DISP-TOTAAL.
           DISPLAY ORDER-SCHERM.
           ACCEPT ORDER-SCHERM.
           GOBACK.

       FORMAT-HEEL-NAAR-TXT.
           MOVE SPACES TO WS-TXT-HEEL.
           MOVE 0 TO WS-GESTART.
           MOVE 100000 TO WS-DELER.
           PERFORM VARYING WS-K FROM 1 BY 1 UNTIL WS-K > 6
               COMPUTE WS-CIJFER = WS-HEEL / WS-DELER
               COMPUTE WS-HEEL = WS-HEEL - (WS-CIJFER * WS-DELER)
               IF WS-CIJFER > 0 OR WS-K = 6
                   MOVE 1 TO WS-GESTART
               END-IF
               IF WS-GESTART = 1
                   ADD 1 TO WS-CIJFER
                   MOVE WS-CIJFERS(WS-CIJFER:1) TO WS-TXT-HEEL(WS-K:1)
               END-IF
               COMPUTE WS-DELER = WS-DELER / 10
           END-PERFORM.

       FORMAT-BEDRAG-NAAR-TXT.
           COMPUTE WS-HEEL = WS-GETAL-IN - 0.49.
           IF WS-HEEL < 0
               MOVE 0 TO WS-HEEL
           END-IF.
           COMPUTE WS-DEC = (WS-GETAL-IN - WS-HEEL) * 100.
           IF WS-DEC >= 100
               ADD 1 TO WS-HEEL
               SUBTRACT 100 FROM WS-DEC
           END-IF.
           PERFORM FORMAT-HEEL-NAAR-TXT.

           COMPUTE WS-CIJFER = (WS-DEC / 10) + 1.
           MOVE WS-CIJFERS(WS-CIJFER:1) TO WS-TXT-DEC(1:1).
           COMPUTE WS-REST = WS-DEC - ((WS-DEC / 10) * 10).
           COMPUTE WS-CIJFER = WS-REST + 1.
           MOVE WS-CIJFERS(WS-CIJFER:1) TO WS-TXT-DEC(2:1).

           MOVE SPACES TO WS-TXT-BEDRAG.
           STRING WS-TXT-HEEL "." WS-TXT-DEC
                  DELIMITED BY SIZE
                  INTO WS-TXT-BEDRAG
           END-STRING.
