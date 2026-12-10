       IDENTIFICATION DIVISION.
       PROGRAM-ID. CUST-OVERZICHT.

       ENVIRONMENT DIVISION.
       INPUT-OUTPUT SECTION.
       FILE-CONTROL.
           SELECT CUST-FILE ASSIGN TO "customers.dat"
               ORGANIZATION IS INDEXED
               ACCESS MODE IS DYNAMIC
               RECORD KEY IS CUST-ID
               FILE STATUS IS WS-CUST-STATUS.

       DATA DIVISION.
       FILE SECTION.
       FD CUST-FILE.
       01 CUST-REC.
          05 CUST-ID            PIC 9(4).
          05 CUST-NAAM          PIC X(22).
          05 CUST-STAD          PIC X(15).

       WORKING-STORAGE SECTION.
       01 WS-CUST-STATUS        PIC X(2) VALUE SPACES.
       01 WS-START-ID           PIC 9(4) VALUE 1.
       01 WS-SEL-RIJ            PIC 9(2) VALUE 1.
       01 WS-AANTAL-OP-PAGINA   PIC 9(2) VALUE 0.
       01 WS-I                  PIC 9(2) VALUE 0.
       01 WS-EOF                PIC 9(1) VALUE 0.
       01 WS-STOP               PIC 9(1) VALUE 0.

       01 TBL-CUST-ID           PIC 9(4)  OCCURS 10 TIMES.
       01 TBL-CUST-NAAM         PIC X(22) OCCURS 10 TIMES.
       01 TBL-CUST-STAD         PIC X(15) OCCURS 10 TIMES.
       01 TBL-RIJ-LEEG          PIC X(74) OCCURS 10 TIMES VALUE SPACES.
       01 TBL-SEL               PIC 9(1)  OCCURS 10 TIMES.

       01 WS-GEKOZEN-ID         PIC 9(4)  VALUE 0.
       01 WS-GEKOZEN-NAAM       PIC X(22) VALUE SPACES.

       SCREEN SECTION.
       01 KLANTEN-SCHERM.
          05 BLANK SCREEN.
          05 BOX LINE 1 COLUMN 2 WIDTH 76 HEIGHT 20 FOREGROUND-COLOR 6.
          05 LINE 2 COLUMN 4 VALUE "KLANTENOVERZICHT (100 CUSTOMERS)" FOREGROUND-COLOR 2.
          05 HLINE LINE 3 COLUMN 3 WIDTH 74 FOREGROUND-COLOR 6.
          05 LINE 4 COLUMN 5  VALUE "ID" FOREGROUND-COLOR 3.
          05 LINE 4 COLUMN 13 VALUE "NAAM" FOREGROUND-COLOR 3.
          05 LINE 4 COLUMN 38 VALUE "WOONPLAATS" FOREGROUND-COLOR 3.
          05 HLINE LINE 5 COLUMN 3 WIDTH 74 FOREGROUND-COLOR 6.

          05 LINE 6 COLUMN 3  PIC X(74) FROM TBL-RIJ-LEEG  OCCURS 10 REVERSE-VIDEO USING TBL-SEL.
          05 LINE 6 COLUMN 5  PIC 9(4)  FROM TBL-CUST-ID   OCCURS 10 REVERSE-VIDEO USING TBL-SEL.
          05 LINE 6 COLUMN 13 PIC X(22) FROM TBL-CUST-NAAM OCCURS 10 REVERSE-VIDEO USING TBL-SEL.
          05 LINE 6 COLUMN 38 PIC X(15) FROM TBL-CUST-STAD OCCURS 10 REVERSE-VIDEO USING TBL-SEL.

          05 HLINE LINE 17 COLUMN 3 WIDTH 74 FOREGROUND-COLOR 6.
          05 LINE 18 COLUMN 4 VALUE "PIJL OMHOOG/OMLAAG: Selecteer   PGUP/PGDN: Bladeren" FOREGROUND-COLOR 7.
          05 LINE 19 COLUMN 4 VALUE "F11) Toon Orders voor klant     ESC) Afsluiten" FOREGROUND-COLOR 2.

       PROCEDURE DIVISION.
           PERFORM LAAD-PAGINA.

           PERFORM UNTIL WS-STOP = 1
               PERFORM UPDATE-SELECTIE-VLAG
               DISPLAY KLANTEN-SCHERM
               ACCEPT KLANTEN-SCHERM

               EVALUATE TRUE
                   WHEN KEY-ESC
                       MOVE 1 TO WS-STOP

                   WHEN KEY-DOWN
                    IF WS-SEL-RIJ < WS-AANTAL-OP-PAGINA
                        ADD 1 TO WS-SEL-RIJ
                    ELSE
                        IF WS-START-ID < 91
                            ADD 10 TO WS-START-ID
                            MOVE 1 TO WS-SEL-RIJ
                            PERFORM LAAD-PAGINA
                        END-IF
                    END-IF

                   WHEN KEY-UP
                       IF WS-SEL-RIJ > 1
                           SUBTRACT 1 FROM WS-SEL-RIJ
                       ELSE
                           IF WS-START-ID > 10
                               SUBTRACT 10 FROM WS-START-ID
                               MOVE 10 TO WS-SEL-RIJ
                               PERFORM LAAD-PAGINA
                           END-IF
                       END-IF

                   WHEN KEY-PAGEDOWN
                    IF WS-START-ID < 91
                        ADD 10 TO WS-START-ID
                        MOVE 1 TO WS-SEL-RIJ
                        PERFORM LAAD-PAGINA
                    END-IF

                   WHEN KEY-PAGEUP
                       IF WS-START-ID > 10
                           SUBTRACT 10 FROM WS-START-ID
                           MOVE 1 TO WS-SEL-RIJ
                           PERFORM LAAD-PAGINA
                       END-IF

                   WHEN KEY-F11
                       IF WS-AANTAL-OP-PAGINA > 0
                           MOVE TBL-CUST-ID(WS-SEL-RIJ)   TO WS-GEKOZEN-ID
                           MOVE TBL-CUST-NAAM(WS-SEL-RIJ) TO WS-GEKOZEN-NAAM
                           CALL "ORDERS-SCR" USING WS-GEKOZEN-ID WS-GEKOZEN-NAAM
                       END-IF
               END-EVALUATE
           END-PERFORM.

           STOP RUN.

       LAAD-PAGINA.
           INITIALIZE TBL-CUST-ID.
           INITIALIZE TBL-CUST-NAAM.
           INITIALIZE TBL-CUST-STAD.
           MOVE 0 TO WS-AANTAL-OP-PAGINA.
           MOVE 0 TO WS-EOF.

           OPEN INPUT CUST-FILE.
           MOVE WS-START-ID TO CUST-ID.
           START CUST-FILE KEY >= CUST-ID
               INVALID KEY
                   MOVE 1 TO WS-EOF
           END-START.

           PERFORM UNTIL WS-EOF = 1 OR WS-AANTAL-OP-PAGINA >= 10
               READ CUST-FILE NEXT RECORD
                   AT END
                       MOVE 1 TO WS-EOF
                   NOT AT END
                       ADD 1 TO WS-AANTAL-OP-PAGINA
                       MOVE CUST-ID   TO TBL-CUST-ID(WS-AANTAL-OP-PAGINA)
                       MOVE CUST-NAAM TO TBL-CUST-NAAM(WS-AANTAL-OP-PAGINA)
                       MOVE CUST-STAD TO TBL-CUST-STAD(WS-AANTAL-OP-PAGINA)
               END-READ
           END-PERFORM.
           CLOSE CUST-FILE.

       UPDATE-SELECTIE-VLAG.
           PERFORM VARYING WS-I FROM 1 BY 1 UNTIL WS-I > 10
               IF WS-I = WS-SEL-RIJ
                   MOVE 1 TO TBL-SEL(WS-I)
               ELSE
                   MOVE 0 TO TBL-SEL(WS-I)
               END-IF
           END-PERFORM.
