       IDENTIFICATION DIVISION.
       PROGRAM-ID. PACE-DICT.
       AUTHOR. LINCOB-SIMULATIE.

       ENVIRONMENT DIVISION.
       INPUT-OUTPUT SECTION.
       FILE-CONTROL.
           SELECT DICT-TABLE-FILE ASSIGN TO "DICTTABL.DAT"
               ORGANIZATION IS INDEXED
               ACCESS MODE IS DYNAMIC
               RECORD KEY IS DT-TABLE-NAME
               FILE STATUS IS WS-TBL-STATUS.

           SELECT DICT-FIELD-FILE ASSIGN TO "DICTFLDS.DAT"
               ORGANIZATION IS INDEXED
               ACCESS MODE IS DYNAMIC
               RECORD KEY IS DF-KEY
               FILE STATUS IS WS-FLD-STATUS.

       DATA DIVISION.
       FILE SECTION.
       FD  DICT-TABLE-FILE.
       01  DICT-TABLE-RECORD.
           05 DT-TABLE-NAME         PIC X(12).
           05 DT-DICT-NAME          PIC X(8).
           05 DT-DESCRIPTION        PIC X(40).

       FD  DICT-FIELD-FILE.
       01  DICT-FIELD-RECORD.
           05 DF-KEY                PIC X(15).
           05 DF-FIELD-NAME         PIC X(16).
           05 DF-TYPE               PIC X(1).
           05 DF-LEN                PIC 9(3).
           05 DF-DEC                PIC 9(2).
           05 DF-IS-KEY             PIC X(1).
           05 DF-REF-TABLE          PIC X(12).

       WORKING-STORAGE SECTION.
       01  WS-TBL-STATUS            PIC XX.
       01  WS-FLD-STATUS            PIC XX.
       01  WS-ACT-DICT              PIC X(8)  VALUE SPACES.
       01  WS-ACT-DICT-DESC         PIC X(40) VALUE SPACES.
       01  WS-MESSAGE               PIC X(68) VALUE SPACES.
       01  WS-EOF                   PIC X     VALUE "N".
       01  WS-IDX                   PIC 99    VALUE 0.
       01  WS-SUB-KLAAR             PIC 9(1)  VALUE 0.

       01  WS-DF-KEY-STR            PIC X(15) VALUE SPACES.
       01  WS-DF-SEQ-TXT            PIC X(3)  VALUE SPACES.
       01  WS-DF-SEQ-NUM            PIC 9(3)  VALUE 0.
       01  WS-KEY-TBL-TRIM          PIC X(12) VALUE SPACES.
       01  WS-ACT-TBL-TRIM          PIC X(12) VALUE SPACES.
       01  WS-CIJFER                PIC 9(1)  VALUE 0.
       01  WS-CIJFER-KAR            PIC X(1)  VALUE "0".
       01  WS-REST                  PIC 9(3)  VALUE 0.

       01  WS-TBL-KLAAR             PIC 9(1)  VALUE 0.
       01  WS-AANTAL-TBLS           PIC 99    VALUE 0.
       01  WS-SEL-TBL               PIC 99    VALUE 1.
       01  WS-NEW-TBL-NAME          PIC X(12) VALUE SPACES.
       01  WS-NEW-TBL-DESC          PIC X(40) VALUE SPACES.

       01  WS-TB-NUM                PIC Z9    OCCURS 10 TIMES.
       01  WS-TB-NAME               PIC X(12) OCCURS 10 TIMES.
       01  WS-TB-DESC               PIC X(40) OCCURS 10 TIMES.
       01  TBL-TB-SEL               PIC 9(1)  OCCURS 10 TIMES.

       01  WS-ACT-TABLE             PIC X(12) VALUE SPACES.
       01  WS-ACT-TABLE-DESC        PIC X(40) VALUE SPACES.
       01  WS-FLD-KLAAR             PIC 9(1)  VALUE 0.
       01  WS-AANTAL-FLDS           PIC 99    VALUE 0.
       01  WS-SEL-FLD               PIC 99    VALUE 1.
       01  WS-VOLG-SEQ              PIC 9(3)  VALUE 10.

       01  WS-FL-SEQ                PIC 9(3)  OCCURS 10 TIMES.
       01  WS-FL-NAME               PIC X(16) OCCURS 10 TIMES.
       01  WS-FL-TYPE               PIC X(1)  OCCURS 10 TIMES.
       01  WS-FL-LEN                PIC 9(3)  OCCURS 10 TIMES.
       01  WS-FL-DEC                PIC 9(2)  OCCURS 10 TIMES.
       01  WS-FL-KEY                PIC X(1)  OCCURS 10 TIMES.
       01  WS-FL-REF                PIC X(12) OCCURS 10 TIMES.
       01  TBL-FL-SEL               PIC 9(1)  OCCURS 10 TIMES.

       01  WS-INP-FLD-NAME          PIC X(16) VALUE SPACES.
       01  WS-INP-FLD-TYPE          PIC X(1)  VALUE "X".
       01  WS-INP-FLD-LEN           PIC 9(3)  VALUE 10.
       01  WS-INP-FLD-DEC           PIC 9(2)  VALUE 0.
       01  WS-INP-FLD-KEY           PIC X(1)  VALUE "N".
       01  WS-INP-FLD-REF           PIC X(12) VALUE SPACES.

       01  WS-BUILDER-TITLE         PIC X(20) VALUE "Application Builder".

       LINKAGE SECTION.
       01  LS-DICT-NAME             PIC X(8).
       01  LS-DICT-DESC             PIC X(40).

       SCREEN SECTION.
       01  TABLE-LIST-SCREEN.
           05 BLANK SCREEN.
           05 BOX LINE 1 COLUMN 1 WIDTH 80 HEIGHT 23 FOREGROUND-COLOR 2.
           05 LINE 2 COL 3 VALUE "TABELLEN IN DATABASE:"
              FOREGROUND-COLOR 2 HIGHLIGHT.
           05 LINE 2 COL 25 PIC X(8) FROM WS-ACT-DICT
              FOREGROUND-COLOR 6 HIGHLIGHT.
           05 LINE 2 COL 35 PIC X(40) FROM WS-ACT-DICT-DESC
              FOREGROUND-COLOR 2.
           05 HLINE LINE 3 COL 2 WIDTH 78 FOREGROUND-COLOR 2.

           05 LINE 5 COL 4  VALUE "NR" FOREGROUND-COLOR 3 HIGHLIGHT.
           05 LINE 5 COL 8  VALUE "TABELNAAM (KEY)" FOREGROUND-COLOR 3 HIGHLIGHT.
           05 LINE 5 COL 25 VALUE "OMSCHRIJVING" FOREGROUND-COLOR 3 HIGHLIGHT.
           05 HLINE LINE 6 COL 2 WIDTH 78 FOREGROUND-COLOR 2.

           05 LINE 7 COL 4  PIC Z9    FROM WS-TB-NUM  OCCURS 10
              BLANK WHEN ZERO FOREGROUND-COLOR 2 REVERSE-VIDEO USING TBL-TB-SEL.
           05 LINE 7 COL 8  PIC X(12) FROM WS-TB-NAME OCCURS 10
              FOREGROUND-COLOR 2 HIGHLIGHT REVERSE-VIDEO USING TBL-TB-SEL.
           05 LINE 7 COL 25 PIC X(40) FROM WS-TB-DESC OCCURS 10
              FOREGROUND-COLOR 2 REVERSE-VIDEO USING TBL-TB-SEL.

           05 HLINE LINE 18 COL 2 WIDTH 78 FOREGROUND-COLOR 2.
           05 LINE 19 COL 3 VALUE "MELDING: " FOREGROUND-COLOR 2 HIGHLIGHT.
           05 LINE 19 COL 12 PIC X(65) FROM WS-MESSAGE FOREGROUND-COLOR 6 HIGHLIGHT.

           05 HLINE LINE 21 COL 2 WIDTH 78 FOREGROUND-COLOR 2.
           05 LINE 22 COL 3 VALUE "[ENTER] Velden  [F2] Nieuwe Tabel  [F8] Del  [ESC] Terug"
              FOREGROUND-COLOR 2 HIGHLIGHT.

       01  NIEUWE-TABEL-SCREEN.
           05 BLANK SCREEN.
           05 BOX LINE 1 COLUMN 1 WIDTH 80 HEIGHT 15 FOREGROUND-COLOR 2.
           05 LINE 2 COL 3 VALUE "NIEUWE TABEL IN DATABASE:"
              FOREGROUND-COLOR 2 HIGHLIGHT.
           05 LINE 2 COL 29 PIC X(8) FROM WS-ACT-DICT
              FOREGROUND-COLOR 6 HIGHLIGHT.
           05 HLINE LINE 3 COL 2 WIDTH 78 FOREGROUND-COLOR 2.

           05 LINE 5 COL 3 VALUE "TABELNAAM (KEY):" FOREGROUND-COLOR 2.
           05 LINE 5 COL 21 PIC X(12) USING WS-NEW-TBL-NAME
              FOREGROUND-COLOR 0 BACKGROUND-COLOR 2 HIGHLIGHT.

           05 LINE 7 COL 3 VALUE "OMSCHRIJVING   :" FOREGROUND-COLOR 2.
           05 LINE 7 COL 21 PIC X(40) USING WS-NEW-TBL-DESC
              FOREGROUND-COLOR 0 BACKGROUND-COLOR 2 HIGHLIGHT.

           05 HLINE LINE 10 COL 2 WIDTH 78 FOREGROUND-COLOR 2.
           05 LINE 11 COL 3 VALUE "MELDING: " FOREGROUND-COLOR 2 HIGHLIGHT.
           05 LINE 11 COL 12 PIC X(65) FROM WS-MESSAGE FOREGROUND-COLOR 6 HIGHLIGHT.

           05 HLINE LINE 13 COL 2 WIDTH 78 FOREGROUND-COLOR 2.
           05 LINE 14 COL 3 VALUE "[ENTER] Opslaan & Velden invullen   [ESC] Annuleren"
              FOREGROUND-COLOR 2 HIGHLIGHT.

       01  FIELD-LIST-SCREEN.
           05 BLANK SCREEN.
           05 BOX LINE 1 COLUMN 1 WIDTH 80 HEIGHT 23 FOREGROUND-COLOR 2.
           05 LINE 2 COL 3 VALUE "DB:" FOREGROUND-COLOR 2.
           05 LINE 2 COL 7 PIC X(8) FROM WS-ACT-DICT FOREGROUND-COLOR 6 HIGHLIGHT.
           05 LINE 2 COL 17 VALUE "TABEL:" FOREGROUND-COLOR 2.
           05 LINE 2 COL 24 PIC X(12) FROM WS-ACT-TABLE FOREGROUND-COLOR 6 HIGHLIGHT.
           05 LINE 2 COL 38 PIC X(40) FROM WS-ACT-TABLE-DESC FOREGROUND-COLOR 2.
           05 HLINE LINE 3 COL 2 WIDTH 78 FOREGROUND-COLOR 2.

           05 LINE 4 COL 4  VALUE "SEQ" FOREGROUND-COLOR 3 HIGHLIGHT.
           05 LINE 4 COL 9  VALUE "VELDNAAM" FOREGROUND-COLOR 3 HIGHLIGHT.
           05 LINE 4 COL 27 VALUE "TYPE" FOREGROUND-COLOR 3 HIGHLIGHT.
           05 LINE 4 COL 33 VALUE "LEN" FOREGROUND-COLOR 3 HIGHLIGHT.
           05 LINE 4 COL 38 VALUE "DEC" FOREGROUND-COLOR 3 HIGHLIGHT.
           05 LINE 4 COL 43 VALUE "KEY" FOREGROUND-COLOR 3 HIGHLIGHT.
           05 LINE 4 COL 48 VALUE "RELATIE TABEL" FOREGROUND-COLOR 3 HIGHLIGHT.
           05 HLINE LINE 5 COL 2 WIDTH 78 FOREGROUND-COLOR 2.

           05 LINE 6 COL 4  PIC 9(3)  FROM WS-FL-SEQ  OCCURS 10
              BLANK WHEN ZERO FOREGROUND-COLOR 2 REVERSE-VIDEO USING TBL-FL-SEL.
           05 LINE 6 COL 9  PIC X(16) FROM WS-FL-NAME OCCURS 10
              FOREGROUND-COLOR 2 HIGHLIGHT REVERSE-VIDEO USING TBL-FL-SEL.
           05 LINE 6 COL 28 PIC X(1)  FROM WS-FL-TYPE OCCURS 10
              FOREGROUND-COLOR 2 REVERSE-VIDEO USING TBL-FL-SEL.
           05 LINE 6 COL 33 PIC 9(3)  FROM WS-FL-LEN  OCCURS 10
              BLANK WHEN ZERO FOREGROUND-COLOR 2 REVERSE-VIDEO USING TBL-FL-SEL.
           05 LINE 6 COL 38 PIC 9(2)  FROM WS-FL-DEC  OCCURS 10
              BLANK WHEN ZERO FOREGROUND-COLOR 2 REVERSE-VIDEO USING TBL-FL-SEL.
           05 LINE 6 COL 44 PIC X(1)  FROM WS-FL-KEY  OCCURS 10
              FOREGROUND-COLOR 6 HIGHLIGHT REVERSE-VIDEO USING TBL-FL-SEL.
           05 LINE 6 COL 48 PIC X(12) FROM WS-FL-REF  OCCURS 10
              FOREGROUND-COLOR 2 REVERSE-VIDEO USING TBL-FL-SEL.

           05 HLINE LINE 17 COL 2 WIDTH 78 FOREGROUND-COLOR 2.
           05 LINE 18 COL 3 VALUE "MELDING: " FOREGROUND-COLOR 2 HIGHLIGHT.
           05 LINE 18 COL 12 PIC X(65) FROM WS-MESSAGE FOREGROUND-COLOR 6 HIGHLIGHT.

           05 HLINE LINE 20 COL 2 WIDTH 78 FOREGROUND-COLOR 2.
           05 LINE 21 COL 3 VALUE "[F2] Veld  [F6] Application Builder  [F8] Del  [ESC] Terug"
              FOREGROUND-COLOR 2 HIGHLIGHT.

       01  NIEUW-VELD-SCREEN.
           05 BLANK SCREEN.
           05 BOX LINE 1 COLUMN 1 WIDTH 80 HEIGHT 20 FOREGROUND-COLOR 2.
           05 LINE 2 COL 3 VALUE "VELD TOEVOEGEN AAN TABEL:"
              FOREGROUND-COLOR 2 HIGHLIGHT.
           05 LINE 2 COL 29 PIC X(12) FROM WS-ACT-TABLE
              FOREGROUND-COLOR 6 HIGHLIGHT.
           05 HLINE LINE 3 COL 2 WIDTH 78 FOREGROUND-COLOR 2.

           05 LINE 5 COL 3 VALUE "VELDNAAM        :" FOREGROUND-COLOR 2.
           05 LINE 5 COL 22 PIC X(16) USING WS-INP-FLD-NAME
              FOREGROUND-COLOR 0 BACKGROUND-COLOR 2 HIGHLIGHT.

           05 LINE 7 COL 3 VALUE "TYPE (X / 9)    :" FOREGROUND-COLOR 2.
           05 LINE 7 COL 22 PIC X(1) USING WS-INP-FLD-TYPE
              AUTO FOREGROUND-COLOR 0 BACKGROUND-COLOR 2 HIGHLIGHT.

           05 LINE 9 COL 3 VALUE "LENGTE          :" FOREGROUND-COLOR 2.
           05 LINE 9 COL 22 PIC 9(3) USING WS-INP-FLD-LEN
              FOREGROUND-COLOR 0 BACKGROUND-COLOR 2 HIGHLIGHT.

           05 LINE 11 COL 3 VALUE "DECIMALEN (V99) :" FOREGROUND-COLOR 2.
           05 LINE 11 COL 22 PIC 9(2) USING WS-INP-FLD-DEC
              FOREGROUND-COLOR 0 BACKGROUND-COLOR 2 HIGHLIGHT.

           05 LINE 13 COL 3 VALUE "KEY (J/A/U/N)   :" FOREGROUND-COLOR 2.
           05 LINE 13 COL 22 PIC X(1) USING WS-INP-FLD-KEY
              AUTO FOREGROUND-COLOR 0 BACKGROUND-COLOR 2 HIGHLIGHT.

           05 LINE 15 COL 3 VALUE "RELATIE TABEL   :" FOREGROUND-COLOR 2.
           05 LINE 15 COL 22 PIC X(12) USING WS-INP-FLD-REF
              FOREGROUND-COLOR 0 BACKGROUND-COLOR 2 HIGHLIGHT.

           05 HLINE LINE 17 COL 2 WIDTH 78 FOREGROUND-COLOR 2.
           05 LINE 18 COL 3 VALUE "[ENTER] Veld Opslaan   [ESC] Gereed / Terug"
              FOREGROUND-COLOR 2 HIGHLIGHT.

       PROCEDURE DIVISION USING LS-DICT-NAME LS-DICT-DESC.
           MOVE LS-DICT-NAME TO WS-ACT-DICT.
           MOVE LS-DICT-DESC TO WS-ACT-DICT-DESC.
           PERFORM INIT-DICT-FILES.
           MOVE 1 TO WS-SEL-TBL.
           PERFORM LOAD-TABLES.
           MOVE "F2: Nieuwe tabel | ENTER: Velden | ESC: Terug naar hoofdmenu"
             TO WS-MESSAGE.
           MOVE 0 TO WS-TBL-KLAAR.

           PERFORM UNTIL WS-TBL-KLAAR = 1
               PERFORM UPDATE-TBL-SEL-VLAG
               DISPLAY TABLE-LIST-SCREEN
               ACCEPT TABLE-LIST-SCREEN

               EVALUATE TRUE
                   WHEN KEY-ESC
                       MOVE 1 TO WS-TBL-KLAAR
                   WHEN KEY-F3
                       MOVE 1 TO WS-TBL-KLAAR
                   WHEN KEY-DOWN
                       IF WS-SEL-TBL < WS-AANTAL-TBLS
                           ADD 1 TO WS-SEL-TBL
                       END-IF
                   WHEN KEY-UP
                       IF WS-SEL-TBL > 1
                           SUBTRACT 1 FROM WS-SEL-TBL
                       END-IF
                   WHEN KEY-F2
                       PERFORM NIEUWE-TABEL-DIALOOG
                   WHEN KEY-F8
                       IF WS-AANTAL-TBLS > 0
                           PERFORM VERWIJDER-TABEL
                       END-IF
                   WHEN KEY-ENTER
                       IF WS-AANTAL-TBLS > 0
                           MOVE WS-TB-NAME(WS-SEL-TBL) TO WS-ACT-TABLE
                           MOVE WS-TB-DESC(WS-SEL-TBL) TO WS-ACT-TABLE-DESC
                           PERFORM OPEN-FIELD-MANAGER
                       END-IF
               END-EVALUATE
           END-PERFORM.

           EXIT PROGRAM.

       INIT-DICT-FILES.
           OPEN I-O DICT-TABLE-FILE.
           IF WS-TBL-STATUS = "35"
               OPEN OUTPUT DICT-TABLE-FILE
               CLOSE DICT-TABLE-FILE
           ELSE
               CLOSE DICT-TABLE-FILE
           END-IF.

           OPEN I-O DICT-FIELD-FILE.
           IF WS-FLD-STATUS = "35"
               OPEN OUTPUT DICT-FIELD-FILE
               CLOSE DICT-FIELD-FILE
           ELSE
               CLOSE DICT-FIELD-FILE
           END-IF.

       LOAD-TABLES.
           INITIALIZE WS-TB-NUM.
           INITIALIZE WS-TB-NAME.
           INITIALIZE WS-TB-DESC.
           MOVE 0 TO WS-AANTAL-TBLS.

           OPEN INPUT DICT-TABLE-FILE.
           MOVE SPACES TO DT-TABLE-NAME.
           START DICT-TABLE-FILE KEY >= DT-TABLE-NAME
               INVALID KEY
                   CLOSE DICT-TABLE-FILE
                   EXIT PARAGRAPH
           END-START.

           MOVE "N" TO WS-EOF.
           PERFORM UNTIL WS-EOF = "Y" OR WS-AANTAL-TBLS >= 10
               READ DICT-TABLE-FILE NEXT RECORD
                   AT END MOVE "Y" TO WS-EOF
                   NOT AT END
                       IF DT-DICT-NAME = WS-ACT-DICT
                           ADD 1 TO WS-AANTAL-TBLS
                           MOVE WS-AANTAL-TBLS TO WS-TB-NUM(WS-AANTAL-TBLS)
                           MOVE DT-TABLE-NAME TO WS-TB-NAME(WS-AANTAL-TBLS)
                           MOVE DT-DESCRIPTION TO WS-TB-DESC(WS-AANTAL-TBLS)
                       END-IF
               END-READ
           END-PERFORM.
           CLOSE DICT-TABLE-FILE.

           IF WS-AANTAL-TBLS = 0
               MOVE 1 TO WS-SEL-TBL
           ELSE
               IF WS-SEL-TBL > WS-AANTAL-TBLS
                   MOVE WS-AANTAL-TBLS TO WS-SEL-TBL
               END-IF
           END-IF.

       UPDATE-TBL-SEL-VLAG.
           PERFORM VARYING WS-IDX FROM 1 BY 1 UNTIL WS-IDX > 10
               IF WS-IDX = WS-SEL-TBL AND WS-AANTAL-TBLS > 0
                   MOVE 1 TO TBL-TB-SEL(WS-IDX)
               ELSE
                   MOVE 0 TO TBL-TB-SEL(WS-IDX)
               END-IF
           END-PERFORM.

       NIEUWE-TABEL-DIALOOG.
           MOVE SPACES TO WS-NEW-TBL-NAME.
           MOVE SPACES TO WS-NEW-TBL-DESC.
           MOVE "Geef een unieke tabelnaam (key) en omschrijving op."
             TO WS-MESSAGE.
           MOVE 0 TO WS-SUB-KLAAR.

           PERFORM UNTIL WS-SUB-KLAAR = 1
               DISPLAY NIEUWE-TABEL-SCREEN
               ACCEPT NIEUWE-TABEL-SCREEN

               IF KEY-ESC OR KEY-F3
                   MOVE "Aanmaken tabel geannuleerd." TO WS-MESSAGE
                   MOVE 1 TO WS-SUB-KLAAR
               ELSE
                   MOVE FUNCTION UPPER-CASE(WS-NEW-TBL-NAME) TO WS-NEW-TBL-NAME
                   IF WS-NEW-TBL-NAME = SPACES
                       MOVE "Fout: Tabelnaam mag niet leeg zijn!" TO WS-MESSAGE
                   ELSE
                       OPEN I-O DICT-TABLE-FILE
                       MOVE WS-NEW-TBL-NAME TO DT-TABLE-NAME
                       MOVE WS-ACT-DICT TO DT-DICT-NAME
                       MOVE WS-NEW-TBL-DESC TO DT-DESCRIPTION
                       WRITE DICT-TABLE-RECORD
                           INVALID KEY
                               MOVE "Fout: Tabelnaam (key) bestaat al!"
                                 TO WS-MESSAGE
                               CLOSE DICT-TABLE-FILE
                           NOT INVALID KEY
                               CLOSE DICT-TABLE-FILE
                               PERFORM LOAD-TABLES
                               MOVE WS-NEW-TBL-NAME TO WS-ACT-TABLE
                               MOVE WS-NEW-TBL-DESC TO WS-ACT-TABLE-DESC
                               MOVE 1 TO WS-SUB-KLAAR
                               PERFORM OPEN-FIELD-MANAGER
                       END-WRITE
                   END-IF
               END-IF
           END-PERFORM.

       VERWIJDER-TABEL.
           OPEN I-O DICT-TABLE-FILE.
           MOVE WS-TB-NAME(WS-SEL-TBL) TO DT-TABLE-NAME.
           DELETE DICT-TABLE-FILE RECORD
               INVALID KEY
                   MOVE "Fout bij verwijderen van tabel." TO WS-MESSAGE
               NOT INVALID KEY
                   STRING "Tabel '"
                          FUNCTION TRIM(WS-TB-NAME(WS-SEL-TBL))
                          "' verwijderd."
                          DELIMITED BY SIZE INTO WS-MESSAGE
           END-DELETE.
           CLOSE DICT-TABLE-FILE.
           PERFORM LOAD-TABLES.

       OPEN-FIELD-MANAGER.
           MOVE 1 TO WS-SEL-FLD.
           PERFORM LOAD-FIELDS.
           MOVE "F2: Veld | F6: Application Builder | F8: Verwijder | ESC: Terug"
             TO WS-MESSAGE.
           MOVE 0 TO WS-FLD-KLAAR.

           PERFORM UNTIL WS-FLD-KLAAR = 1
               PERFORM UPDATE-FLD-SEL-VLAG
               DISPLAY FIELD-LIST-SCREEN
               ACCEPT FIELD-LIST-SCREEN

               EVALUATE TRUE
                   WHEN KEY-ESC
                       MOVE 1 TO WS-FLD-KLAAR
                   WHEN KEY-F3
                       MOVE 1 TO WS-FLD-KLAAR
                   WHEN KEY-DOWN
                       IF WS-SEL-FLD < WS-AANTAL-FLDS
                           ADD 1 TO WS-SEL-FLD
                       END-IF
                   WHEN KEY-UP
                       IF WS-SEL-FLD > 1
                           SUBTRACT 1 FROM WS-SEL-FLD
                       END-IF
                   WHEN KEY-F2
                       PERFORM NIEUW-VELD-DIALOOG
                   WHEN KEY-F6
                       IF WS-AANTAL-FLDS > 0
                           CALL "APP-BUILDER" USING WS-ACT-DICT
                                                    WS-ACT-TABLE
                                                    WS-ACT-TABLE-DESC
                                                    WS-BUILDER-TITLE
                           SET KEY-ENTER TO TRUE
                           MOVE "Terug uit Application Builder." TO WS-MESSAGE
                       ELSE
                           MOVE "Voeg eerst minimaal 1 veld toe voor Application Builder."
                             TO WS-MESSAGE
                       END-IF
                   WHEN KEY-F8
                       IF WS-AANTAL-FLDS > 0
                           PERFORM VERWIJDER-VELD
                       END-IF
               END-EVALUATE
           END-PERFORM.
           SET KEY-ENTER TO TRUE.
           MOVE "Terug in tabellenoverzicht." TO WS-MESSAGE.

       LOAD-FIELDS.
           INITIALIZE WS-FL-SEQ.
           INITIALIZE WS-FL-NAME.
           INITIALIZE WS-FL-TYPE.
           INITIALIZE WS-FL-LEN.
           INITIALIZE WS-FL-DEC.
           INITIALIZE WS-FL-KEY.
           INITIALIZE WS-FL-REF.

           MOVE 0 TO WS-AANTAL-FLDS.
           MOVE 10 TO WS-VOLG-SEQ.
           MOVE FUNCTION TRIM(WS-ACT-TABLE) TO WS-ACT-TBL-TRIM.

           OPEN INPUT DICT-FIELD-FILE.
           MOVE SPACES TO DF-KEY.
           START DICT-FIELD-FILE KEY >= DF-KEY
               INVALID KEY
                   CLOSE DICT-FIELD-FILE
                   EXIT PARAGRAPH
           END-START.

           MOVE "N" TO WS-EOF.
           PERFORM UNTIL WS-EOF = "Y" OR WS-AANTAL-FLDS >= 10
               READ DICT-FIELD-FILE NEXT RECORD
                   AT END MOVE "Y" TO WS-EOF
                   NOT AT END
                       MOVE FUNCTION TRIM(DF-KEY(1:12)) TO WS-KEY-TBL-TRIM
                       IF WS-KEY-TBL-TRIM = WS-ACT-TBL-TRIM
                           ADD 1 TO WS-AANTAL-FLDS
                           MOVE DF-KEY(13:3) TO WS-DF-SEQ-TXT
                           COMPUTE WS-DF-SEQ-NUM = FUNCTION NUMVAL(WS-DF-SEQ-TXT)
                           MOVE WS-DF-SEQ-NUM TO WS-FL-SEQ(WS-AANTAL-FLDS)
                           MOVE DF-FIELD-NAME TO WS-FL-NAME(WS-AANTAL-FLDS)
                           MOVE DF-TYPE TO WS-FL-TYPE(WS-AANTAL-FLDS)
                           MOVE DF-LEN TO WS-FL-LEN(WS-AANTAL-FLDS)
                           MOVE DF-DEC TO WS-FL-DEC(WS-AANTAL-FLDS)
                           MOVE DF-IS-KEY TO WS-FL-KEY(WS-AANTAL-FLDS)
                           MOVE DF-REF-TABLE TO WS-FL-REF(WS-AANTAL-FLDS)
                           COMPUTE WS-VOLG-SEQ = WS-DF-SEQ-NUM + 10
                       END-IF
               END-READ
           END-PERFORM.
           CLOSE DICT-FIELD-FILE.

           IF WS-AANTAL-FLDS = 0
               MOVE 1 TO WS-SEL-FLD
           ELSE
               IF WS-SEL-FLD > WS-AANTAL-FLDS
                   MOVE WS-AANTAL-FLDS TO WS-SEL-FLD
               END-IF
           END-IF.

       UPDATE-FLD-SEL-VLAG.
           PERFORM VARYING WS-IDX FROM 1 BY 1 UNTIL WS-IDX > 10
               IF WS-IDX = WS-SEL-FLD AND WS-AANTAL-FLDS > 0
                   MOVE 1 TO TBL-FL-SEL(WS-IDX)
               ELSE
                   MOVE 0 TO TBL-FL-SEL(WS-IDX)
               END-IF
           END-PERFORM.

       NIEUW-VELD-DIALOOG.
           MOVE SPACES TO WS-INP-FLD-NAME.
           MOVE "X" TO WS-INP-FLD-TYPE.
           MOVE 10 TO WS-INP-FLD-LEN.
           MOVE 0 TO WS-INP-FLD-DEC.
           MOVE "N" TO WS-INP-FLD-KEY.
           MOVE SPACES TO WS-INP-FLD-REF.
           MOVE 0 TO WS-SUB-KLAAR.

           PERFORM UNTIL WS-SUB-KLAAR = 1
               DISPLAY NIEUW-VELD-SCREEN
               ACCEPT NIEUW-VELD-SCREEN

               IF KEY-ESC OR KEY-F3
                   MOVE 1 TO WS-SUB-KLAAR
               ELSE
                   MOVE FUNCTION UPPER-CASE(WS-INP-FLD-NAME) TO WS-INP-FLD-NAME
                   MOVE FUNCTION UPPER-CASE(WS-INP-FLD-TYPE) TO WS-INP-FLD-TYPE
                   MOVE FUNCTION UPPER-CASE(WS-INP-FLD-KEY) TO WS-INP-FLD-KEY

                   IF WS-INP-FLD-NAME = SPACES
                       MOVE "Fout: Veldnaam mag niet leeg zijn!" TO WS-MESSAGE
                       MOVE 1 TO WS-SUB-KLAAR
                   ELSE
                       IF WS-INP-FLD-TYPE <> "9"
                           MOVE "X" TO WS-INP-FLD-TYPE
                           MOVE 0 TO WS-INP-FLD-DEC
                       END-IF
                       MOVE FUNCTION UPPER-CASE(WS-INP-FLD-REF) TO WS-INP-FLD-REF
                       IF WS-INP-FLD-KEY <> "J" AND
                          WS-INP-FLD-KEY <> "A" AND
                          WS-INP-FLD-KEY <> "U"
                          MOVE "N" TO WS-INP-FLD-KEY
                       END-IF

                       MOVE WS-VOLG-SEQ TO WS-DF-SEQ-NUM
                       PERFORM BOUW-DF-KEY

                       OPEN I-O DICT-FIELD-FILE
                       MOVE WS-DF-KEY-STR TO DF-KEY
                       MOVE WS-INP-FLD-NAME TO DF-FIELD-NAME
                       MOVE WS-INP-FLD-TYPE TO DF-TYPE
                       MOVE WS-INP-FLD-LEN TO DF-LEN
                       MOVE WS-INP-FLD-DEC TO DF-DEC
                       MOVE WS-INP-FLD-KEY TO DF-IS-KEY
                       MOVE WS-INP-FLD-REF TO DF-REF-TABLE
                       WRITE DICT-FIELD-RECORD
                       CLOSE DICT-FIELD-FILE

                       PERFORM LOAD-FIELDS
                       MOVE SPACES TO WS-INP-FLD-NAME
                       MOVE "X" TO WS-INP-FLD-TYPE
                       MOVE 10 TO WS-INP-FLD-LEN
                       MOVE 0 TO WS-INP-FLD-DEC
                       MOVE "N" TO WS-INP-FLD-KEY
                       MOVE SPACES TO WS-INP-FLD-REF
                   END-IF
               END-IF
           END-PERFORM.

       VERWIJDER-VELD.
           MOVE WS-FL-SEQ(WS-SEL-FLD) TO WS-DF-SEQ-NUM.
           PERFORM BOUW-DF-KEY.

           OPEN I-O DICT-FIELD-FILE.
           MOVE WS-DF-KEY-STR TO DF-KEY.
           DELETE DICT-FIELD-FILE RECORD
               INVALID KEY
                   MOVE "Fout bij verwijderen van veld." TO WS-MESSAGE
               NOT INVALID KEY
                   STRING "Veld '"
                          FUNCTION TRIM(WS-FL-NAME(WS-SEL-FLD))
                          "' verwijderd."
                          DELIMITED BY SIZE INTO WS-MESSAGE
           END-DELETE.
           CLOSE DICT-FIELD-FILE.
           PERFORM LOAD-FIELDS.

       BOUW-DF-KEY.
           MOVE "000" TO WS-DF-SEQ-TXT.
           DIVIDE WS-DF-SEQ-NUM BY 100 GIVING WS-CIJFER.
           PERFORM CIJFER-NAAR-KAR.
           MOVE WS-CIJFER-KAR TO WS-DF-SEQ-TXT(1:1).

           COMPUTE WS-REST = WS-DF-SEQ-NUM - (WS-CIJFER * 100).
           DIVIDE WS-REST BY 10 GIVING WS-CIJFER.
           PERFORM CIJFER-NAAR-KAR.
           MOVE WS-CIJFER-KAR TO WS-DF-SEQ-TXT(2:1).

           COMPUTE WS-CIJFER = WS-REST - (WS-CIJFER * 10).
           PERFORM CIJFER-NAAR-KAR.
           MOVE WS-CIJFER-KAR TO WS-DF-SEQ-TXT(3:1).

           MOVE SPACES TO WS-DF-KEY-STR.
           MOVE WS-ACT-TABLE TO WS-DF-KEY-STR(1:12).
           MOVE WS-DF-SEQ-TXT TO WS-DF-KEY-STR(13:3).

       CIJFER-NAAR-KAR.
           EVALUATE WS-CIJFER
               WHEN 0 MOVE "0" TO WS-CIJFER-KAR
               WHEN 1 MOVE "1" TO WS-CIJFER-KAR
               WHEN 2 MOVE "2" TO WS-CIJFER-KAR
               WHEN 3 MOVE "3" TO WS-CIJFER-KAR
               WHEN 4 MOVE "4" TO WS-CIJFER-KAR
               WHEN 5 MOVE "5" TO WS-CIJFER-KAR
               WHEN 6 MOVE "6" TO WS-CIJFER-KAR
               WHEN 7 MOVE "7" TO WS-CIJFER-KAR
               WHEN 8 MOVE "8" TO WS-CIJFER-KAR
               WHEN OTHER MOVE "9" TO WS-CIJFER-KAR
           END-EVALUATE.
