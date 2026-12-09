       IDENTIFICATION DIVISION.
       PROGRAM-ID. OVERZICHT100.

       DATA DIVISION.
       WORKING-STORAGE SECTION.
       01 WS-TOTAAL-RECORDS    PIC 9(3) VALUE 100.
       01 WS-PAGINA-GROOTTE    PIC 9(2) VALUE 20.
       01 WS-TOP-INDEX         PIC 9(3) VALUE 1.
       01 WS-CURSOR-REGEL      PIC 9(2) VALUE 1.
       01 WS-GEKOZEN-INDEX     PIC 9(3) VALUE 1.
       01 WS-I                 PIC 9(3) VALUE 1.
       01 WS-J                 PIC 9(3) VALUE 1.
       01 WS-H                 PIC 9(3) VALUE 0.
       01 WS-T                 PIC 9(3) VALUE 0.
       01 WS-E                 PIC 9(3) VALUE 0.
       01 WS-REST              PIC 9(3) VALUE 0.
       01 WS-CIJFER            PIC 9(3) VALUE 0.
       01 WS-CIJFER-TXT        PIC X(1) VALUE "0".
       01 WS-H-TXT             PIC X(1) VALUE "0".
       01 WS-T-TXT             PIC X(1) VALUE "0".
       01 WS-E-TXT             PIC X(1) VALUE "0".
       01 WS-KEUZE-TEKST       PIC X(40) VALUE SPACES.

       01 WS-DATA-TABEL.
          05 WS-ALL-RECORDS    PIC X(40) OCCURS 100.

       01 WS-SCHERM-TABEL.
          05 WS-IS-SEL         PIC 9(1)  OCCURS 20.
          05 WS-SCHERM-REGEL   PIC X(40) OCCURS 20.

       SCREEN SECTION.
       01 OVERZICHT-SCHERM.
          05 BLANK SCREEN.
          05 BOX LINE 1 COLUMN 3 WIDTH 46 HEIGHT 24
             FOREGROUND-COLOR 6.
          05 LINE 2 COLUMN 5 VALUE "Overzicht (100 records - 20/scherm)"
             FOREGROUND-COLOR 3.
          05 LINE 4 COLUMN 5 PIC X(40) FROM WS-SCHERM-REGEL(1) OCCURS 20
             FOREGROUND-COLOR 7 REVERSE-VIDEO USING WS-IS-SEL.
          05 LINE 24 COLUMN 5 VALUE "UP/DN | PgUp/PgDn | ENTER | ESC"
             FOREGROUND-COLOR 6.

       01 DETAIL-SCHERM.
          05 BLANK SCREEN.
          05 BOX LINE 5 COLUMN 5 WIDTH 50 HEIGHT 10
             FOREGROUND-COLOR 2.
          05 LINE 6 COLUMN 7 VALUE "Geselecteerd record:"
             FOREGROUND-COLOR 3.
          05 LINE 8 COLUMN 7 VALUE "Recordnummer :"
             FOREGROUND-COLOR 7.
          05 LINE 8 COLUMN 22 PIC 9(3) FROM WS-GEKOZEN-INDEX
             FOREGROUND-COLOR 6.
          05 LINE 10 COLUMN 7 VALUE "Inhoud       :"
             FOREGROUND-COLOR 7.
          05 LINE 11 COLUMN 7 PIC X(40) FROM WS-KEUZE-TEKST
             FOREGROUND-COLOR 7 REVERSE-VIDEO.
          05 LINE 14 COLUMN 7 VALUE "Druk op ENTER voor overzicht..."
             FOREGROUND-COLOR 6.

       PROCEDURE DIVISION.
       HOOFD-ROUTINE.
           PERFORM VUL-100-RECORDS.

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
                       COMPUTE WS-GEKOZEN-INDEX =
                           WS-TOP-INDEX + WS-CURSOR-REGEL - 1
                       MOVE WS-ALL-RECORDS(WS-GEKOZEN-INDEX)
                           TO WS-KEUZE-TEKST
                       DISPLAY DETAIL-SCHERM
                       ACCEPT DETAIL-SCHERM
                       SET KEY-ENTER TO TRUE
               END-EVALUATE
           END-PERFORM.

           STOP RUN.

       VUL-100-RECORDS.
           PERFORM VARYING WS-I FROM 1 BY 1
               UNTIL WS-I > WS-TOTAAL-RECORDS
               DIVIDE WS-I BY 100 GIVING WS-H
               COMPUTE WS-REST = WS-I - (WS-H * 100)
               DIVIDE WS-REST BY 10 GIVING WS-T
               COMPUTE WS-E = WS-REST - (WS-T * 10)

               MOVE WS-H TO WS-CIJFER
               PERFORM CIJFER-NAAR-TEKST
               MOVE WS-CIJFER-TXT TO WS-H-TXT

               MOVE WS-T TO WS-CIJFER
               PERFORM CIJFER-NAAR-TEKST
               MOVE WS-CIJFER-TXT TO WS-T-TXT

               MOVE WS-E TO WS-CIJFER
               PERFORM CIJFER-NAAR-TEKST
               MOVE WS-CIJFER-TXT TO WS-E-TXT

               STRING " Record #" DELIMITED BY SIZE
                      WS-H-TXT DELIMITED BY SIZE
                      WS-T-TXT DELIMITED BY SIZE
                      WS-E-TXT DELIMITED BY SIZE
                      " - Omschrijving artikel" DELIMITED BY SIZE
                      INTO WS-ALL-RECORDS(WS-I)
               END-STRING
           END-PERFORM.

       CIJFER-NAAR-TEKST.
           EVALUATE WS-CIJFER
               WHEN 0 MOVE "0" TO WS-CIJFER-TXT
               WHEN 1 MOVE "1" TO WS-CIJFER-TXT
               WHEN 2 MOVE "2" TO WS-CIJFER-TXT
               WHEN 3 MOVE "3" TO WS-CIJFER-TXT
               WHEN 4 MOVE "4" TO WS-CIJFER-TXT
               WHEN 5 MOVE "5" TO WS-CIJFER-TXT
               WHEN 6 MOVE "6" TO WS-CIJFER-TXT
               WHEN 7 MOVE "7" TO WS-CIJFER-TXT
               WHEN 8 MOVE "8" TO WS-CIJFER-TXT
               WHEN 9 MOVE "9" TO WS-CIJFER-TXT
           END-EVALUATE.

       VUL-SCHERM-VENSTER.
           PERFORM VARYING WS-I FROM 1 BY 1
               UNTIL WS-I > WS-PAGINA-GROOTTE
               COMPUTE WS-J = WS-TOP-INDEX + WS-I - 1
               IF WS-J <= WS-TOTAAL-RECORDS
                   MOVE WS-ALL-RECORDS(WS-J) TO WS-SCHERM-REGEL(WS-I)
               ELSE
                   MOVE SPACES TO WS-SCHERM-REGEL(WS-I)
               END-IF
               IF WS-I = WS-CURSOR-REGEL
                   MOVE 1 TO WS-IS-SEL(WS-I)
               ELSE
                   MOVE 0 TO WS-IS-SEL(WS-I)
               END-IF
           END-PERFORM.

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
