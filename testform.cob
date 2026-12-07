       IDENTIFICATION DIVISION.
       PROGRAM-ID. KLANT-BEHEER.

       ENVIRONMENT DIVISION.
       INPUT-OUTPUT SECTION.
       FILE-CONTROL.
           SELECT KLANT-BESTAND ASSIGN TO "klanten.dat"
               ORGANIZATION IS INDEXED
               ACCESS MODE IS DYNAMIC
               RECORD KEY IS FD-KLANT-ID
               FILE STATUS IS WS-FILE-STATUS.

       DATA DIVISION.
       FILE SECTION.
       FD KLANT-BESTAND.
       01 FD-KLANT-RECORD.
          05 FD-KLANT-ID     PIC 9(4).
          05 FD-KLANT-NAAM   PIC X(20).
          05 FD-KLANT-SALDO  PIC 9(5)V99.

       WORKING-STORAGE SECTION.
       01 WS-FILE-STATUS     PIC X(2)  VALUE "00".
       01 WS-MELDING         PIC X(40) VALUE "Voer ID in en kies een actie".

       01 WS-KLANT.
          05 WS-KLANT-ID     PIC 9(4)    VALUE 1001.
          05 WS-KLANT-NAAM   PIC X(20)   VALUE SPACES.
          05 WS-KLANT-SALDO  PIC 9(5)V99 VALUE 0.

       SCREEN SECTION.
       01 HOOFD-SCHERM.
          05 BLANK SCREEN.
          05 BOX LINE 2 COLUMN 3 WIDTH 54 HEIGHT 12 FOREGROUND-COLOR 6.
          05 LINE 3 COLUMN 5 VALUE "KLANTBEHEER (B-TREE + NCURSES)"
             FOREGROUND-COLOR 7 BACKGROUND-COLOR 4.
          05 LINE 5 COLUMN 5 VALUE "Klant ID :" FOREGROUND-COLOR 3.
          05 LINE 5 COLUMN 17 PIC 9(4) USING WS-KLANT-ID
             FOREGROUND-COLOR 7 BACKGROUND-COLOR 1.
          05 LINE 6 COLUMN 5 VALUE "Naam     :" FOREGROUND-COLOR 3.
          05 LINE 6 COLUMN 17 PIC X(20) USING WS-KLANT-NAAM
             FOREGROUND-COLOR 7 BACKGROUND-COLOR 1.
          05 LINE 7 COLUMN 5 VALUE "Saldo    :" FOREGROUND-COLOR 3.
          05 LINE 7 COLUMN 17 PIC 9(5)V99 USING WS-KLANT-SALDO
             FOREGROUND-COLOR 2 BACKGROUND-COLOR 1.
          05 LINE 9 COLUMN 5 PIC X(40) FROM WS-MELDING
             FOREGROUND-COLOR 6.
          05 LINE 11 COLUMN 5 VALUE "[F2] Zoek [F3] Nieuw [F4] Wijzig [F5] Wis [ESC] Stop"
             FOREGROUND-COLOR 3.

       PROCEDURE DIVISION.
           OPEN I-O KLANT-BESTAND.
           PERFORM UNTIL WS-CRT-STATUS = 2005
              DISPLAY HOOFD-SCHERM
              ACCEPT HOOFD-SCHERM
              EVALUATE WS-CRT-STATUS
                 WHEN 1002
                    PERFORM ZOEK-KLANT
                 WHEN 1003
                    PERFORM NIEUWE-KLANT
                 WHEN 1004
                    PERFORM WIJZIG-KLANT
                 WHEN 1005
                    PERFORM VERWIJDER-KLANT
              END-EVALUATE
           END-PERFORM.
           CLOSE KLANT-BESTAND.
           STOP RUN.

       ZOEK-KLANT.
           MOVE WS-KLANT-ID TO FD-KLANT-ID.
           READ KLANT-BESTAND
              INVALID KEY
                 MOVE "Klant niet gevonden!" TO WS-MELDING
              NOT INVALID KEY
                 MOVE FD-KLANT-RECORD TO WS-KLANT
                 MOVE "Klant geladen." TO WS-MELDING
           END-READ.

       NIEUWE-KLANT.
           MOVE WS-KLANT TO FD-KLANT-RECORD.
           WRITE FD-KLANT-RECORD
              INVALID KEY
                 MOVE "Fout: Klant ID bestaat al!" TO WS-MELDING
              NOT INVALID KEY
                 MOVE "Nieuwe klant opgeslagen." TO WS-MELDING
           END-WRITE.

       WIJZIG-KLANT.
           MOVE WS-KLANT TO FD-KLANT-RECORD.
           REWRITE FD-KLANT-RECORD
              INVALID KEY
                 MOVE "Fout: Kan niet wijzigen (onbekend ID)." TO WS-MELDING
              NOT INVALID KEY
                 MOVE "Klantgegevens bijgewerkt." TO WS-MELDING
           END-REWRITE.

       VERWIJDER-KLANT.
           MOVE WS-KLANT-ID TO FD-KLANT-ID.
           DELETE KLANT-BESTAND RECORD
              INVALID KEY
                 MOVE "Fout: Klant niet gevonden." TO WS-MELDING
              NOT INVALID KEY
                 MOVE "Klant verwijderd." TO WS-MELDING
           END-DELETE.
