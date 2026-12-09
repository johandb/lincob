       IDENTIFICATION DIVISION.
       PROGRAM-ID. KLANTOVERZ.

       ENVIRONMENT DIVISION.
       INPUT-OUTPUT SECTION.
       FILE-CONTROL.
           SELECT KLANT-BESTAND ASSIGN TO "klanten_cobol.txt"
               ORGANIZATION IS LINE SEQUENTIAL.

       DATA DIVISION.
       FILE SECTION.
       FD  KLANT-BESTAND.
       01  KLANT-RECORD.
           05  KLANT-ID            PIC X(08).
           05  KLANT-NAAM          PIC X(30).
           05  KLANT-STRAAT        PIC X(30).
           05  KLANT-POSTCODE      PIC X(06).
           05  KLANT-PLAATS        PIC X(20).
           05  KLANT-GEB-DATUM     PIC 9(08).
           05  KLANT-SALDO         PIC S9(07)V99
                                   SIGN IS LEADING SEPARATE.
           05  KLANT-STATUS        PIC X(01).

       WORKING-STORAGE SECTION.
       01  WS-EOF                  PIC 9(1) VALUE 0.
       01  WS-TOTAAL-RECORDS       PIC 9(4) VALUE 0.
       01  WS-PAGINA-GROOTTE       PIC 9(2) VALUE 20.
       01  WS-TOP-INDEX            PIC 9(4) VALUE 1.
       01  WS-CURSOR-REGEL         PIC 9(2) VALUE 1.
       01  WS-GEKOZEN-INDEX        PIC 9(4) VALUE 1.
       01  WS-I                    PIC 9(4) VALUE 1.
       01  WS-J                    PIC 9(4) VALUE 1.

       01  WS-KLANT-TABEL.
           05  WS-T-ID             PIC X(08) OCCURS 1000.
           05  WS-T-NAAM           PIC X(30) OCCURS 1000.
           05  WS-T-STRAAT         PIC X(30) OCCURS 1000.
           05  WS-T-POSTCODE       PIC X(06) OCCURS 1000.
           05  WS-T-PLAATS         PIC X(20) OCCURS 1000.
           05  WS-T-GEB-DATUM      PIC 9(08) OCCURS 1000.
           05  WS-T-SALDO          PIC S9(07)V99 OCCURS 1000.
           05  WS-T-STATUS         PIC X(01) OCCURS 1000.

       01  WS-SCHERM-TABEL.
           05  WS-IS-SEL           PIC 9(1)  OCCURS 20.
           05  WS-S-ID             PIC X(08) OCCURS 20.
           05  WS-S-NAAM           PIC X(30) OCCURS 20.
           05  WS-S-PLAATS         PIC X(20) OCCURS 20.
           05  WS-S-SALDO          PIC S9(07)V99 OCCURS 20.
           05  WS-S-STATUS         PIC X(01) OCCURS 20.

       01  WS-DETAIL-VELDEN.
           05  WS-D-ID             PIC X(08) VALUE 0.
           05  WS-D-NAAM           PIC X(30) VALUE SPACES.
           05  WS-D-STRAAT         PIC X(30) VALUE SPACES.
           05  WS-D-POSTCODE       PIC X(06) VALUE SPACES.
           05  WS-D-PLAATS         PIC X(20) VALUE SPACES.
           05  WS-D-GEB-DATUM      PIC 9(08) VALUE 0.
           05  WS-D-SALDO          PIC S9(07)V99 VALUE 0.
           05  WS-D-STATUS         PIC X(01) VALUE SPACES.

       SCREEN SECTION.
       01  OVERZICHT-SCHERM.
           05  BLANK SCREEN.
           05  BOX LINE 1 COLUMN 2 WIDTH 78 HEIGHT 24
               FOREGROUND-COLOR 6.
           05  LINE 2 COLUMN 4 VALUE "CUSTOMER VIEW"
               FOREGROUND-COLOR 3.
           05  LINE 2 COLUMN 56 VALUE "Total: " 
               FOREGROUND-COLOR 7.
           05  LINE 2 COLUMN 64 PIC 9(4) FROM WS-TOTAAL-RECORDS
               FOREGROUND-COLOR 6.
           05  LINE 3 COLUMN 4
               VALUE "Cust #   Name                           City                   Amount   St"
               FOREGROUND-COLOR 6.
           05  LINE 4 COLUMN 4 PIC 9(08) FROM WS-S-ID(1) OCCURS 20
               FOREGROUND-COLOR 7 REVERSE-VIDEO USING WS-IS-SEL.
           05  LINE 4 COLUMN 13 PIC X(30) FROM WS-S-NAAM(1) OCCURS 20
               FOREGROUND-COLOR 7 REVERSE-VIDEO USING WS-IS-SEL.
           05  LINE 4 COLUMN 44 PIC X(20) FROM WS-S-PLAATS(1) OCCURS 20
               FOREGROUND-COLOR 7 REVERSE-VIDEO USING WS-IS-SEL.
           05  LINE 4 COLUMN 65 PIC S9(07)V99 FROM WS-S-SALDO(1) OCCURS 20
               FOREGROUND-COLOR 7 REVERSE-VIDEO USING WS-IS-SEL.
           05  LINE 4 COLUMN 77 PIC X(01) FROM WS-S-STATUS(1) OCCURS 20
               FOREGROUND-COLOR 7 REVERSE-VIDEO USING WS-IS-SEL.
           05  LINE 24 COLUMN 4
               VALUE "UP/DOWN = Line | PgUp/PgDn = Page | ENTER = Detail | ESC = Stop"
               FOREGROUND-COLOR 6.

       01  DETAIL-SCHERM.
           05  BLANK SCREEN.
           05  BOX LINE 4 COLUMN 10 WIDTH 58 HEIGHT 15
               FOREGROUND-COLOR 2.
           05  LINE 5 COLUMN 13 VALUE "CUSTOMER INFO"
               FOREGROUND-COLOR 3.
           05  LINE 7 COLUMN 13 VALUE "Custmer-ID    :" FOREGROUND-COLOR 7.
           05  LINE 7 COLUMN 30 PIC 9(08) FROM WS-D-ID FOREGROUND-COLOR 6.
           05  LINE 8 COLUMN 13 VALUE "Name          :" FOREGROUND-COLOR 7.
           05  LINE 8 COLUMN 30 PIC X(30) FROM WS-D-NAAM FOREGROUND-COLOR 7.
           05  LINE 9 COLUMN 13 VALUE "Street        :" FOREGROUND-COLOR 7.
           05  LINE 9 COLUMN 30 PIC X(30) FROM WS-D-STRAAT FOREGROUND-COLOR 7.
           05  LINE 10 COLUMN 13 VALUE "Zipcode       :" FOREGROUND-COLOR 7.
           05  LINE 10 COLUMN 30 PIC X(06) FROM WS-D-POSTCODE FOREGROUND-COLOR 7.
           05  LINE 11 COLUMN 13 VALUE "City          :" FOREGROUND-COLOR 7.
           05  LINE 11 COLUMN 30 PIC X(20) FROM WS-D-PLAATS FOREGROUND-COLOR 7.
           05  LINE 12 COLUMN 13 VALUE "Date of birth :" FOREGROUND-COLOR 7.
           05  LINE 12 COLUMN 30 PIC 9(08) FROM WS-D-GEB-DATUM FOREGROUND-COLOR 7.
           05  LINE 13 COLUMN 13 VALUE "Amount        :" FOREGROUND-COLOR 7.
           05  LINE 13 COLUMN 30 PIC S9(07)V99 FROM WS-D-SALDO FOREGROUND-COLOR 6.
           05  LINE 14 COLUMN 13 VALUE "Status        :" FOREGROUND-COLOR 7.
           05  LINE 14 COLUMN 30 PIC X(01) FROM WS-D-STATUS FOREGROUND-COLOR 2.
           05  LINE 17 COLUMN 13 VALUE "Press ENTER to return to overview..."
               FOREGROUND-COLOR 6.

       PROCEDURE DIVISION.
       HOOFD-ROUTINE.
           PERFORM LAAD-KLANTEN.

           IF WS-TOTAAL-RECORDS = 0
               DISPLAY "Geen klanten gevonden in klanten.dat"
               STOP RUN
           END-IF.

           PERFORM UNTIL KEY-ESC
               PERFORM VUL-SCHERM-VENSTER
               DISPLAY OVERZICHT-SCHERM
               ACCEPT OVERZICHT-SCHERM

               EVALUATE TRUE
                   WHEN KEY-UP
                       PERFORM GA-OMHOOG
                   WHEN KEY-DOWN
                       PERFORM GA-OMLAAG
                   WHEN KEY-PAGEUP
                       PERFORM PAGINA-OMHOOG
                   WHEN KEY-PAGEDOWN
                       PERFORM PAGINA-OMLAAG
                   WHEN KEY-ENTER
                       PERFORM TOON-KLANT-DETAILS
                       SET KEY-ENTER TO TRUE
               END-EVALUATE
           END-PERFORM.

           STOP RUN.

       LAAD-KLANTEN.
           OPEN INPUT KLANT-BESTAND.
           PERFORM UNTIL WS-EOF = 1 OR WS-TOTAAL-RECORDS >= 1000
               READ KLANT-BESTAND
                   AT END
                       MOVE 1 TO WS-EOF
                   NOT AT END
                       ADD 1 TO WS-TOTAAL-RECORDS
                       MOVE KLANT-ID        TO WS-T-ID(WS-TOTAAL-RECORDS)
                       MOVE KLANT-NAAM      TO WS-T-NAAM(WS-TOTAAL-RECORDS)
                       MOVE KLANT-STRAAT    TO WS-T-STRAAT(WS-TOTAAL-RECORDS)
                       MOVE KLANT-POSTCODE  TO WS-T-POSTCODE(WS-TOTAAL-RECORDS)
                       MOVE KLANT-PLAATS    TO WS-T-PLAATS(WS-TOTAAL-RECORDS)
                       MOVE KLANT-GEB-DATUM TO WS-T-GEB-DATUM(WS-TOTAAL-RECORDS)
                       MOVE KLANT-SALDO     TO WS-T-SALDO(WS-TOTAAL-RECORDS)
                       MOVE KLANT-STATUS    TO WS-T-STATUS(WS-TOTAAL-RECORDS)
               END-READ
           END-PERFORM.
           CLOSE KLANT-BESTAND.

       VUL-SCHERM-VENSTER.
           PERFORM VARYING WS-I FROM 1 BY 1
               UNTIL WS-I > WS-PAGINA-GROOTTE
               COMPUTE WS-J = WS-TOP-INDEX + WS-I - 1
               IF WS-J <= WS-TOTAAL-RECORDS
                   MOVE WS-T-ID(WS-J)     TO WS-S-ID(WS-I)
                   MOVE WS-T-NAAM(WS-J)   TO WS-S-NAAM(WS-I)
                   MOVE WS-T-PLAATS(WS-J) TO WS-S-PLAATS(WS-I)
                   MOVE WS-T-SALDO(WS-J)  TO WS-S-SALDO(WS-I)
                   MOVE WS-T-STATUS(WS-J) TO WS-S-STATUS(WS-I)
               ELSE
                   MOVE SPACES TO WS-S-ID(WS-I)
                   MOVE SPACES TO WS-S-NAAM(WS-I)
                   MOVE SPACES TO WS-S-PLAATS(WS-I)
                   MOVE 0      TO WS-S-SALDO(WS-I)
                   MOVE SPACES TO WS-S-STATUS(WS-I)
               END-IF
               IF WS-I = WS-CURSOR-REGEL
                   MOVE 1 TO WS-IS-SEL(WS-I)
               ELSE
                   MOVE 0 TO WS-IS-SEL(WS-I)
               END-IF
           END-PERFORM.

       TOON-KLANT-DETAILS.
           COMPUTE WS-GEKOZEN-INDEX =
               WS-TOP-INDEX + WS-CURSOR-REGEL - 1.
           MOVE WS-T-ID(WS-GEKOZEN-INDEX)        TO WS-D-ID.
           MOVE WS-T-NAAM(WS-GEKOZEN-INDEX)      TO WS-D-NAAM.
           MOVE WS-T-STRAAT(WS-GEKOZEN-INDEX)    TO WS-D-STRAAT.
           MOVE WS-T-POSTCODE(WS-GEKOZEN-INDEX)  TO WS-D-POSTCODE.
           MOVE WS-T-PLAATS(WS-GEKOZEN-INDEX)    TO WS-D-PLAATS.
           MOVE WS-T-GEB-DATUM(WS-GEKOZEN-INDEX) TO WS-D-GEB-DATUM.
           MOVE WS-T-SALDO(WS-GEKOZEN-INDEX)     TO WS-D-SALDO.
           MOVE WS-T-STATUS(WS-GEKOZEN-INDEX)    TO WS-D-STATUS.
           DISPLAY DETAIL-SCHERM.
           ACCEPT DETAIL-SCHERM.

       GA-OMHOOG.
           IF WS-CURSOR-REGEL > 1
               SUBTRACT 1 FROM WS-CURSOR-REGEL
           ELSE
               IF WS-TOP-INDEX > 1
                   SUBTRACT 1 FROM WS-TOP-INDEX
               END-IF
           END-IF.

       GA-OMLAAG.
           COMPUTE WS-GEKOZEN-INDEX =
               WS-TOP-INDEX + WS-CURSOR-REGEL - 1.
           IF WS-GEKOZEN-INDEX < WS-TOTAAL-RECORDS
               IF WS-CURSOR-REGEL < WS-PAGINA-GROOTTE
                   ADD 1 TO WS-CURSOR-REGEL
               ELSE
                   ADD 1 TO WS-TOP-INDEX
               END-IF
           END-IF.

       PAGINA-OMHOOG.
           IF WS-TOP-INDEX > WS-PAGINA-GROOTTE
              SUBTRACT WS-PAGINA-GROOTTE FROM WS-TOP-INDEX
           ELSE
              MOVE 1 TO WS-TOP-INDEX
              MOVE 1 TO WS-CURSOR-REGEL
           END-IF.
           
           PAGINA-OMLAAG.
              COMPUTE WS-J = WS-TOP-INDEX + WS-PAGINA-GROOTTE.
              IF WS-J <= WS-TOTAAL-RECORDS
                 MOVE WS-J TO WS-TOP-INDEX
                 COMPUTE WS-GEKOZEN-INDEX =
                         WS-TOP-INDEX + WS-CURSOR-REGEL - 1
                 IF WS-GEKOZEN-INDEX > WS-TOTAAL-RECORDS
                    COMPUTE WS-CURSOR-REGEL =
                            WS-TOTAAL-RECORDS - WS-TOP-INDEX + 1
                 END-IF
              END-IF.