      * Automatisch gegenereerd CRUD-programma door LinCob CRUD Generator
       IDENTIFICATION DIVISION.
       PROGRAM-ID. DATA-CRUD.

       ENVIRONMENT DIVISION.
       INPUT-OUTPUT SECTION.
       FILE-CONTROL.
           SELECT DATA-FILE ASSIGN TO "data.dat"
               ORGANIZATION IS INDEXED
               ACCESS MODE IS DYNAMIC
               RECORD KEY IS KLANT-ID
               FILE STATUS IS WS-FILE-STATUS.

       DATA DIVISION.
       FILE SECTION.
       FD DATA-FILE.
       01 KLANT-RECORD.
          05 KLANT-ID              PIC 9(4).
          05 KLANT-NAAM            PIC X(20).
          05 KLANT-SALDO           PIC 9(5)V99.

       WORKING-STORAGE SECTION.
       01 WS-FILE-STATUS        PIC X(2)  VALUE SPACES.
       01 WS-MODUS              PIC X(10) VALUE "OVERZICHT".
       01 WS-MELDING            PIC X(65) VALUE SPACES.
       01 WS-BEVESTIG           PIC X(1)  VALUE "N".
       01 WS-SEL-RIJ            PIC 9(2)  VALUE 1.
       01 WS-AANTAL-OP-PAGINA   PIC 9(2)  VALUE 0.
       01 WS-I                  PIC 9(2)  VALUE 0.
       01 WS-EOF                PIC 9(1)  VALUE 0.
       01 WS-STOP               PIC 9(1)  VALUE 0.
       01 WS-DETAIL-STOP        PIC 9(1)  VALUE 0.
       01 WS-HERLAAD-NODIG      PIC 9(1)  VALUE 0.

      * Schermtabel voor overzicht (12 regels)
       01 TBL-KLANT-ID          PIC 9(4)       OCCURS 12 TIMES.
       01 TBL-KLANT-NAAM        PIC X(20)      OCCURS 12 TIMES.
       01 TBL-KLANT-SALDO       PIC 9(5)V99    OCCURS 12 TIMES.
       01 TBL-SEL               PIC 9(1)  OCCURS 12 TIMES.

      * Detailvelden voor Toevoegen / Wijzigen / Verwijderen
       01 DET-KLANT-ID          PIC 9(4)       VALUE ZEROS.
       01 DET-KLANT-NAAM        PIC X(20)      VALUE SPACES.
       01 DET-KLANT-SALDO       PIC 9(5)V99    VALUE ZEROS.

       SCREEN SECTION.
       01 OVERZICHT-SCHERM.
          05 BLANK SCREEN.
          05 BOX LINE 1 COLUMN 2 WIDTH 78 HEIGHT 22 FOREGROUND-COLOR 6.
          05 LINE 2 COLUMN 4 VALUE "OVERZICHT DATA"
             FOREGROUND-COLOR 2 HIGHLIGHT.
          05 HLINE LINE 3 COLUMN 3 WIDTH 76 FOREGROUND-COLOR 6.
          05 LINE 4 COLUMN 4 VALUE "ID" FOREGROUND-COLOR 3.
          05 LINE 4 COLUMN 10 VALUE "NAAM" FOREGROUND-COLOR 3.
          05 LINE 4 COLUMN 32 VALUE "SALDO" FOREGROUND-COLOR 3.
          05 HLINE LINE 5 COLUMN 3 WIDTH 76 FOREGROUND-COLOR 6.
          05 LINE 6 COLUMN 4 PIC 9(4) FROM TBL-KLANT-ID
             OCCURS 12 BLANK WHEN ZERO REVERSE-VIDEO USING TBL-SEL.
          05 LINE 6 COLUMN 10 PIC X(20) FROM TBL-KLANT-NAAM
             OCCURS 12 REVERSE-VIDEO USING TBL-SEL.
          05 LINE 6 COLUMN 32 PIC 9(5)V99 FROM TBL-KLANT-SALDO
             OCCURS 12 BLANK WHEN ZERO REVERSE-VIDEO USING TBL-SEL.
          05 HLINE LINE 18 COLUMN 3 WIDTH 76 FOREGROUND-COLOR 6.
          05 LINE 19 COLUMN 4 PIC X(65) FROM WS-MELDING
             FOREGROUND-COLOR 3 HIGHLIGHT.
          05 HLINE LINE 20 COLUMN 3 WIDTH 76 FOREGROUND-COLOR 6.
          05 LINE 21 COLUMN 4
             VALUE "F2:Nieuw  F3:Wijzig  F4:Verwijder  PgUp/PgDn:Blader  ESC:Stop"
             FOREGROUND-COLOR 7.

       01 DETAIL-SCHERM.
          05 BLANK SCREEN.
          05 BOX LINE 1 COLUMN 2 WIDTH 74 HEIGHT 14 FOREGROUND-COLOR 6.
          05 LINE 2 COLUMN 4 VALUE "DATA - "
             FOREGROUND-COLOR 2 HIGHLIGHT.
          05 LINE 2 COLUMN 16 PIC X(10) FROM WS-MODUS
             FOREGROUND-COLOR 2 HIGHLIGHT.
          05 HLINE LINE 3 COLUMN 3 WIDTH 72 FOREGROUND-COLOR 6.
          05 LINE 5 COLUMN 4 VALUE "Id:                   " FOREGROUND-COLOR 3.
          05 LINE 5 COLUMN 27 PIC 9(4) USING DET-KLANT-ID
             HIGHLIGHT.
          05 LINE 7 COLUMN 4 VALUE "Naam:                 " FOREGROUND-COLOR 3.
          05 LINE 7 COLUMN 27 PIC X(20) USING DET-KLANT-NAAM
             HIGHLIGHT.
          05 LINE 9 COLUMN 4 VALUE "Saldo:                " FOREGROUND-COLOR 3.
          05 LINE 9 COLUMN 27 PIC 9(5)V99 USING DET-KLANT-SALDO
             HIGHLIGHT.
          05 HLINE LINE 11 COLUMN 3 WIDTH 72 FOREGROUND-COLOR 6.
          05 LINE 12 COLUMN 4 PIC X(65) FROM WS-MELDING
             FOREGROUND-COLOR 4 HIGHLIGHT BLINK.
          05 HLINE LINE 13 COLUMN 3 WIDTH 72 FOREGROUND-COLOR 6.
          05 LINE 14 COLUMN 4 VALUE "ENTER: Opslaan   ESC: Annuleren"
             FOREGROUND-COLOR 7.

       01 VERWIJDER-SCHERM.
          05 BLANK SCREEN.
          05 BOX LINE 1 COLUMN 2 WIDTH 74 HEIGHT 12 FOREGROUND-COLOR 4.
          05 LINE 2 COLUMN 4 VALUE "VERWIJDER DATA BEVESTIGEN"
             FOREGROUND-COLOR 4 HIGHLIGHT.
          05 HLINE LINE 3 COLUMN 3 WIDTH 72 FOREGROUND-COLOR 4.
          05 LINE 5 COLUMN 4 VALUE "Id:                   " FOREGROUND-COLOR 3.
          05 LINE 5 COLUMN 27 PIC 9(4) FROM DET-KLANT-ID.
          05 LINE 6 COLUMN 4 VALUE "Naam:                 " FOREGROUND-COLOR 3.
          05 LINE 6 COLUMN 27 PIC X(20) FROM DET-KLANT-NAAM.
          05 LINE 7 COLUMN 4 VALUE "Saldo:                " FOREGROUND-COLOR 3.
          05 LINE 7 COLUMN 27 PIC 9(5)V99 FROM DET-KLANT-SALDO.
          05 HLINE LINE 9 COLUMN 3 WIDTH 72 FOREGROUND-COLOR 4.
          05 LINE 10 COLUMN 4 VALUE "Zeker verwijderen? (J/N):"
             FOREGROUND-COLOR 7 HIGHLIGHT.
          05 LINE 10 COLUMN 31 PIC X(1) USING WS-BEVESTIG AUTO HIGHLIGHT.
          05 LINE 11 COLUMN 4 VALUE "ENTER: Bevestigen   ESC: Annuleren"
             FOREGROUND-COLOR 7.

       PROCEDURE DIVISION.
           OPEN I-O DATA-FILE.
           IF WS-FILE-STATUS <> "00"
               OPEN OUTPUT DATA-FILE
               CLOSE DATA-FILE
               OPEN I-O DATA-FILE
           END-IF.

           PERFORM LAAD-EERSTE-PAGINA.

           PERFORM UNTIL WS-STOP = 1
               PERFORM UPDATE-SELECTIE-VLAG
               DISPLAY OVERZICHT-SCHERM
               ACCEPT OVERZICHT-SCHERM

               EVALUATE TRUE
                   WHEN KEY-ESC
                       MOVE 1 TO WS-STOP

                   WHEN KEY-DOWN
                       IF WS-SEL-RIJ < WS-AANTAL-OP-PAGINA
                           ADD 1 TO WS-SEL-RIJ
                       ELSE
                           PERFORM LAAD-VOLGENDE-PAGINA
                       END-IF

                   WHEN KEY-UP
                       IF WS-SEL-RIJ > 1
                           SUBTRACT 1 FROM WS-SEL-RIJ
                       ELSE
                           PERFORM LAAD-VORIGE-PAGINA
                       END-IF

                   WHEN KEY-PAGEDOWN
                       PERFORM LAAD-VOLGENDE-PAGINA

                   WHEN KEY-PAGEUP
                       PERFORM LAAD-VORIGE-PAGINA

                   WHEN KEY-F2
                       PERFORM ACTIE-TOEVOEGEN

                   WHEN KEY-F3
                       IF WS-AANTAL-OP-PAGINA > 0
                           PERFORM ACTIE-WIJZIGEN
                       END-IF

                   WHEN KEY-F4
                       IF WS-AANTAL-OP-PAGINA > 0
                           PERFORM ACTIE-VERWIJDEREN
                       END-IF
               END-EVALUATE
           END-PERFORM.

           CLOSE DATA-FILE.
           STOP RUN.

       LAAD-EERSTE-PAGINA.
           INITIALIZE TBL-KLANT-ID.
           INITIALIZE TBL-KLANT-NAAM.
           INITIALIZE TBL-KLANT-SALDO.
           MOVE 0 TO WS-AANTAL-OP-PAGINA.
           MOVE 1 TO WS-SEL-RIJ.
           INITIALIZE KLANT-RECORD.
           START DATA-FILE KEY >= KLANT-ID
               INVALID KEY
                   EXIT PARAGRAPH
           END-START.
           PERFORM VUL-PAGINA-VOORUIT.

       LAAD-VOLGENDE-PAGINA.
           IF WS-AANTAL-OP-PAGINA < 12
               EXIT PARAGRAPH
           END-IF.
           MOVE TBL-KLANT-ID(WS-AANTAL-OP-PAGINA) TO KLANT-ID.
           START DATA-FILE KEY > KLANT-ID
               INVALID KEY
                   EXIT PARAGRAPH
           END-START.
           MOVE 1 TO WS-SEL-RIJ.
           PERFORM VUL-PAGINA-VOORUIT.

       LAAD-VORIGE-PAGINA.
           IF WS-AANTAL-OP-PAGINA = 0
               EXIT PARAGRAPH
           END-IF.
           MOVE TBL-KLANT-ID(1) TO KLANT-ID.
           START DATA-FILE KEY < KLANT-ID
               INVALID KEY
                   EXIT PARAGRAPH
           END-START.
           MOVE 0 TO WS-EOF.
           MOVE 0 TO WS-I.
           PERFORM UNTIL WS-EOF = 1 OR WS-I >= 12
               READ DATA-FILE PREVIOUS RECORD
                   AT END MOVE 1 TO WS-EOF
                   NOT AT END ADD 1 TO WS-I
               END-READ
           END-PERFORM.
           IF WS-I > 0
               START DATA-FILE KEY >= KLANT-ID
                   INVALID KEY EXIT PARAGRAPH
               END-START
               MOVE 1 TO WS-SEL-RIJ
               PERFORM VUL-PAGINA-VOORUIT
           END-IF.

       VUL-PAGINA-VOORUIT.
           INITIALIZE TBL-KLANT-ID.
           INITIALIZE TBL-KLANT-NAAM.
           INITIALIZE TBL-KLANT-SALDO.
           MOVE 0 TO WS-AANTAL-OP-PAGINA.
           MOVE 0 TO WS-EOF.
           PERFORM UNTIL WS-EOF = 1 OR WS-AANTAL-OP-PAGINA >= 12
               READ DATA-FILE NEXT RECORD
                   AT END
                       MOVE 1 TO WS-EOF
                   NOT AT END
                       ADD 1 TO WS-AANTAL-OP-PAGINA
                       MOVE KLANT-ID TO TBL-KLANT-ID(WS-AANTAL-OP-PAGINA)
                       MOVE KLANT-NAAM TO TBL-KLANT-NAAM(WS-AANTAL-OP-PAGINA)
                       MOVE KLANT-SALDO TO TBL-KLANT-SALDO(WS-AANTAL-OP-PAGINA)
               END-READ
           END-PERFORM.

       ACTIE-TOEVOEGEN.
           MOVE "TOEVOEGEN" TO WS-MODUS.
           MOVE SPACES TO WS-MELDING.
           INITIALIZE DET-KLANT-ID.
           INITIALIZE DET-KLANT-NAAM.
           INITIALIZE DET-KLANT-SALDO.
           MOVE 0 TO WS-DETAIL-STOP.
           MOVE 0 TO WS-HERLAAD-NODIG.
           PERFORM UNTIL WS-DETAIL-STOP = 1
               DISPLAY DETAIL-SCHERM
               ACCEPT DETAIL-SCHERM
               IF KEY-ESC
                   MOVE "Toevoegen geannuleerd." TO WS-MELDING
                   MOVE 1 TO WS-DETAIL-STOP
               ELSE
                   MOVE DET-KLANT-ID TO KLANT-ID
                   MOVE DET-KLANT-NAAM TO KLANT-NAAM
                   MOVE DET-KLANT-SALDO TO KLANT-SALDO
                   WRITE KLANT-RECORD
                       INVALID KEY
                           MOVE "Fout: Sleutel bestaat al!" TO WS-MELDING
                       NOT INVALID KEY
                           MOVE "Record succesvol toegevoegd." TO WS-MELDING
                           MOVE 1 TO WS-DETAIL-STOP
                           MOVE 1 TO WS-HERLAAD-NODIG
                   END-WRITE
               END-IF
           END-PERFORM.
           IF WS-HERLAAD-NODIG = 1
               PERFORM LAAD-EERSTE-PAGINA
           END-IF.

       ACTIE-WIJZIGEN.
           MOVE "WIJZIGEN" TO WS-MODUS.
           MOVE SPACES TO WS-MELDING.
           MOVE TBL-KLANT-ID(WS-SEL-RIJ) TO DET-KLANT-ID.
           MOVE TBL-KLANT-NAAM(WS-SEL-RIJ) TO DET-KLANT-NAAM.
           MOVE TBL-KLANT-SALDO(WS-SEL-RIJ) TO DET-KLANT-SALDO.
           MOVE 0 TO WS-DETAIL-STOP.
           MOVE 0 TO WS-HERLAAD-NODIG.
           PERFORM UNTIL WS-DETAIL-STOP = 1
               DISPLAY DETAIL-SCHERM
               ACCEPT DETAIL-SCHERM
               IF KEY-ESC
                   MOVE "Wijzigen geannuleerd." TO WS-MELDING
                   MOVE 1 TO WS-DETAIL-STOP
               ELSE
                   MOVE DET-KLANT-ID TO KLANT-ID
                   MOVE DET-KLANT-NAAM TO KLANT-NAAM
                   MOVE DET-KLANT-SALDO TO KLANT-SALDO
                   REWRITE KLANT-RECORD
                       INVALID KEY
                           MOVE "Fout: Record niet gevonden." TO WS-MELDING
                       NOT INVALID KEY
                           MOVE "Record succesvol gewijzigd." TO WS-MELDING
                           MOVE 1 TO WS-DETAIL-STOP
                           MOVE 1 TO WS-HERLAAD-NODIG
                   END-REWRITE
               END-IF
           END-PERFORM.
           IF WS-HERLAAD-NODIG = 1
               PERFORM LAAD-EERSTE-PAGINA
           END-IF.

       ACTIE-VERWIJDEREN.
           MOVE TBL-KLANT-ID(WS-SEL-RIJ) TO DET-KLANT-ID.
           MOVE TBL-KLANT-NAAM(WS-SEL-RIJ) TO DET-KLANT-NAAM.
           MOVE TBL-KLANT-SALDO(WS-SEL-RIJ) TO DET-KLANT-SALDO.
           MOVE "N" TO WS-BEVESTIG.
           MOVE 0 TO WS-HERLAAD-NODIG.
           DISPLAY VERWIJDER-SCHERM.
           ACCEPT VERWIJDER-SCHERM.
           IF NOT KEY-ESC AND (WS-BEVESTIG = "J" OR WS-BEVESTIG = "j")
               MOVE DET-KLANT-ID TO KLANT-ID
               DELETE DATA-FILE RECORD
                   INVALID KEY
                       MOVE "Fout bij verwijderen van record." TO WS-MELDING
                   NOT INVALID KEY
                       MOVE "Record verwijderd." TO WS-MELDING
                       MOVE 1 TO WS-HERLAAD-NODIG
               END-DELETE
           ELSE
               MOVE "Verwijderen geannuleerd." TO WS-MELDING
           END-IF.
           IF WS-HERLAAD-NODIG = 1
               PERFORM LAAD-EERSTE-PAGINA
           END-IF.

       UPDATE-SELECTIE-VLAG.
           PERFORM VARYING WS-I FROM 1 BY 1 UNTIL WS-I > 12
               IF WS-I = WS-SEL-RIJ AND WS-AANTAL-OP-PAGINA > 0
                   MOVE 1 TO TBL-SEL(WS-I)
               ELSE
                   MOVE 0 TO TBL-SEL(WS-I)
               END-IF
           END-PERFORM.
