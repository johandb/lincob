       IDENTIFICATION DIVISION.
       PROGRAM-ID. PACE.
       AUTHOR. WANG-SIMULATIE.

       ENVIRONMENT DIVISION.
       INPUT-OUTPUT SECTION.
       FILE-CONTROL.
           SELECT DICT-MASTER-FILE ASSIGN TO "DICTLIST.DAT"
               ORGANIZATION IS INDEXED
               ACCESS MODE IS DYNAMIC
               RECORD KEY IS DM-DICT-NAME
               FILE STATUS IS WS-FILE-STATUS.

       DATA DIVISION.
       FILE SECTION.
       FD  DICT-MASTER-FILE.
       01  DICT-MASTER-RECORD.
           05 DM-DICT-NAME          PIC X(8).
           05 DM-DESCRIPTION        PIC X(40).
           05 DM-CREATED-DATE       PIC 9(8).

       WORKING-STORAGE SECTION.
       01  WS-FILE-STATUS           PIC XX.
       01  WS-USER-INPUT            PIC X(8)  VALUE SPACES.
       01  WS-NEW-NAME              PIC X(8)  VALUE SPACES.
       01  WS-NEW-DESC              PIC X(40) VALUE SPACES.
       01  WS-EDIT-NAME             PIC X(8)  VALUE SPACES.
       01  WS-EDIT-DESC             PIC X(40) VALUE SPACES.
       01  WS-BEVESTIG              PIC X(1)  VALUE "N".
       01  WS-MESSAGE               PIC X(70) VALUE SPACES.
       01  WS-EOF                   PIC X     VALUE "N".
       01  WS-IDX                   PIC 99    VALUE 0.
       01  WS-AANTAL-DICTS          PIC 99    VALUE 0.
       01  WS-SEL-RIJ               PIC 99    VALUE 1.
       01  WS-DATE-YYYYMMDD         PIC 9(8)  VALUE 0.
       01  WS-SUB-KLAAR             PIC 9(1)  VALUE 0.

       01  WS-T-NUM                 PIC Z9    OCCURS 10 TIMES.
       01  WS-T-DOT                 PIC X     OCCURS 10 TIMES.
       01  WS-T-NAME                PIC X(8)  OCCURS 10 TIMES.
       01  WS-T-DESC                PIC X(40) OCCURS 10 TIMES.
       01  TBL-SEL                  PIC 9(1)  OCCURS 10 TIMES.

       01  WS-CALL-DICT-NAME        PIC X(8)  VALUE SPACES.
       01  WS-CALL-DICT-DESC        PIC X(40) VALUE SPACES.

       SCREEN SECTION.
       01  MAIN-MENU-SCREEN.
           05 BLANK SCREEN.
           05 BOX LINE 1 COLUMN 1 WIDTH 80 HEIGHT 23 FOREGROUND-COLOR 2.
           05 LINE 2 COL 3 VALUE "WANG VS - PACE DATA DICTIONARY MANAGER"
              FOREGROUND-COLOR 2 HIGHLIGHT.
           05 LINE 2 COL 62 VALUE "DATUM: " FOREGROUND-COLOR 2.
           05 LINE 2 COL 69 PIC 9(8) FROM WS-DATE-YYYYMMDD FOREGROUND-COLOR 2.
           05 HLINE LINE 3 COL 2 WIDTH 78 FOREGROUND-COLOR 2.

           05 LINE 5 COL 3 VALUE "NIEUWE / ZOEK NAAM : [" FOREGROUND-COLOR 2.
           05 LINE 5 COL 25 PIC X(8) USING WS-USER-INPUT
              FOREGROUND-COLOR 0 BACKGROUND-COLOR 2 HIGHLIGHT.
           05 LINE 5 COL 33 VALUE "] (Leeg + ENTER = kies uit lijst)"
              FOREGROUND-COLOR 2.

           05 LINE 7 COL 3 VALUE "BESTAANDE DICTIONARIES:"
              FOREGROUND-COLOR 2 HIGHLIGHT.
           05 HLINE LINE 8 COL 2 WIDTH 78 FOREGROUND-COLOR 2.

           05 LINE 9 COL 4  PIC Z9    FROM WS-T-NUM  OCCURS 10
              BLANK WHEN ZERO FOREGROUND-COLOR 2 REVERSE-VIDEO USING TBL-SEL.
           05 LINE 9 COL 6  PIC X     FROM WS-T-DOT  OCCURS 10
              FOREGROUND-COLOR 2 REVERSE-VIDEO USING TBL-SEL.
           05 LINE 9 COL 8  PIC X(8)  FROM WS-T-NAME OCCURS 10
              FOREGROUND-COLOR 2 HIGHLIGHT REVERSE-VIDEO USING TBL-SEL.
           05 LINE 9 COL 18 PIC X(40) FROM WS-T-DESC OCCURS 10
              FOREGROUND-COLOR 2 REVERSE-VIDEO USING TBL-SEL.

           05 HLINE LINE 19 COL 2 WIDTH 78 FOREGROUND-COLOR 2.
           05 LINE 20 COL 3 VALUE "MELDING: " FOREGROUND-COLOR 2 HIGHLIGHT.
           05 LINE 20 COL 12 PIC X(65) FROM WS-MESSAGE FOREGROUND-COLOR 6 HIGHLIGHT.

           05 HLINE LINE 21 COL 2 WIDTH 78 FOREGROUND-COLOR 2.
           05 LINE 22 COL 3 VALUE "[F2]Nw [F6]Tabellen [F8]Del [F9]Wijz [F3]Stop"
              FOREGROUND-COLOR 2 HIGHLIGHT.

       01  NIEUW-DICT-SCREEN.
           05 BLANK SCREEN.
           05 BOX LINE 1 COLUMN 1 WIDTH 80 HEIGHT 14 FOREGROUND-COLOR 2.
           05 LINE 2 COL 3 VALUE "WANG VS - NIEUWE DICTIONARY AANMAKEN"
              FOREGROUND-COLOR 2 HIGHLIGHT.
           05 HLINE LINE 3 COL 2 WIDTH 78 FOREGROUND-COLOR 2.

           05 LINE 5 COL 3 VALUE "DICTIONARY NAAM :" FOREGROUND-COLOR 2.
           05 LINE 5 COL 22 PIC X(8) USING WS-NEW-NAME
              FOREGROUND-COLOR 0 BACKGROUND-COLOR 2 HIGHLIGHT.

           05 LINE 7 COL 3 VALUE "OMSCHRIJVING    :" FOREGROUND-COLOR 2.
           05 LINE 7 COL 22 PIC X(40) USING WS-NEW-DESC
              FOREGROUND-COLOR 0 BACKGROUND-COLOR 2 HIGHLIGHT.

           05 HLINE LINE 10 COL 2 WIDTH 78 FOREGROUND-COLOR 2.
           05 LINE 11 COL 3 VALUE "MELDING: " FOREGROUND-COLOR 2 HIGHLIGHT.
           05 LINE 11 COL 12 PIC X(65) FROM WS-MESSAGE FOREGROUND-COLOR 6 HIGHLIGHT.

           05 HLINE LINE 12 COL 2 WIDTH 78 FOREGROUND-COLOR 2.
           05 LINE 13 COL 3 VALUE "[ENTER] Opslaan   [ESC] Annuleren"
              FOREGROUND-COLOR 2 HIGHLIGHT.

       01  WIJZIG-DICT-SCREEN.
           05 BLANK SCREEN.
           05 BOX LINE 1 COLUMN 1 WIDTH 80 HEIGHT 14 FOREGROUND-COLOR 2.
           05 LINE 2 COL 3 VALUE "WANG VS - DICTIONARY WIJZIGEN"
              FOREGROUND-COLOR 2 HIGHLIGHT.
           05 HLINE LINE 3 COL 2 WIDTH 78 FOREGROUND-COLOR 2.

           05 LINE 5 COL 3 VALUE "DICTIONARY NAAM :" FOREGROUND-COLOR 2.
           05 LINE 5 COL 22 PIC X(8) FROM WS-EDIT-NAME
              FOREGROUND-COLOR 6 HIGHLIGHT.

           05 LINE 7 COL 3 VALUE "OMSCHRIJVING    :" FOREGROUND-COLOR 2.
           05 LINE 7 COL 22 PIC X(40) USING WS-EDIT-DESC
              FOREGROUND-COLOR 0 BACKGROUND-COLOR 2 HIGHLIGHT.

           05 HLINE LINE 10 COL 2 WIDTH 78 FOREGROUND-COLOR 2.
           05 LINE 11 COL 3 VALUE "MELDING: " FOREGROUND-COLOR 2 HIGHLIGHT.
           05 LINE 11 COL 12 PIC X(65) FROM WS-MESSAGE FOREGROUND-COLOR 6 HIGHLIGHT.

           05 HLINE LINE 12 COL 2 WIDTH 78 FOREGROUND-COLOR 2.
           05 LINE 13 COL 3 VALUE "[ENTER] Wijziging opslaan   [ESC] Annuleren"
              FOREGROUND-COLOR 2 HIGHLIGHT.

       01  VERWIJDER-DICT-SCREEN.
           05 BLANK SCREEN.
           05 BOX LINE 1 COLUMN 1 WIDTH 80 HEIGHT 13 FOREGROUND-COLOR 4.
           05 LINE 2 COL 3 VALUE "WANG VS - DICTIONARY VERWIJDEREN"
              FOREGROUND-COLOR 4 HIGHLIGHT.
           05 HLINE LINE 3 COL 2 WIDTH 78 FOREGROUND-COLOR 4.

           05 LINE 5 COL 3 VALUE "DICTIONARY NAAM :" FOREGROUND-COLOR 2.
           05 LINE 5 COL 22 PIC X(8) FROM WS-EDIT-NAME
              FOREGROUND-COLOR 6 HIGHLIGHT.

           05 LINE 7 COL 3 VALUE "OMSCHRIJVING    :" FOREGROUND-COLOR 2.
           05 LINE 7 COL 22 PIC X(40) FROM WS-EDIT-DESC
              FOREGROUND-COLOR 7.

           05 HLINE LINE 9 COL 2 WIDTH 78 FOREGROUND-COLOR 4.
           05 LINE 10 COL 3 VALUE "Zeker verwijderen? (J/N) :"
              FOREGROUND-COLOR 4 HIGHLIGHT.
           05 LINE 10 COL 30 PIC X(1) USING WS-BEVESTIG
              AUTO FOREGROUND-COLOR 0 BACKGROUND-COLOR 4 HIGHLIGHT.

           05 HLINE LINE 11 COL 2 WIDTH 78 FOREGROUND-COLOR 4.
           05 LINE 12 COL 3 VALUE "[ENTER] Bevestigen   [ESC] Annuleren"
              FOREGROUND-COLOR 7.

       PROCEDURE DIVISION.
       MAIN-LOGIC.
           ACCEPT WS-DATE-YYYYMMDD FROM DATE YYYYMMDD.

           PERFORM INIT-MASTER-FILE.
           PERFORM LOAD-DICTIONARIES.
           MOVE "F6: Tabellen & Velden | F2: Nieuw | F9: Wijzig | F8: Del"
             TO WS-MESSAGE.

           PERFORM UNTIL KEY-F3 OR KEY-ESC
               PERFORM UPDATE-SELECTIE-VLAG
               MOVE SPACES TO WS-USER-INPUT
               DISPLAY MAIN-MENU-SCREEN
               ACCEPT MAIN-MENU-SCREEN

               EVALUATE TRUE
                   WHEN KEY-DOWN
                       IF WS-SEL-RIJ < WS-AANTAL-DICTS
                           ADD 1 TO WS-SEL-RIJ
                       END-IF
                   WHEN KEY-UP
                       IF WS-SEL-RIJ > 1
                           SUBTRACT 1 FROM WS-SEL-RIJ
                       END-IF
                   WHEN KEY-F2
                       MOVE SPACES TO WS-NEW-NAME
                       PERFORM OPEN-TOEVOEG-SCHERM
                   WHEN KEY-F6
                       IF WS-AANTAL-DICTS > 0
                           MOVE WS-T-NAME(WS-SEL-RIJ) TO WS-CALL-DICT-NAME
                           MOVE WS-T-DESC(WS-SEL-RIJ) TO WS-CALL-DICT-DESC
                           CALL "PACE-DICT" USING WS-CALL-DICT-NAME WS-CALL-DICT-DESC
                           SET KEY-ENTER TO TRUE
                           MOVE "Terug in hoofdmenu." TO WS-MESSAGE
                       END-IF
                   WHEN KEY-F9
                       IF WS-AANTAL-DICTS > 0
                           PERFORM OPEN-WIJZIG-SCHERM
                       END-IF
                   WHEN KEY-F8
                       IF WS-AANTAL-DICTS > 0
                           PERFORM OPEN-VERWIJDER-SCHERM
                       END-IF
                   WHEN KEY-ENTER
                       PERFORM VERWERK-ENTER
               END-EVALUATE
           END-PERFORM.

           STOP RUN.

       INIT-MASTER-FILE.
           OPEN I-O DICT-MASTER-FILE.
           IF WS-FILE-STATUS = "35"
               OPEN OUTPUT DICT-MASTER-FILE
               MOVE "KLANTDB" TO DM-DICT-NAME
               MOVE "Standaard Klant- en Adresdatabase" TO DM-DESCRIPTION
               MOVE WS-DATE-YYYYMMDD TO DM-CREATED-DATE
               WRITE DICT-MASTER-RECORD
               CLOSE DICT-MASTER-FILE
           ELSE
               CLOSE DICT-MASTER-FILE
           END-IF.

       LOAD-DICTIONARIES.
           INITIALIZE WS-T-NUM.
           INITIALIZE WS-T-DOT.
           INITIALIZE WS-T-NAME.
           INITIALIZE WS-T-DESC.
           MOVE 0 TO WS-AANTAL-DICTS.

           OPEN INPUT DICT-MASTER-FILE.
           MOVE "N" TO WS-EOF.

           PERFORM UNTIL WS-EOF = "Y" OR WS-AANTAL-DICTS >= 10
               READ DICT-MASTER-FILE NEXT RECORD
                   AT END MOVE "Y" TO WS-EOF
                   NOT AT END
                       ADD 1 TO WS-AANTAL-DICTS
                       MOVE WS-AANTAL-DICTS TO WS-T-NUM(WS-AANTAL-DICTS)
                       MOVE "." TO WS-T-DOT(WS-AANTAL-DICTS)
                       MOVE DM-DICT-NAME TO WS-T-NAME(WS-AANTAL-DICTS)
                       MOVE DM-DESCRIPTION TO WS-T-DESC(WS-AANTAL-DICTS)
               END-READ
           END-PERFORM.
           CLOSE DICT-MASTER-FILE.

           IF WS-AANTAL-DICTS = 0
               MOVE 1 TO WS-SEL-RIJ
           ELSE
               IF WS-SEL-RIJ > WS-AANTAL-DICTS
                   MOVE WS-AANTAL-DICTS TO WS-SEL-RIJ
               END-IF
           END-IF.

       UPDATE-SELECTIE-VLAG.
           PERFORM VARYING WS-IDX FROM 1 BY 1 UNTIL WS-IDX > 10
               IF WS-IDX = WS-SEL-RIJ AND WS-AANTAL-DICTS > 0
                   MOVE 1 TO TBL-SEL(WS-IDX)
               ELSE
                   MOVE 0 TO TBL-SEL(WS-IDX)
               END-IF
           END-PERFORM.

       VERWERK-ENTER.
           MOVE FUNCTION UPPER-CASE(WS-USER-INPUT) TO WS-USER-INPUT.

           IF WS-USER-INPUT = SPACES
               IF WS-AANTAL-DICTS > 0
                   MOVE WS-T-NAME(WS-SEL-RIJ) TO WS-CALL-DICT-NAME
                   MOVE WS-T-DESC(WS-SEL-RIJ) TO WS-CALL-DICT-DESC
                   CALL "PACE-DICT" USING WS-CALL-DICT-NAME WS-CALL-DICT-DESC
                   SET KEY-ENTER TO TRUE
                   MOVE "Terug in hoofdmenu." TO WS-MESSAGE
               ELSE
                   MOVE "Lijst is leeg. Typ een naam om aan te maken."
                     TO WS-MESSAGE
               END-IF
               EXIT PARAGRAPH
           END-IF.

           OPEN INPUT DICT-MASTER-FILE.
           MOVE WS-USER-INPUT TO DM-DICT-NAME.
           READ DICT-MASTER-FILE
               INVALID KEY
                   CLOSE DICT-MASTER-FILE
                   MOVE WS-USER-INPUT TO WS-NEW-NAME
                   PERFORM OPEN-TOEVOEG-SCHERM
               NOT INVALID KEY
                   CLOSE DICT-MASTER-FILE
                   MOVE DM-DICT-NAME TO WS-CALL-DICT-NAME
                   MOVE DM-DESCRIPTION TO WS-CALL-DICT-DESC
                   CALL "PACE-DICT" USING WS-CALL-DICT-NAME WS-CALL-DICT-DESC
                   SET KEY-ENTER TO TRUE
                   MOVE "Terug in hoofdmenu." TO WS-MESSAGE
           END-READ.

       OPEN-TOEVOEG-SCHERM.
           MOVE SPACES TO WS-NEW-DESC.
           MOVE "Vul naam en omschrijving in en druk op ENTER."
             TO WS-MESSAGE.
           MOVE 0 TO WS-SUB-KLAAR.

           PERFORM UNTIL WS-SUB-KLAAR = 1
               DISPLAY NIEUW-DICT-SCREEN
               ACCEPT NIEUW-DICT-SCREEN

               IF KEY-ESC OR KEY-F3
                   MOVE "Aanmaken geannuleerd." TO WS-MESSAGE
                   MOVE 1 TO WS-SUB-KLAAR
               ELSE
                   MOVE FUNCTION UPPER-CASE(WS-NEW-NAME) TO WS-NEW-NAME
                   IF WS-NEW-NAME = SPACES
                       MOVE "Fout: Dictionary naam mag niet leeg zijn!"
                         TO WS-MESSAGE
                   ELSE
                       PERFORM OPSLAAN-NIEUWE-DICT
                   END-IF
               END-IF
           END-PERFORM.

       OPSLAAN-NIEUWE-DICT.
           OPEN I-O DICT-MASTER-FILE.
           MOVE WS-NEW-NAME TO DM-DICT-NAME.
           MOVE WS-NEW-DESC TO DM-DESCRIPTION.
           MOVE WS-DATE-YYYYMMDD TO DM-CREATED-DATE.
           WRITE DICT-MASTER-RECORD
               INVALID KEY
                   MOVE "Fout: Deze dictionary naam bestaat al!"
                     TO WS-MESSAGE
                   CLOSE DICT-MASTER-FILE
               NOT INVALID KEY
                   CLOSE DICT-MASTER-FILE
                   PERFORM LOAD-DICTIONARIES
                   STRING "Nieuwe dictionary '"
                          FUNCTION TRIM(WS-NEW-NAME)
                          "' opgeslagen!"
                          DELIMITED BY SIZE INTO WS-MESSAGE
                   MOVE 1 TO WS-SUB-KLAAR
           END-WRITE.

       OPEN-WIJZIG-SCHERM.
           MOVE WS-T-NAME(WS-SEL-RIJ) TO WS-EDIT-NAME.
           MOVE WS-T-DESC(WS-SEL-RIJ) TO WS-EDIT-DESC.
           MOVE "Pas de omschrijving aan en druk op ENTER."
             TO WS-MESSAGE.
           MOVE 0 TO WS-SUB-KLAAR.

           PERFORM UNTIL WS-SUB-KLAAR = 1
               DISPLAY WIJZIG-DICT-SCREEN
               ACCEPT WIJZIG-DICT-SCREEN

               IF KEY-ESC OR KEY-F3
                   MOVE "Wijzigen geannuleerd." TO WS-MESSAGE
                   MOVE 1 TO WS-SUB-KLAAR
               ELSE
                   OPEN I-O DICT-MASTER-FILE
                   MOVE WS-EDIT-NAME TO DM-DICT-NAME
                   READ DICT-MASTER-FILE
                       INVALID KEY
                           MOVE "Fout: Dictionary niet gevonden!"
                             TO WS-MESSAGE
                           CLOSE DICT-MASTER-FILE
                       NOT INVALID KEY
                           MOVE WS-EDIT-DESC TO DM-DESCRIPTION
                           REWRITE DICT-MASTER-RECORD
                           CLOSE DICT-MASTER-FILE
                           PERFORM LOAD-DICTIONARIES
                           STRING "Dictionary '"
                                  FUNCTION TRIM(WS-EDIT-NAME)
                                  "' gewijzigd!"
                                  DELIMITED BY SIZE INTO WS-MESSAGE
                           MOVE 1 TO WS-SUB-KLAAR
                   END-READ
               END-IF
           END-PERFORM.

       OPEN-VERWIJDER-SCHERM.
           MOVE WS-T-NAME(WS-SEL-RIJ) TO WS-EDIT-NAME.
           MOVE WS-T-DESC(WS-SEL-RIJ) TO WS-EDIT-DESC.
           MOVE "N" TO WS-BEVESTIG.

           DISPLAY VERWIJDER-DICT-SCREEN.
           ACCEPT VERWIJDER-DICT-SCREEN.

           IF NOT KEY-ESC AND NOT KEY-F3 AND (WS-BEVESTIG = "J" OR WS-BEVESTIG = "j")
               OPEN I-O DICT-MASTER-FILE
               MOVE WS-EDIT-NAME TO DM-DICT-NAME
               DELETE DICT-MASTER-FILE RECORD
                   INVALID KEY
                       MOVE "Fout bij verwijderen van dictionary."
                         TO WS-MESSAGE
                   NOT INVALID KEY
                       STRING "Dictionary '"
                              FUNCTION TRIM(WS-EDIT-NAME)
                              "' verwijderd."
                              DELIMITED BY SIZE INTO WS-MESSAGE
               END-DELETE
               CLOSE DICT-MASTER-FILE
               PERFORM LOAD-DICTIONARIES
           ELSE
               MOVE "Verwijderen geannuleerd." TO WS-MESSAGE
           END-IF.
