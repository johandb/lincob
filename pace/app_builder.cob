      ******************************************************************
      * PROGRAM-ID: APP-BUILDER
      * DOEL      : LEEST VELDEN UIT DICTFLDS.DAT VOOR EEN TABEL EN
      *             GENEREERT EEN VOLLEDIG WERKEND LINCOB CRUD-PROGRAMMA
      ******************************************************************
       IDENTIFICATION DIVISION.
       PROGRAM-ID. APP-BUILDER.

       ENVIRONMENT DIVISION.
       INPUT-OUTPUT SECTION.
       FILE-CONTROL.
           SELECT DICT-FIELD-FILE ASSIGN TO "DICTFLDS.DAT"
               ORGANIZATION IS INDEXED
               ACCESS MODE IS DYNAMIC
               RECORD KEY IS DF-KEY
               FILE STATUS IS WS-DF-STATUS.

           SELECT OUT-PROG ASSIGN TO "CRUD_GEN.TMP"
               ORGANIZATION IS LINE SEQUENTIAL
               FILE STATUS IS WS-OUT-STATUS.

       DATA DIVISION.
       FILE SECTION.
       FD  DICT-FIELD-FILE.
       01  DICT-FIELD-RECORD.
           05 DF-KEY                PIC X(15).
           05 DF-FIELD-NAME         PIC X(16).
           05 DF-TYPE               PIC X(1).
           05 DF-LEN                PIC 9(3).
           05 DF-DEC                PIC 9(2).
           05 DF-IS-KEY             PIC X(1).
           05 DF-REF-TABLE          PIC X(12).

       FD  OUT-PROG.
       01  OUT-LINE                  PIC X(80).

       WORKING-STORAGE SECTION.
       01  WS-DF-STATUS              PIC XX.
       01  WS-OUT-STATUS             PIC XX.
       01  WS-EOF                    PIC X VALUE "N".
       01  WS-MSG                    PIC X(76) VALUE SPACES.
       01  WS-KEY-PRESS              PIC X VALUE SPACE.

       01  WS-ACT-DB                 PIC X(8)  VALUE SPACES.
       01  WS-ACT-TABLE              PIC X(12) VALUE SPACES.
       01  WS-ACT-TABLE-DESC         PIC X(40) VALUE SPACES.
       01  WS-BUILDER-TITLE          PIC X(20) VALUE SPACES.
       01  WS-ACT-TBL-TRIM           PIC X(12) VALUE SPACES.
       01  WS-KEY-TBL-TRIM           PIC X(12) VALUE SPACES.
       01  WS-KEY-NAME               PIC X(16) VALUE SPACES.
       01  WS-OUT-FILE               PIC X(30) VALUE SPACES.
       01  WS-DAT-FILE               PIC X(30) VALUE SPACES.
       01  WS-PROG-ID                PIC X(20) VALUE SPACES.
       01  WS-TBL-LOWER              PIC X(12) VALUE SPACES.
       01  WS-Q                      PIC X(01) VALUE QUOTE.

       01  WS-FLD-CNT                PIC 9(02) VALUE 0.
       01  WS-IDX                    PIC 9(02) VALUE 0.
       01  WS-KEY-IDX                PIC 9(02) VALUE 1.
       01  WS-ROW-NUM                PIC 9(02) VALUE 0.
       01  WS-COL-POS                PIC 9(03) VALUE 2.
       01  WS-COL-END                PIC 9(03) VALUE 0.
       01  WS-COL-STR                PIC X(02) VALUE SPACES.
       01  WS-DISP-W                 PIC 9(03) VALUE 0.
       01  WS-LIST-PIC               PIC X(15) VALUE SPACES.

       01  WS-FLD-TABLE.
           05 WS-FLD-ITEM OCCURS 20 TIMES.
              10 WT-NAME             PIC X(16).
              10 WT-TYPE             PIC X(01).
              10 WT-LEN              PIC 9(03).
              10 WT-DEC              PIC 9(02).
              10 WT-KEY              PIC X(01).
              10 WT-REF              PIC X(12).
              10 WT-PIC              PIC X(15).
              10 WT-SCR-PIC          PIC X(15).

       01  WS-LINE-BUF               PIC X(80) VALUE SPACES.
       01  WS-LEN-STR                PIC X(03) VALUE SPACES.
       01  WS-DEC-STR                PIC X(02) VALUE SPACES.
       01  WS-ROW-STR                PIC X(02) VALUE SPACES.
       01  WS-TMP-NUM                PIC 9(03) VALUE 0.
       01  WS-TMP-DIG                PIC 9(01) VALUE 0.
       01  WS-TMP-REM                PIC 9(03) VALUE 0.
       01  WS-DIG-CH                 PIC X(01) VALUE SPACES.
       01  WS-FMT-OUT                PIC X(03) VALUE SPACES.
       01  WS-REF-TBL-TRIM           PIC X(12) VALUE SPACES.
       01  WS-REF-F-CNT              PIC 9(02) VALUE 0.
       01  WS-HAS-REF                PIC 9(01) VALUE 0.
       01  WS-CHILD-TABLE            PIC X(12) VALUE SPACES.
       01  WS-CHILD-FK-NAME          PIC X(16) VALUE SPACES.
       01  WS-CHILD-CNT              PIC 9(02) VALUE 0.
       01  WS-CHILD-KEY-IDX          PIC 9(02) VALUE 1.
       01  WS-CHILD-TBL.
           05 WS-CH-ITEM OCCURS 10 TIMES.
              10 WC-NAME             PIC X(16).
              10 WC-TYPE             PIC X(01).
              10 WC-LEN              PIC 9(03).
              10 WC-DEC              PIC 9(02).
              10 WC-KEY              PIC X(01).
              10 WC-PIC              PIC X(15).
              10 WC-SCR-PIC          PIC X(15).

       LINKAGE SECTION.
       01  LS-ACT-DB                 PIC X(8).
       01  LS-ACT-TABLE              PIC X(12).
       01  LS-ACT-TABLE-DESC         PIC X(40).
       01  LS-BUILDER-TITLE          PIC X(20).

       SCREEN SECTION.
       01  SCR-BUILDER.
           05 BLANK SCREEN.
           05 LINE 01 COLUMN 01 VALUE
              " PACE APPLICATION BUILDER - CRUD GENERATOR "
              REVERSE-VIDEO.
           05 LINE 03 COLUMN 02 VALUE "Database       : ".
           05 LINE 03 COLUMN 19 PIC X(8) FROM WS-ACT-DB HIGHLIGHT.
           05 LINE 04 COLUMN 02 VALUE "Tabel          : ".
           05 LINE 04 COLUMN 19 PIC X(12) FROM WS-ACT-TABLE HIGHLIGHT.
           05 LINE 04 COLUMN 33 PIC X(40) FROM WS-ACT-TABLE-DESC.
           05 LINE 05 COLUMN 02 VALUE "Aantal velden  : ".
           05 LINE 05 COLUMN 19 PIC Z9 FROM WS-FLD-CNT HIGHLIGHT.
           05 LINE 06 COLUMN 02 VALUE "Primaire sleutel: ".
           05 LINE 06 COLUMN 19 PIC X(16) FROM WS-KEY-NAME
              HIGHLIGHT.
           05 LINE 08 COLUMN 02 VALUE "COBOL bestand  : ".
           05 LINE 08 COLUMN 19 PIC X(30) USING WS-OUT-FILE
              BACKGROUND-COLOR 2 FOREGROUND-COLOR 0.
           05 LINE 09 COLUMN 02 VALUE "Data bestand   : ".
           05 LINE 09 COLUMN 19 PIC X(30) USING WS-DAT-FILE
              BACKGROUND-COLOR 2 FOREGROUND-COLOR 0.
           05 LINE 11 COLUMN 02 VALUE
              "Druk op ENTER om CRUD-programma te genereren...".
           05 LINE 23 COLUMN 02 PIC X(76) FROM WS-MSG HIGHLIGHT.
           05 LINE 23 COLUMN 78 PIC X USING WS-KEY-PRESS.

       01  SCR-PAUSE.
           05 LINE 23 COLUMN 02 PIC X(76) FROM WS-MSG HIGHLIGHT.
           05 LINE 23 COLUMN 78 PIC X USING WS-KEY-PRESS.

       PROCEDURE DIVISION USING LS-ACT-DB LS-ACT-TABLE
                                LS-ACT-TABLE-DESC LS-BUILDER-TITLE.
           MOVE LS-ACT-DB TO WS-ACT-DB.
           MOVE LS-ACT-TABLE TO WS-ACT-TABLE.
           MOVE LS-ACT-TABLE-DESC TO WS-ACT-TABLE-DESC.
           MOVE LS-BUILDER-TITLE TO WS-BUILDER-TITLE.
           PERFORM INIT-DATA.
           PERFORM LOAD-FIELDS.
           IF WS-FLD-CNT = 0
              MOVE "FOUT: Geen velden gevonden in DICTFLDS.DAT!"
                TO WS-MSG
              DISPLAY SCR-BUILDER
              ACCEPT SCR-PAUSE
              EXIT PROGRAM
           END-IF.
           MOVE WT-NAME(WS-KEY-IDX) TO WS-KEY-NAME.
           PERFORM FIND-CHILD-TABLE.
           DISPLAY SCR-BUILDER.
           ACCEPT SCR-BUILDER.
           PERFORM GENERATE-CRUD.
           MOVE "KLAAR! CRUD-programma succesvol aangemaakt."
             TO WS-MSG.
           DISPLAY SCR-BUILDER.
           ACCEPT SCR-PAUSE.
           EXIT PROGRAM.

       INIT-DATA.
           MOVE FUNCTION LOWER-CASE(WS-ACT-TABLE) TO WS-TBL-LOWER.
           MOVE SPACES TO WS-OUT-FILE.
           MOVE SPACES TO WS-DAT-FILE.
           MOVE SPACES TO WS-PROG-ID.
           STRING FUNCTION TRIM(WS-TBL-LOWER) DELIMITED BY SIZE
                  "_crud.cob" DELIMITED BY SIZE
                  INTO WS-OUT-FILE
           END-STRING.
           STRING FUNCTION TRIM(WS-ACT-TABLE) DELIMITED BY SIZE
                  ".DAT" DELIMITED BY SIZE
                  INTO WS-DAT-FILE
           END-STRING.
           STRING FUNCTION TRIM(WS-ACT-TABLE) DELIMITED BY SIZE
                  "-CRUD" DELIMITED BY SIZE
                  INTO WS-PROG-ID
           END-STRING.

       LOAD-FIELDS.
           MOVE 0 TO WS-FLD-CNT.
           MOVE 1 TO WS-KEY-IDX.
           MOVE "N" TO WS-EOF.
           MOVE FUNCTION TRIM(WS-ACT-TABLE) TO WS-ACT-TBL-TRIM.
           OPEN INPUT DICT-FIELD-FILE.
           IF WS-DF-STATUS NOT = "00"
              EXIT PARAGRAPH
           END-IF.
           MOVE SPACES TO DF-KEY.
           START DICT-FIELD-FILE KEY >= DF-KEY
              INVALID KEY
                 CLOSE DICT-FIELD-FILE
                 EXIT PARAGRAPH
           END-START.
           PERFORM UNTIL WS-EOF = "Y"
              READ DICT-FIELD-FILE NEXT RECORD
                 AT END
                    MOVE "Y" TO WS-EOF
                 NOT AT END
                    MOVE FUNCTION TRIM(DF-KEY(1:12)) TO WS-KEY-TBL-TRIM
                    IF WS-KEY-TBL-TRIM = WS-ACT-TBL-TRIM
                       ADD 1 TO WS-FLD-CNT
                       IF WS-FLD-CNT <= 20
                          PERFORM STORE-FIELD-DEF
                       END-IF
                    END-IF
              END-READ
           END-PERFORM.
           CLOSE DICT-FIELD-FILE.

       FIND-CHILD-TABLE.
               MOVE SPACES TO WS-CHILD-TABLE.
               MOVE SPACES TO WS-CHILD-FK-NAME.
               MOVE 0 TO WS-CHILD-CNT.
               MOVE 1 TO WS-CHILD-KEY-IDX.
               MOVE "N" TO WS-EOF.
               OPEN INPUT DICT-FIELD-FILE.
               IF WS-DF-STATUS NOT = "00" EXIT PARAGRAPH END-IF.
               MOVE SPACES TO DF-KEY.
               START DICT-FIELD-FILE KEY >= DF-KEY
                  INVALID KEY CLOSE DICT-FIELD-FILE EXIT PARAGRAPH
               END-START.
               PERFORM UNTIL WS-EOF = "Y"
                  READ DICT-FIELD-FILE NEXT RECORD
                     AT END MOVE "Y" TO WS-EOF
                     NOT AT END
                       MOVE FUNCTION TRIM(DF-REF-TABLE) TO WS-KEY-TBL-TRIM
                       IF WS-KEY-TBL-TRIM = WS-ACT-TBL-TRIM
                          AND WS-CHILD-TABLE = SPACES
                          MOVE FUNCTION TRIM(DF-KEY(1:12)) TO WS-CHILD-TABLE
                          MOVE DF-FIELD-NAME TO WS-CHILD-FK-NAME
                       END-IF
                  END-READ
               END-PERFORM.
               CLOSE DICT-FIELD-FILE.
               IF WS-CHILD-TABLE = SPACES EXIT PARAGRAPH END-IF.
               MOVE "N" TO WS-EOF.
               OPEN INPUT DICT-FIELD-FILE.
               MOVE SPACES TO DF-KEY.
               START DICT-FIELD-FILE KEY >= DF-KEY
                  INVALID KEY CLOSE DICT-FIELD-FILE EXIT PARAGRAPH
               END-START.
               PERFORM UNTIL WS-EOF = "Y"
                  READ DICT-FIELD-FILE NEXT RECORD
                     AT END MOVE "Y" TO WS-EOF
                     NOT AT END
                       MOVE FUNCTION TRIM(DF-KEY(1:12)) TO WS-KEY-TBL-TRIM
                       IF WS-KEY-TBL-TRIM = WS-CHILD-TABLE
                          ADD 1 TO WS-CHILD-CNT
                          IF WS-CHILD-CNT <= 10
                             PERFORM STORE-CHILD-FIELD
                          END-IF
                       END-IF
                  END-READ
               END-PERFORM.
               CLOSE DICT-FIELD-FILE.
       
       STORE-CHILD-FIELD.
               MOVE DF-FIELD-NAME TO WC-NAME(WS-CHILD-CNT).
               MOVE DF-TYPE       TO WC-TYPE(WS-CHILD-CNT).
               MOVE DF-LEN        TO WC-LEN(WS-CHILD-CNT).
               MOVE DF-DEC        TO WC-DEC(WS-CHILD-CNT).
               MOVE DF-IS-KEY     TO WC-KEY(WS-CHILD-CNT).
               IF DF-IS-KEY = "J" OR DF-IS-KEY = "Y"
                  MOVE WS-CHILD-CNT TO WS-CHILD-KEY-IDX
               END-IF.
               MOVE DF-LEN TO WS-TMP-NUM.
               PERFORM FMT-3DIG.
               MOVE WS-FMT-OUT TO WS-LEN-STR.
               MOVE DF-DEC TO WS-TMP-NUM.
               PERFORM FMT-2DIG.
               MOVE WS-FMT-OUT(1:2) TO WS-DEC-STR.
               MOVE SPACES TO WC-PIC(WS-CHILD-CNT).
               MOVE SPACES TO WC-SCR-PIC(WS-CHILD-CNT).
               IF DF-TYPE = "9"
                  IF DF-DEC > 0
                     STRING "9(" WS-LEN-STR ")V9(" WS-DEC-STR ")"
                        DELIMITED BY SIZE INTO WC-PIC(WS-CHILD-CNT)
                     END-STRING
                     STRING "Z(" WS-LEN-STR ").9(" WS-DEC-STR ")"
                        DELIMITED BY SIZE INTO WC-SCR-PIC(WS-CHILD-CNT)
                     END-STRING
                  ELSE
                     STRING "9(" WS-LEN-STR ")"
                        DELIMITED BY SIZE INTO WC-PIC(WS-CHILD-CNT)
                     END-STRING
                     STRING "Z(" WS-LEN-STR ")"
                        DELIMITED BY SIZE INTO WC-SCR-PIC(WS-CHILD-CNT)
                     END-STRING
                  END-IF
               ELSE
                  STRING "X(" WS-LEN-STR ")"
                     DELIMITED BY SIZE INTO WC-PIC(WS-CHILD-CNT)
                  END-STRING
                  STRING "X(" WS-LEN-STR ")"
                     DELIMITED BY SIZE INTO WC-SCR-PIC(WS-CHILD-CNT)
                  END-STRING
               END-IF.
       
       FMT-3DIG.
           MOVE SPACES TO WS-FMT-OUT.
           DIVIDE WS-TMP-NUM BY 100 GIVING WS-TMP-DIG.
           PERFORM DIG-TO-CHAR.
           MOVE WS-DIG-CH TO WS-FMT-OUT(1:1).
           COMPUTE WS-TMP-REM = WS-TMP-NUM - (WS-TMP-DIG * 100).
           DIVIDE WS-TMP-REM BY 10 GIVING WS-TMP-DIG.
           PERFORM DIG-TO-CHAR.
           MOVE WS-DIG-CH TO WS-FMT-OUT(2:1).
           COMPUTE WS-TMP-DIG = WS-TMP-REM - (WS-TMP-DIG * 10).
           PERFORM DIG-TO-CHAR.
           MOVE WS-DIG-CH TO WS-FMT-OUT(3:1).

       FMT-2DIG.
           MOVE SPACES TO WS-FMT-OUT.
           DIVIDE WS-TMP-NUM BY 10 GIVING WS-TMP-DIG.
           PERFORM DIG-TO-CHAR.
           MOVE WS-DIG-CH TO WS-FMT-OUT(1:1).
           COMPUTE WS-TMP-DIG = WS-TMP-NUM - (WS-TMP-DIG * 10).
           PERFORM DIG-TO-CHAR.
           MOVE WS-DIG-CH TO WS-FMT-OUT(2:1).

       DIG-TO-CHAR.
           EVALUATE WS-TMP-DIG
              WHEN 0 MOVE "0" TO WS-DIG-CH
              WHEN 1 MOVE "1" TO WS-DIG-CH
              WHEN 2 MOVE "2" TO WS-DIG-CH
              WHEN 3 MOVE "3" TO WS-DIG-CH
              WHEN 4 MOVE "4" TO WS-DIG-CH
              WHEN 5 MOVE "5" TO WS-DIG-CH
              WHEN 6 MOVE "6" TO WS-DIG-CH
              WHEN 7 MOVE "7" TO WS-DIG-CH
              WHEN 8 MOVE "8" TO WS-DIG-CH
              WHEN OTHER MOVE "9" TO WS-DIG-CH
           END-EVALUATE.

       STORE-FIELD-DEF.
           MOVE DF-FIELD-NAME TO WT-NAME(WS-FLD-CNT).
           MOVE DF-TYPE       TO WT-TYPE(WS-FLD-CNT).
           MOVE DF-LEN        TO WT-LEN(WS-FLD-CNT).
           MOVE DF-DEC        TO WT-DEC(WS-FLD-CNT).
           MOVE DF-IS-KEY     TO WT-KEY(WS-FLD-CNT).
           MOVE DF-REF-TABLE  TO WT-REF(WS-FLD-CNT).

           IF DF-IS-KEY = "J" OR DF-IS-KEY = "Y"
              MOVE WS-FLD-CNT TO WS-KEY-IDX
           END-IF.
           MOVE DF-LEN TO WS-TMP-NUM.
           PERFORM FMT-3DIG.
           MOVE WS-FMT-OUT TO WS-LEN-STR.
           MOVE DF-DEC TO WS-TMP-NUM.
           PERFORM FMT-2DIG.
           MOVE WS-FMT-OUT(1:2) TO WS-DEC-STR.
           MOVE SPACES TO WT-PIC(WS-FLD-CNT).
           MOVE SPACES TO WT-SCR-PIC(WS-FLD-CNT).
           EVALUATE DF-TYPE
              WHEN "9"
                 IF DF-DEC > 0
                    STRING "9(" WS-LEN-STR ")V9(" WS-DEC-STR ")"
                       DELIMITED BY SIZE INTO WT-PIC(WS-FLD-CNT)
                    END-STRING
                    STRING "Z(" WS-LEN-STR ").9(" WS-DEC-STR ")"
                       DELIMITED BY SIZE INTO WT-SCR-PIC(WS-FLD-CNT)
                    END-STRING
                 ELSE
                    STRING "9(" WS-LEN-STR ")"
                       DELIMITED BY SIZE INTO WT-PIC(WS-FLD-CNT)
                    END-STRING
                    STRING "Z(" WS-LEN-STR ")"
                       DELIMITED BY SIZE INTO WT-SCR-PIC(WS-FLD-CNT)
                    END-STRING
                 END-IF
              WHEN OTHER
                 STRING "X(" WS-LEN-STR ")"
                    DELIMITED BY SIZE INTO WT-PIC(WS-FLD-CNT)
                 END-STRING
                 STRING "X(" WS-LEN-STR ")"
                    DELIMITED BY SIZE INTO WT-SCR-PIC(WS-FLD-CNT)
                 END-STRING
           END-EVALUATE.

       CALC-LIST-COL.
           MOVE WT-LEN(WS-IDX) TO WS-DISP-W.
           IF WT-TYPE(WS-IDX) = "X" AND WS-DISP-W > 35
              MOVE 35 TO WS-DISP-W
           END-IF.
           IF WT-DEC(WS-IDX) > 0
              ADD 1 TO WS-DISP-W
           END-IF.
           IF WS-DISP-W < 10
              MOVE 10 TO WS-DISP-W
           END-IF.
           MOVE SPACES TO WS-LIST-PIC.
           IF WT-TYPE(WS-IDX) = "X"
              MOVE WS-DISP-W TO WS-TMP-NUM
              PERFORM FMT-3DIG
              STRING "X(" WS-FMT-OUT ")"
                 DELIMITED BY SIZE INTO WS-LIST-PIC
              END-STRING
           ELSE
              MOVE WT-SCR-PIC(WS-IDX) TO WS-LIST-PIC
           END-IF.

       WRITE-LINE.
           MOVE WS-LINE-BUF TO OUT-LINE.
           WRITE OUT-LINE.
           MOVE SPACES TO WS-LINE-BUF.

       GENERATE-CRUD.
           OPEN OUTPUT OUT-PROG.
           PERFORM GEN-IDENT-ENV.
           PERFORM GEN-DATA-DIV.
           PERFORM GEN-SCREEN-DIV.
           PERFORM GEN-PROC-DIV.
           CLOSE OUT-PROG.
           CALL "RENAME-CRUD" USING WS-OUT-FILE.

       GEN-IDENT-ENV.
           MOVE "       IDENTIFICATION DIVISION." TO WS-LINE-BUF.
           PERFORM WRITE-LINE.
           STRING "       PROGRAM-ID. " FUNCTION TRIM(WS-PROG-ID) "."
              DELIMITED BY SIZE INTO WS-LINE-BUF
           END-STRING.
           PERFORM WRITE-LINE.
           MOVE "       ENVIRONMENT DIVISION." TO WS-LINE-BUF.
           PERFORM WRITE-LINE.
           MOVE "       INPUT-OUTPUT SECTION." TO WS-LINE-BUF.
           PERFORM WRITE-LINE.
           MOVE "       FILE-CONTROL." TO WS-LINE-BUF.
           PERFORM WRITE-LINE.
           STRING "           SELECT DATA-FILE ASSIGN TO " WS-Q
                  FUNCTION TRIM(WS-DAT-FILE) WS-Q
              DELIMITED BY SIZE INTO WS-LINE-BUF
           END-STRING.
           PERFORM WRITE-LINE.
           MOVE "               ORGANIZATION IS INDEXED" TO WS-LINE-BUF.
           PERFORM WRITE-LINE.
           MOVE "               ACCESS MODE IS DYNAMIC" TO WS-LINE-BUF.
           PERFORM WRITE-LINE.
           STRING "               RECORD KEY IS REC-"
                  FUNCTION TRIM(WT-NAME(WS-KEY-IDX))
              DELIMITED BY SIZE INTO WS-LINE-BUF
           END-STRING.
           PERFORM WRITE-LINE.
           PERFORM VARYING WS-IDX FROM 1 BY 1 UNTIL WS-IDX > WS-FLD-CNT
              IF WT-KEY(WS-IDX) = "A"
                 STRING "               ALTERNATE RECORD KEY IS REC-"
                        FUNCTION TRIM(WT-NAME(WS-IDX))
                    DELIMITED BY SIZE INTO WS-LINE-BUF
                 END-STRING
                 PERFORM WRITE-LINE
                 MOVE "                  WITH DUPLICATES" TO WS-LINE-BUF
                 PERFORM WRITE-LINE
              END-IF
              IF WT-KEY(WS-IDX) = "U"
                 STRING "               ALTERNATE RECORD KEY IS REC-"
                        FUNCTION TRIM(WT-NAME(WS-IDX))
                    DELIMITED BY SIZE INTO WS-LINE-BUF
                 END-STRING
                 PERFORM WRITE-LINE
              END-IF
           END-PERFORM.
           MOVE "               FILE STATUS IS WS-FS." TO WS-LINE-BUF.
           PERFORM WRITE-LINE.
           PERFORM VARYING WS-IDX FROM 1 BY 1 UNTIL WS-IDX > WS-FLD-CNT
              IF WT-REF(WS-IDX) NOT = SPACES
                 MOVE WS-IDX TO WS-TMP-NUM
                 PERFORM FMT-2DIG
                 STRING "           SELECT REF-FILE-" WS-FMT-OUT(1:2)
                        " ASSIGN TO " WS-Q
                        FUNCTION TRIM(WT-REF(WS-IDX)) ".DAT" WS-Q
                    DELIMITED BY SIZE INTO WS-LINE-BUF
                 END-STRING
                 PERFORM WRITE-LINE
                 MOVE "               ORGANIZATION IS INDEXED" TO WS-LINE-BUF
                 PERFORM WRITE-LINE
                 MOVE "               ACCESS MODE IS DYNAMIC" TO WS-LINE-BUF
                 PERFORM WRITE-LINE
                 STRING "               RECORD KEY IS REF-KEY-"
                        WS-FMT-OUT(1:2)
                    DELIMITED BY SIZE INTO WS-LINE-BUF
                 END-STRING
                 PERFORM WRITE-LINE
                 MOVE "               FILE STATUS IS WS-REF-FS." 
                     TO WS-LINE-BUF
                 PERFORM WRITE-LINE
              END-IF
           END-PERFORM.

           IF WS-CHILD-CNT > 0
              STRING "           SELECT CHILD-FILE ASSIGN TO " WS-Q
                     FUNCTION TRIM(WS-CHILD-TABLE) ".DAT" WS-Q
                 DELIMITED BY SIZE INTO WS-LINE-BUF
              END-STRING
              PERFORM WRITE-LINE
              MOVE "               ORGANIZATION IS INDEXED" TO WS-LINE-BUF
              PERFORM WRITE-LINE
              MOVE "               ACCESS MODE IS DYNAMIC" TO WS-LINE-BUF
              PERFORM WRITE-LINE
              STRING "               RECORD KEY IS CH-"
                     FUNCTION TRIM(WC-NAME(WS-CHILD-KEY-IDX))
                 DELIMITED BY SIZE INTO WS-LINE-BUF
              END-STRING
              PERFORM WRITE-LINE
              STRING "               ALTERNATE RECORD KEY IS CH-"
                     FUNCTION TRIM(WS-CHILD-FK-NAME)
                 DELIMITED BY SIZE INTO WS-LINE-BUF
              END-STRING
              PERFORM WRITE-LINE
              MOVE "                  WITH DUPLICATES" TO WS-LINE-BUF
              PERFORM WRITE-LINE
              MOVE "               FILE STATUS IS WS-CH-FS."
                TO WS-LINE-BUF
              PERFORM WRITE-LINE
           END-IF.

       WRITE-REF-FIELDS.
           MOVE 0 TO WS-REF-F-CNT.
           MOVE "N" TO WS-EOF.
           MOVE FUNCTION TRIM(WT-REF(WS-IDX)) TO WS-REF-TBL-TRIM.
           OPEN INPUT DICT-FIELD-FILE.
           IF WS-DF-STATUS NOT = "00"
              EXIT PARAGRAPH
           END-IF.
           MOVE SPACES TO DF-KEY.
           START DICT-FIELD-FILE KEY >= DF-KEY
              INVALID KEY
                 CLOSE DICT-FIELD-FILE
                 EXIT PARAGRAPH
           END-START.
           PERFORM UNTIL WS-EOF = "Y"
              READ DICT-FIELD-FILE NEXT RECORD
                 AT END MOVE "Y" TO WS-EOF
                 NOT AT END
                    MOVE FUNCTION TRIM(DF-KEY(1:12)) TO WS-KEY-TBL-TRIM
                    IF WS-KEY-TBL-TRIM = WS-REF-TBL-TRIM
                       ADD 1 TO WS-REF-F-CNT
                       PERFORM WRITE-ONE-REF-FIELD
                    END-IF
              END-READ
           END-PERFORM.
           CLOSE DICT-FIELD-FILE.

       WRITE-ONE-REF-FIELD.
           MOVE DF-LEN TO WS-TMP-NUM.
           PERFORM FMT-3DIG.
           MOVE WS-FMT-OUT TO WS-LEN-STR.
           MOVE DF-DEC TO WS-TMP-NUM.
           PERFORM FMT-2DIG.
           MOVE WS-FMT-OUT(1:2) TO WS-DEC-STR.
           MOVE WS-IDX TO WS-TMP-NUM.
           PERFORM FMT-2DIG.
           IF DF-IS-KEY = "J" OR DF-IS-KEY = "Y"
              STRING "           05 REF-KEY-" WS-FMT-OUT(1:2)
                     " PIC X(" WS-LEN-STR ")."
                 DELIMITED BY SIZE INTO WS-LINE-BUF
              END-STRING
              IF DF-TYPE = "9"
                 MOVE SPACES TO WS-LINE-BUF
                 IF DF-DEC > 0
                    STRING "           05 REF-KEY-" WS-FMT-OUT(1:2)
                           " PIC 9(" WS-LEN-STR ")V9(" WS-DEC-STR ")."
                       DELIMITED BY SIZE INTO WS-LINE-BUF
                    END-STRING
                 ELSE
                    STRING "           05 REF-KEY-" WS-FMT-OUT(1:2)
                           " PIC 9(" WS-LEN-STR ")."
                       DELIMITED BY SIZE INTO WS-LINE-BUF
                    END-STRING
                 END-IF
              END-IF
           ELSE
              MOVE WS-REF-F-CNT TO WS-TMP-NUM
              PERFORM FMT-2DIG
              IF DF-TYPE = "9"
                 IF DF-DEC > 0
                    STRING "           05 REF-F-" WS-FMT-OUT(1:2)
                           " PIC 9(" WS-LEN-STR ")V9(" WS-DEC-STR ")."
                       DELIMITED BY SIZE INTO WS-LINE-BUF
                    END-STRING
                 ELSE
                    STRING "           05 REF-F-" WS-FMT-OUT(1:2)
                           " PIC 9(" WS-LEN-STR ")."
                       DELIMITED BY SIZE INTO WS-LINE-BUF
                    END-STRING
                 END-IF
              ELSE
                 STRING "           05 REF-F-" WS-FMT-OUT(1:2)
                        " PIC X(" WS-LEN-STR ")."
                    DELIMITED BY SIZE INTO WS-LINE-BUF
                 END-STRING
              END-IF
           END-IF.
           PERFORM WRITE-LINE.

       GEN-DATA-DIV.
           MOVE "       DATA DIVISION." TO WS-LINE-BUF.
           PERFORM WRITE-LINE.
           MOVE "       FILE SECTION." TO WS-LINE-BUF.
           PERFORM WRITE-LINE.
           MOVE "       FD  DATA-FILE." TO WS-LINE-BUF.
           PERFORM WRITE-LINE.
           MOVE "       01  DATA-REC." TO WS-LINE-BUF.
           PERFORM WRITE-LINE.
           PERFORM VARYING WS-IDX FROM 1 BY 1 UNTIL WS-IDX > WS-FLD-CNT
              STRING "           05 REC-"
                     FUNCTION TRIM(WT-NAME(WS-IDX))
                     " PIC " FUNCTION TRIM(WT-PIC(WS-IDX)) "."
                 DELIMITED BY SIZE INTO WS-LINE-BUF
              END-STRING
              PERFORM WRITE-LINE
           END-PERFORM.
           
           PERFORM VARYING WS-IDX FROM 1 BY 1 UNTIL WS-IDX > WS-FLD-CNT
              IF WT-REF(WS-IDX) NOT = SPACES
                 MOVE WS-IDX TO WS-TMP-NUM
                 PERFORM FMT-2DIG
                 STRING "       FD  REF-FILE-" WS-FMT-OUT(1:2) "."
                    DELIMITED BY SIZE INTO WS-LINE-BUF
                 END-STRING
                 PERFORM WRITE-LINE
                 STRING "       01  REF-REC-" WS-FMT-OUT(1:2) "."
                    DELIMITED BY SIZE INTO WS-LINE-BUF
                 END-STRING
                 PERFORM WRITE-LINE
                 PERFORM WRITE-REF-FIELDS
              END-IF
           END-PERFORM.
           
           IF WS-CHILD-CNT > 0
              MOVE "       FD  CHILD-FILE." TO WS-LINE-BUF
              PERFORM WRITE-LINE
              MOVE "       01  CHILD-REC." TO WS-LINE-BUF
              PERFORM WRITE-LINE
              PERFORM VARYING WS-IDX FROM 1 BY 1 UNTIL WS-IDX > WS-CHILD-CNT
                 STRING "           05 CH-"
                     FUNCTION TRIM(WC-NAME(WS-IDX))
                     " PIC " FUNCTION TRIM(WC-PIC(WS-IDX)) "."
                    DELIMITED BY SIZE INTO WS-LINE-BUF
                 END-STRING
                 PERFORM WRITE-LINE
              END-PERFORM
           END-IF.
           
           MOVE "       WORKING-STORAGE SECTION." TO WS-LINE-BUF.
           PERFORM WRITE-LINE.
           MOVE "       01  WS-FS             PIC XX VALUE SPACES."
             TO WS-LINE-BUF.
           PERFORM WRITE-LINE.
           
           MOVE 0 TO WS-HAS-REF.
           PERFORM VARYING WS-IDX FROM 1 BY 1 UNTIL WS-IDX > WS-FLD-CNT
              IF WT-REF(WS-IDX) NOT = SPACES
                 MOVE 1 TO WS-HAS-REF
              END-IF
           END-PERFORM.
           IF WS-HAS-REF = 1
              MOVE "       01  WS-REF-FS         PIC XX VALUE SPACES."
                TO WS-LINE-BUF
              PERFORM WRITE-LINE
              MOVE "       01  WS-REF-ERR        PIC 9(01) VALUE 0."
                TO WS-LINE-BUF
              PERFORM WRITE-LINE
           END-IF.
           
           PERFORM WRITE-LINE.
           MOVE "       01  WS-MSG            PIC X(76) VALUE SPACES."
             TO WS-LINE-BUF.
           PERFORM WRITE-LINE.
           MOVE "       01  WS-CONF           PIC X VALUE SPACE."
             TO WS-LINE-BUF.
           PERFORM WRITE-LINE.
           STRING "       01  WS-EOF            PIC X VALUE "
                  WS-Q "N" WS-Q "."
              DELIMITED BY SIZE INTO WS-LINE-BUF
           END-STRING.
           PERFORM WRITE-LINE.
           MOVE "       01  WS-IDX            PIC 9(02) VALUE 0."
             TO WS-LINE-BUF.
           PERFORM WRITE-LINE.
           MOVE "       01  WS-SEL            PIC 9(02) VALUE 1."
             TO WS-LINE-BUF.
           PERFORM WRITE-LINE.
           MOVE "       01  WS-CNT            PIC 9(02) VALUE 0."
             TO WS-LINE-BUF.
           PERFORM WRITE-LINE.
           MOVE "       01  WS-SCR-REC." TO WS-LINE-BUF.
           PERFORM WRITE-LINE.
           PERFORM VARYING WS-IDX FROM 1 BY 1 UNTIL WS-IDX > WS-FLD-CNT
              STRING "           05 SCR-"
                     FUNCTION TRIM(WT-NAME(WS-IDX))
                     " PIC " FUNCTION TRIM(WT-PIC(WS-IDX)) "."
                 DELIMITED BY SIZE INTO WS-LINE-BUF
              END-STRING
              PERFORM WRITE-LINE
           END-PERFORM.
           STRING "       01  GR-KEY            PIC "
                  FUNCTION TRIM(WT-PIC(WS-KEY-IDX))
                  " OCCURS 12 TIMES."
              DELIMITED BY SIZE INTO WS-LINE-BUF
           END-STRING.
           PERFORM WRITE-LINE.
           MOVE "       01  GR-SEL            PIC 9(01) OCCURS 12 TIMES."
             TO WS-LINE-BUF.
           PERFORM WRITE-LINE.
           PERFORM VARYING WS-IDX FROM 1 BY 1 UNTIL WS-IDX > WS-FLD-CNT
              PERFORM CALC-LIST-COL
              STRING "       01  GR-C-"
                     FUNCTION TRIM(WT-NAME(WS-IDX))
                     " PIC " FUNCTION TRIM(WS-LIST-PIC)
                     " OCCURS 12 TIMES."
                 DELIMITED BY SIZE INTO WS-LINE-BUF
              END-STRING
              PERFORM WRITE-LINE
           END-PERFORM.

           IF WS-CHILD-CNT > 0
              MOVE "       01  WS-CH-FS          PIC XX VALUE SPACES."
                TO WS-LINE-BUF
              PERFORM WRITE-LINE
              MOVE "       01  WS-CH-CNT         PIC 9(02) VALUE 0."
                TO WS-LINE-BUF
              PERFORM WRITE-LINE
              
             MOVE "       01  WS-CH-KEY         PIC X(01) VALUE SPACE."
                TO WS-LINE-BUF
             PERFORM WRITE-LINE
             STRING "       01  WS-CH-HDR-KEY     PIC "
                 FUNCTION TRIM(WT-PIC(WS-KEY-IDX)) "."
                 DELIMITED BY SIZE INTO WS-LINE-BUF
             END-STRING
             PERFORM WRITE-LINE

             MOVE "       01  WS-CH-SCR-REC." TO WS-LINE-BUF
             PERFORM WRITE-LINE
             PERFORM VARYING WS-IDX FROM 1 BY 1 UNTIL WS-IDX > WS-CHILD-CNT
                STRING "           05 CH-SCR-"
                       FUNCTION TRIM(WC-NAME(WS-IDX))
                       " PIC " FUNCTION TRIM(WC-PIC(WS-IDX)) "."
                   DELIMITED BY SIZE INTO WS-LINE-BUF
                END-STRING
                PERFORM WRITE-LINE
             END-PERFORM

             PERFORM VARYING WS-IDX FROM 1 BY 1 UNTIL WS-IDX > WS-CHILD-CNT
                STRING "       01  CH-C-"
                    FUNCTION TRIM(WC-NAME(WS-IDX))
                    " PIC " FUNCTION TRIM(WC-SCR-PIC(WS-IDX))
                    " OCCURS 12 TIMES."
                   DELIMITED BY SIZE INTO WS-LINE-BUF
                END-STRING
                PERFORM WRITE-LINE
             END-PERFORM
           END-IF.

       GEN-SCREEN-DIV.
           MOVE "       SCREEN SECTION." TO WS-LINE-BUF.
           PERFORM WRITE-LINE.
           MOVE "       01  SCR-LIST." TO WS-LINE-BUF.
           PERFORM WRITE-LINE.
           MOVE "           05 BLANK SCREEN." TO WS-LINE-BUF.
           PERFORM WRITE-LINE.

           STRING "           05 LINE 01 COLUMN 01 VALUE " WS-Q
                  " CRUD BEHEER: " FUNCTION TRIM(WS-ACT-TABLE)
                  " " WS-Q
              DELIMITED BY SIZE INTO WS-LINE-BUF
           END-STRING.
           PERFORM WRITE-LINE.
           MOVE "              REVERSE-VIDEO." TO WS-LINE-BUF.
           PERFORM WRITE-LINE.
           MOVE 2 TO WS-COL-POS.
           PERFORM VARYING WS-IDX FROM 1 BY 1 UNTIL WS-IDX > WS-FLD-CNT
              PERFORM CALC-LIST-COL
              COMPUTE WS-COL-END = WS-COL-POS + WS-DISP-W
              IF WS-COL-END <= 79
                 MOVE WS-COL-POS TO WS-TMP-NUM
                 PERFORM FMT-2DIG
                 MOVE WS-FMT-OUT(1:2) TO WS-COL-STR
                 STRING "           05 LINE 03 COLUMN " WS-COL-STR
                        " VALUE " WS-Q
                        FUNCTION TRIM(WT-NAME(WS-IDX)) WS-Q
                        " HIGHLIGHT."
                    DELIMITED BY SIZE INTO WS-LINE-BUF
                 END-STRING
                 PERFORM WRITE-LINE
                 IF WT-TYPE(WS-IDX) = "9"
                    STRING "           05 LINE 05 COLUMN " WS-COL-STR
                           " PIC " FUNCTION TRIM(WS-LIST-PIC)
                           " FROM GR-C-" FUNCTION TRIM(WT-NAME(WS-IDX))
                       DELIMITED BY SIZE INTO WS-LINE-BUF
                    END-STRING
                    PERFORM WRITE-LINE
                    MOVE "              OCCURS 12 BLANK WHEN ZERO"
                      TO WS-LINE-BUF
                    PERFORM WRITE-LINE
                    MOVE "              REVERSE-VIDEO USING GR-SEL."
                      TO WS-LINE-BUF
                    PERFORM WRITE-LINE
                 ELSE
                    STRING "           05 LINE 05 COLUMN " WS-COL-STR
                           " PIC " FUNCTION TRIM(WS-LIST-PIC)
                           " FROM GR-C-" FUNCTION TRIM(WT-NAME(WS-IDX))
                       DELIMITED BY SIZE INTO WS-LINE-BUF
                    END-STRING
                    PERFORM WRITE-LINE
                    MOVE "              OCCURS 12 REVERSE-VIDEO USING GR-SEL."
                      TO WS-LINE-BUF
                    PERFORM WRITE-LINE
                 END-IF
                 ADD WS-DISP-W TO WS-COL-POS
                 ADD 2 TO WS-COL-POS
              END-IF
           END-PERFORM.
           MOVE "           05 LINE 21 COLUMN 02 VALUE"
             TO WS-LINE-BUF.
           PERFORM WRITE-LINE.
           
           IF WS-CHILD-CNT > 0
              STRING "              " WS-Q
                  "F2=Nieuw  F3=Wijzig  F4=Wis  "
                  "F5=Details  ESC=Stop" WS-Q "."
                 DELIMITED BY SIZE INTO WS-LINE-BUF
              END-STRING
           ELSE
              STRING "              " WS-Q
                  "F2=Nieuw  F3=Wijzig  F4=Wis  "
                  "PgUp/PgDn=Blader  ESC=Stop" WS-Q "."
                 DELIMITED BY SIZE INTO WS-LINE-BUF
              END-STRING
           END-IF.
           PERFORM WRITE-LINE.
           
           MOVE "           05 LINE 23 COLUMN 02 PIC X(76) FROM WS-MSG"
             TO WS-LINE-BUF.
           PERFORM WRITE-LINE.
           MOVE "              HIGHLIGHT." TO WS-LINE-BUF.
           PERFORM WRITE-LINE.
           MOVE "           05 LINE 23 COLUMN 78 PIC X USING WS-CONF."
             TO WS-LINE-BUF.
           PERFORM WRITE-LINE.

           MOVE "       01  SCR-EDIT." TO WS-LINE-BUF.
           PERFORM WRITE-LINE.
           MOVE "           05 BLANK SCREEN." TO WS-LINE-BUF.
           PERFORM WRITE-LINE.

           STRING "           05 LINE 01 COLUMN 01 VALUE " WS-Q
                  " MUTATIE SCHERM: " FUNCTION TRIM(WS-ACT-TABLE)
                  " " WS-Q
              DELIMITED BY SIZE INTO WS-LINE-BUF
           END-STRING.
           PERFORM WRITE-LINE.
           MOVE "              REVERSE-VIDEO." TO WS-LINE-BUF.
           PERFORM WRITE-LINE.
           MOVE 4 TO WS-ROW-NUM.
           PERFORM VARYING WS-IDX FROM 1 BY 1 UNTIL WS-IDX > WS-FLD-CNT
              IF WS-ROW-NUM <= 19
                 MOVE WS-ROW-NUM TO WS-TMP-NUM
                 PERFORM FMT-2DIG
                 MOVE WS-FMT-OUT(1:2) TO WS-ROW-STR
                 STRING "           05 LINE " WS-ROW-STR
                        " COLUMN 02 VALUE " WS-Q
                        WT-NAME(WS-IDX) " : " WS-Q "."
                    DELIMITED BY SIZE INTO WS-LINE-BUF
                 END-STRING
                 PERFORM WRITE-LINE
                 IF WT-TYPE(WS-IDX) = "9"
                    STRING "           05 LINE " WS-ROW-STR
                           " COLUMN 20 PIC "
                           FUNCTION TRIM(WT-SCR-PIC(WS-IDX))
                           " USING SCR-"
                           FUNCTION TRIM(WT-NAME(WS-IDX))
                       DELIMITED BY SIZE INTO WS-LINE-BUF
                    END-STRING
                    PERFORM WRITE-LINE
                    MOVE "              BLANK WHEN ZERO"
                      TO WS-LINE-BUF
                    PERFORM WRITE-LINE
                    MOVE "              BACKGROUND-COLOR 7 FOREGROUND-COLOR 0."
                      TO WS-LINE-BUF
                 ELSE
                    STRING "           05 LINE " WS-ROW-STR
                           " COLUMN 20 PIC "
                           FUNCTION TRIM(WT-SCR-PIC(WS-IDX))
                           " USING SCR-"
                           FUNCTION TRIM(WT-NAME(WS-IDX))
                       DELIMITED BY SIZE INTO WS-LINE-BUF
                    END-STRING
                    PERFORM WRITE-LINE
                    MOVE "              BACKGROUND-COLOR 7 FOREGROUND-COLOR 0."
                      TO WS-LINE-BUF
                 END-IF
                 PERFORM WRITE-LINE
                 ADD 1 TO WS-ROW-NUM
              END-IF
           END-PERFORM.
           MOVE "           05 LINE 21 COLUMN 02 VALUE"
             TO WS-LINE-BUF.
           PERFORM WRITE-LINE.
           STRING "              " WS-Q
                  "ENTER=Opslaan   ESC=Annuleren" WS-Q "."
              DELIMITED BY SIZE INTO WS-LINE-BUF
           END-STRING.
           PERFORM WRITE-LINE.
           MOVE "           05 LINE 23 COLUMN 02 PIC X(76) FROM WS-MSG"
             TO WS-LINE-BUF.
           PERFORM WRITE-LINE.
           MOVE "              HIGHLIGHT." TO WS-LINE-BUF.
           PERFORM WRITE-LINE.

           MOVE "       01  SCR-CONFIRM." TO WS-LINE-BUF.
           PERFORM WRITE-LINE.
           MOVE "           05 LINE 23 COLUMN 02 BLANK LINE."
             TO WS-LINE-BUF.
           PERFORM WRITE-LINE.
           MOVE "           05 LINE 23 COLUMN 02 VALUE"
             TO WS-LINE-BUF.
           PERFORM WRITE-LINE.
           STRING "              " WS-Q
                  "Record verwijderen? (J/N): " WS-Q
              DELIMITED BY SIZE INTO WS-LINE-BUF
           END-STRING.
           PERFORM WRITE-LINE.
           MOVE "              HIGHLIGHT." TO WS-LINE-BUF.
           PERFORM WRITE-LINE.
           MOVE "           05 LINE 23 COLUMN 30 PIC X USING WS-CONF"
             TO WS-LINE-BUF.
           PERFORM WRITE-LINE.
           MOVE "              BACKGROUND-COLOR 7 FOREGROUND-COLOR 0."
             TO WS-LINE-BUF.
           PERFORM WRITE-LINE.

           IF WS-CHILD-CNT > 0
              MOVE "       01  SCR-CHILD." TO WS-LINE-BUF
              PERFORM WRITE-LINE
              MOVE "           05 BLANK SCREEN." TO WS-LINE-BUF
              PERFORM WRITE-LINE
              
              STRING "           05 LINE 01 COLUMN 01 VALUE " WS-Q
                     " DETAILS (" FUNCTION TRIM(WS-CHILD-TABLE)
                     ") VOOR: " WS-Q
                 DELIMITED BY SIZE INTO WS-LINE-BUF
              END-STRING
              PERFORM WRITE-LINE
              MOVE "              REVERSE-VIDEO." TO WS-LINE-BUF
              PERFORM WRITE-LINE
                
              STRING "           05 LINE 01 COLUMN 32 PIC "
                     FUNCTION TRIM(WT-SCR-PIC(WS-KEY-IDX))
                     " FROM WS-CH-HDR-KEY REVERSE-VIDEO."
                 DELIMITED BY SIZE INTO WS-LINE-BUF
              END-STRING
              PERFORM WRITE-LINE
              MOVE 2 TO WS-COL-POS
              PERFORM VARYING WS-IDX FROM 1 BY 1 UNTIL WS-IDX > WS-CHILD-CNT
                 MOVE WC-LEN(WS-IDX) TO WS-DISP-W
                 IF WC-DEC(WS-IDX) > 0 ADD 1 TO WS-DISP-W END-IF
                 IF WS-DISP-W < 10 MOVE 10 TO WS-DISP-W END-IF
                 COMPUTE WS-COL-END = WS-COL-POS + WS-DISP-W
                 IF WS-COL-END <= 79
                    MOVE WS-COL-POS TO WS-TMP-NUM
                    PERFORM FMT-2DIG
                    MOVE WS-FMT-OUT(1:2) TO WS-COL-STR
                    STRING "           05 LINE 03 COLUMN " WS-COL-STR
                           " VALUE " WS-Q
                           FUNCTION TRIM(WC-NAME(WS-IDX)) WS-Q
                           " HIGHLIGHT."
                       DELIMITED BY SIZE INTO WS-LINE-BUF
                    END-STRING
                    PERFORM WRITE-LINE
                    
                    IF WC-TYPE(WS-IDX) = "9"
                       STRING "           05 LINE 05 COLUMN " WS-COL-STR
                              " PIC " FUNCTION TRIM(WC-SCR-PIC(WS-IDX))
                              " FROM CH-C-" FUNCTION TRIM(WC-NAME(WS-IDX))
                          DELIMITED BY SIZE INTO WS-LINE-BUF
                       END-STRING
                       PERFORM WRITE-LINE
                       MOVE "              OCCURS 12 BLANK WHEN ZERO."
                         TO WS-LINE-BUF
                       PERFORM WRITE-LINE
                    ELSE
                       STRING "           05 LINE 05 COLUMN " WS-COL-STR
                              " PIC " FUNCTION TRIM(WC-SCR-PIC(WS-IDX))
                              " FROM CH-C-" FUNCTION TRIM(WC-NAME(WS-IDX))
                              " OCCURS 12."
                          DELIMITED BY SIZE INTO WS-LINE-BUF
                       END-STRING
                       PERFORM WRITE-LINE
                    END-IF
                    
                    ADD WS-DISP-W TO WS-COL-POS
                    ADD 2 TO WS-COL-POS
                 END-IF
              END-PERFORM
              
              MOVE "           05 LINE 21 COLUMN 02 VALUE" TO WS-LINE-BUF
              PERFORM WRITE-LINE
              STRING "              " WS-Q
                  "F2=Nieuw  ENTER/ESC=Terug" WS-Q "."
              DELIMITED BY SIZE INTO WS-LINE-BUF
              END-STRING
              PERFORM WRITE-LINE

              MOVE "           05 LINE 23 COLUMN 02 PIC X(76) FROM WS-MSG HIGHLIGHT."
                TO WS-LINE-BUF
              PERFORM WRITE-LINE
              MOVE "           05 LINE 23 COLUMN 78 PIC X USING WS-CH-KEY."
                TO WS-LINE-BUF
              PERFORM WRITE-LINE
              
              MOVE "       01  SCR-CH-EDIT." TO WS-LINE-BUF
              PERFORM WRITE-LINE
              MOVE "           05 BLANK SCREEN." TO WS-LINE-BUF
              PERFORM WRITE-LINE
              STRING "           05 LINE 01 COLUMN 01 VALUE " WS-Q
                  " NIEUW DETAIL RECORD: " FUNCTION TRIM(WS-CHILD-TABLE)
                  " " WS-Q
                 DELIMITED BY SIZE INTO WS-LINE-BUF
              END-STRING
              PERFORM WRITE-LINE
              MOVE "              REVERSE-VIDEO." TO WS-LINE-BUF
              PERFORM WRITE-LINE
              MOVE 4 TO WS-ROW-NUM
              PERFORM VARYING WS-IDX FROM 1 BY 1 UNTIL WS-IDX > WS-CHILD-CNT
              IF WS-ROW-NUM <= 19
                 MOVE WS-ROW-NUM TO WS-TMP-NUM
                 PERFORM FMT-2DIG
                 MOVE WS-FMT-OUT(1:2) TO WS-ROW-STR
                 STRING "           05 LINE " WS-ROW-STR
                        " COLUMN 02 VALUE " WS-Q
                        WC-NAME(WS-IDX) " : " WS-Q "."
                    DELIMITED BY SIZE INTO WS-LINE-BUF
                 END-STRING
                 PERFORM WRITE-LINE
                 
                    IF WC-NAME(WS-IDX) = WS-CHILD-FK-NAME
                       STRING "           05 LINE " WS-ROW-STR
                              " COLUMN 20 PIC "
                              FUNCTION TRIM(WC-SCR-PIC(WS-IDX))
                              " FROM CH-SCR-"
                              FUNCTION TRIM(WC-NAME(WS-IDX))
                          DELIMITED BY SIZE INTO WS-LINE-BUF
                       END-STRING
                       PERFORM WRITE-LINE
                       MOVE "              HIGHLIGHT." TO WS-LINE-BUF
                       PERFORM WRITE-LINE
                    ELSE
                       IF WC-TYPE(WS-IDX) = "9"
                          STRING "           05 LINE " WS-ROW-STR
                                 " COLUMN 20 PIC "
                                 FUNCTION TRIM(WC-SCR-PIC(WS-IDX))
                                 " USING CH-SCR-"
                                 FUNCTION TRIM(WC-NAME(WS-IDX))
                             DELIMITED BY SIZE INTO WS-LINE-BUF
                          END-STRING
                          PERFORM WRITE-LINE
                          MOVE "              BLANK WHEN ZERO" TO WS-LINE-BUF
                          PERFORM WRITE-LINE
                          MOVE "              BACKGROUND-COLOR 7 FOREGROUND-COLOR 0."
                            TO WS-LINE-BUF
                       ELSE
                          STRING "           05 LINE " WS-ROW-STR
                                 " COLUMN 20 PIC "
                                 FUNCTION TRIM(WC-SCR-PIC(WS-IDX))
                                 " USING CH-SCR-"
                                 FUNCTION TRIM(WC-NAME(WS-IDX))
                             DELIMITED BY SIZE INTO WS-LINE-BUF
                          END-STRING
                          PERFORM WRITE-LINE
                          MOVE "              BACKGROUND-COLOR 7 FOREGROUND-COLOR 0."
                            TO WS-LINE-BUF
                       END-IF
                       PERFORM WRITE-LINE
                    END-IF
                    
                    PERFORM WRITE-LINE
                    ADD 1 TO WS-ROW-NUM
              END-IF
              END-PERFORM
              MOVE "           05 LINE 21 COLUMN 02 VALUE" TO WS-LINE-BUF
              PERFORM WRITE-LINE
              STRING "              " WS-Q
                  "ENTER=Opslaan   ESC=Annuleren" WS-Q "."
                 DELIMITED BY SIZE INTO WS-LINE-BUF
              END-STRING
              PERFORM WRITE-LINE
              MOVE "           05 LINE 23 COLUMN 02 PIC X(76) FROM WS-MSG HIGHLIGHT."
                TO WS-LINE-BUF
              PERFORM WRITE-LINE
              
           END-IF.

       GEN-PROC-DIV.
           MOVE "       PROCEDURE DIVISION." TO WS-LINE-BUF.
           PERFORM WRITE-LINE.
           MOVE "       MAIN-LOGIC." TO WS-LINE-BUF.
           PERFORM WRITE-LINE.
           MOVE "           OPEN I-O DATA-FILE." TO WS-LINE-BUF.
           PERFORM WRITE-LINE.
           STRING "           IF WS-FS = " WS-Q "35" WS-Q
              DELIMITED BY SIZE INTO WS-LINE-BUF
           END-STRING.
           PERFORM WRITE-LINE.
           MOVE "              OPEN OUTPUT DATA-FILE"
             TO WS-LINE-BUF.
           PERFORM WRITE-LINE.
           MOVE "              CLOSE DATA-FILE" TO WS-LINE-BUF.
           PERFORM WRITE-LINE.
           MOVE "              OPEN I-O DATA-FILE" TO WS-LINE-BUF.
           PERFORM WRITE-LINE.
           MOVE "           END-IF." TO WS-LINE-BUF.
           PERFORM WRITE-LINE.
           MOVE "           PERFORM LOAD-PAGE." TO WS-LINE-BUF.
           PERFORM WRITE-LINE.
           MOVE "           PERFORM UNTIL WS-CRT-STATUS = 2005"
             TO WS-LINE-BUF.
           PERFORM WRITE-LINE.
           MOVE "              PERFORM UPDATE-SEL"
             TO WS-LINE-BUF.
           PERFORM WRITE-LINE.
           MOVE "              DISPLAY SCR-LIST"
             TO WS-LINE-BUF.
           PERFORM WRITE-LINE.
           MOVE "              ACCEPT SCR-LIST" TO WS-LINE-BUF.
           PERFORM WRITE-LINE.
           MOVE "              EVALUATE WS-CRT-STATUS" TO WS-LINE-BUF.
           PERFORM WRITE-LINE.
           MOVE "                 WHEN 1002" TO WS-LINE-BUF.
           PERFORM WRITE-LINE.
           MOVE "                    PERFORM DO-ADD" TO WS-LINE-BUF.
           PERFORM WRITE-LINE.
           MOVE "                 WHEN 1003" TO WS-LINE-BUF.
           PERFORM WRITE-LINE.
           MOVE "                    PERFORM DO-EDIT" TO WS-LINE-BUF.
           PERFORM WRITE-LINE.
           MOVE "                 WHEN 1004" TO WS-LINE-BUF.
           PERFORM WRITE-LINE.
           MOVE "                    PERFORM DO-DELETE" TO WS-LINE-BUF.
           PERFORM WRITE-LINE.
        
           IF WS-CHILD-CNT > 0
              MOVE "                 WHEN 1005" TO WS-LINE-BUF
              PERFORM WRITE-LINE
              MOVE "                    PERFORM DO-SHOW-CHILDREN" TO WS-LINE-BUF
              PERFORM WRITE-LINE
           END-IF.
           
           MOVE "                 WHEN 2001" TO WS-LINE-BUF.
           PERFORM WRITE-LINE.
           MOVE "                    IF WS-SEL > 1" TO WS-LINE-BUF.
           PERFORM WRITE-LINE.
           MOVE "                       SUBTRACT 1 FROM WS-SEL"
             TO WS-LINE-BUF.
           PERFORM WRITE-LINE.
           MOVE "                    END-IF" TO WS-LINE-BUF.
           PERFORM WRITE-LINE.
           MOVE "                 WHEN 2002" TO WS-LINE-BUF.
           PERFORM WRITE-LINE.
           MOVE "                    IF WS-SEL < WS-CNT" TO WS-LINE-BUF.
           PERFORM WRITE-LINE.
           MOVE "                       ADD 1 TO WS-SEL" TO WS-LINE-BUF.
           PERFORM WRITE-LINE.
           MOVE "                    END-IF" TO WS-LINE-BUF.
           PERFORM WRITE-LINE.
           MOVE "                 WHEN 2003" TO WS-LINE-BUF.
           PERFORM WRITE-LINE.
           MOVE "                    PERFORM LOAD-PREV-PAGE"
             TO WS-LINE-BUF.
           PERFORM WRITE-LINE.
           MOVE "                 WHEN 2004" TO WS-LINE-BUF.
           PERFORM WRITE-LINE.
           MOVE "                    PERFORM LOAD-NEXT-PAGE"
             TO WS-LINE-BUF.
           PERFORM WRITE-LINE.
           MOVE "              END-EVALUATE" TO WS-LINE-BUF.
           PERFORM WRITE-LINE.
           MOVE "           END-PERFORM." TO WS-LINE-BUF.
           PERFORM WRITE-LINE.
           MOVE "           CLOSE DATA-FILE." TO WS-LINE-BUF.
           PERFORM WRITE-LINE.
           MOVE "           STOP RUN." TO WS-LINE-BUF.
           PERFORM WRITE-LINE.

           PERFORM GEN-CRUD-PARAGRAPHS.

       GEN-CRUD-PARAGRAPHS.
           MOVE "       UPDATE-SEL." TO WS-LINE-BUF.
           PERFORM WRITE-LINE.
           MOVE "           PERFORM VARYING WS-IDX FROM 1 BY 1"
             TO WS-LINE-BUF.
           PERFORM WRITE-LINE.
           MOVE "              UNTIL WS-IDX > 12" TO WS-LINE-BUF.
           PERFORM WRITE-LINE.
           MOVE "              IF WS-IDX = WS-SEL AND WS-CNT > 0"
             TO WS-LINE-BUF.
           PERFORM WRITE-LINE.
           MOVE "                 MOVE 1 TO GR-SEL(WS-IDX)"
             TO WS-LINE-BUF.
           PERFORM WRITE-LINE.
           MOVE "              ELSE" TO WS-LINE-BUF.
           PERFORM WRITE-LINE.
           MOVE "                 MOVE 0 TO GR-SEL(WS-IDX)"
             TO WS-LINE-BUF.
           PERFORM WRITE-LINE.
           MOVE "              END-IF" TO WS-LINE-BUF.
           PERFORM WRITE-LINE.
           MOVE "           END-PERFORM." TO WS-LINE-BUF.
           PERFORM WRITE-LINE.

           MOVE "       CLEAR-GRID." TO WS-LINE-BUF.
           PERFORM WRITE-LINE.
           MOVE "           INITIALIZE GR-KEY." TO WS-LINE-BUF.
           PERFORM WRITE-LINE.
           PERFORM VARYING WS-IDX FROM 1 BY 1 UNTIL WS-IDX > WS-FLD-CNT
              STRING "           INITIALIZE GR-C-"
                     FUNCTION TRIM(WT-NAME(WS-IDX)) "."
                 DELIMITED BY SIZE INTO WS-LINE-BUF
              END-STRING
              PERFORM WRITE-LINE
           END-PERFORM.

           MOVE "       LOAD-PAGE." TO WS-LINE-BUF.
           PERFORM WRITE-LINE.
           MOVE "           PERFORM CLEAR-GRID." TO WS-LINE-BUF.
           PERFORM WRITE-LINE.
           MOVE "           MOVE 0 TO WS-CNT." TO WS-LINE-BUF.
           PERFORM WRITE-LINE.
           MOVE "           MOVE 1 TO WS-SEL." TO WS-LINE-BUF.
           PERFORM WRITE-LINE.
           STRING "           MOVE " WS-Q "N" WS-Q " TO WS-EOF."
              DELIMITED BY SIZE INTO WS-LINE-BUF
           END-STRING.
           PERFORM WRITE-LINE.
           MOVE "           MOVE LOW-VALUES TO DATA-REC." TO WS-LINE-BUF.
           PERFORM WRITE-LINE.
           STRING "           START DATA-FILE KEY IS >= REC-"
                  FUNCTION TRIM(WT-NAME(WS-KEY-IDX))
              DELIMITED BY SIZE INTO WS-LINE-BUF
           END-STRING.
           PERFORM WRITE-LINE.
           STRING "              INVALID KEY MOVE " WS-Q "Y" WS-Q
                  " TO WS-EOF"
              DELIMITED BY SIZE INTO WS-LINE-BUF
           END-STRING.
           PERFORM WRITE-LINE.
           MOVE "           END-START." TO WS-LINE-BUF.
           PERFORM WRITE-LINE.
           MOVE "           PERFORM READ-BATCH." TO WS-LINE-BUF.
           PERFORM WRITE-LINE.

           MOVE "       LOAD-NEXT-PAGE." TO WS-LINE-BUF.
           PERFORM WRITE-LINE.
           MOVE "           IF WS-CNT = 0 EXIT PARAGRAPH END-IF."
             TO WS-LINE-BUF.
           PERFORM WRITE-LINE.
           STRING "           MOVE GR-KEY(WS-CNT) TO REC-"
                  FUNCTION TRIM(WT-NAME(WS-KEY-IDX)) "."
              DELIMITED BY SIZE INTO WS-LINE-BUF
           END-STRING.
           PERFORM WRITE-LINE.
           STRING "           START DATA-FILE KEY IS > REC-"
                  FUNCTION TRIM(WT-NAME(WS-KEY-IDX))
              DELIMITED BY SIZE INTO WS-LINE-BUF
           END-STRING.
           PERFORM WRITE-LINE.
           MOVE "              INVALID KEY EXIT PARAGRAPH"
             TO WS-LINE-BUF.
           PERFORM WRITE-LINE.
           MOVE "           END-START." TO WS-LINE-BUF.
           PERFORM WRITE-LINE.
           MOVE "           PERFORM CLEAR-GRID." TO WS-LINE-BUF.
           PERFORM WRITE-LINE.
           MOVE "           MOVE 0 TO WS-CNT." TO WS-LINE-BUF.
           PERFORM WRITE-LINE.
           MOVE "           MOVE 1 TO WS-SEL." TO WS-LINE-BUF.
           PERFORM WRITE-LINE.
           STRING "           MOVE " WS-Q "N" WS-Q " TO WS-EOF."
              DELIMITED BY SIZE INTO WS-LINE-BUF
           END-STRING.
           PERFORM WRITE-LINE.
           MOVE "           PERFORM READ-BATCH." TO WS-LINE-BUF.
           PERFORM WRITE-LINE.

           MOVE "       LOAD-PREV-PAGE." TO WS-LINE-BUF.
           PERFORM WRITE-LINE.
           MOVE "           IF WS-CNT = 0 EXIT PARAGRAPH END-IF."
             TO WS-LINE-BUF.
           PERFORM WRITE-LINE.
           STRING "           MOVE GR-KEY(1) TO REC-"
                  FUNCTION TRIM(WT-NAME(WS-KEY-IDX)) "."
              DELIMITED BY SIZE INTO WS-LINE-BUF
           END-STRING.
           PERFORM WRITE-LINE.
           STRING "           START DATA-FILE KEY IS < REC-"
                  FUNCTION TRIM(WT-NAME(WS-KEY-IDX))
              DELIMITED BY SIZE INTO WS-LINE-BUF
           END-STRING.
           PERFORM WRITE-LINE.
           MOVE "              INVALID KEY EXIT PARAGRAPH"
             TO WS-LINE-BUF.
           PERFORM WRITE-LINE.
           MOVE "           END-START." TO WS-LINE-BUF.
           PERFORM WRITE-LINE.
           STRING "           MOVE " WS-Q "N" WS-Q " TO WS-EOF."
              DELIMITED BY SIZE INTO WS-LINE-BUF
           END-STRING.
           PERFORM WRITE-LINE.
           STRING "           PERFORM VARYING WS-IDX FROM 1 BY 1 "
                  "UNTIL WS-IDX > 12 OR WS-EOF = " WS-Q "Y" WS-Q
              DELIMITED BY SIZE INTO WS-LINE-BUF
           END-STRING.
           PERFORM WRITE-LINE.
           MOVE "              READ DATA-FILE PREVIOUS RECORD"
             TO WS-LINE-BUF.
           PERFORM WRITE-LINE.
           STRING "                 AT END MOVE " WS-Q "Y" WS-Q
                  " TO WS-EOF"
              DELIMITED BY SIZE INTO WS-LINE-BUF
           END-STRING.
           PERFORM WRITE-LINE.
           MOVE "              END-READ" TO WS-LINE-BUF.
           PERFORM WRITE-LINE.
           MOVE "           END-PERFORM." TO WS-LINE-BUF.
           PERFORM WRITE-LINE.
           MOVE "           PERFORM CLEAR-GRID." TO WS-LINE-BUF.
           PERFORM WRITE-LINE.
           MOVE "           MOVE 0 TO WS-CNT." TO WS-LINE-BUF.
           PERFORM WRITE-LINE.
           MOVE "           MOVE 1 TO WS-SEL." TO WS-LINE-BUF.
           PERFORM WRITE-LINE.
           STRING "           MOVE " WS-Q "N" WS-Q " TO WS-EOF."
              DELIMITED BY SIZE INTO WS-LINE-BUF
           END-STRING.
           PERFORM WRITE-LINE.
           MOVE "           PERFORM READ-BATCH." TO WS-LINE-BUF.
           PERFORM WRITE-LINE.

           MOVE "       READ-BATCH." TO WS-LINE-BUF.
           PERFORM WRITE-LINE.
           STRING "           PERFORM UNTIL WS-EOF = " WS-Q "Y" WS-Q
                  " OR WS-CNT = 12"
              DELIMITED BY SIZE INTO WS-LINE-BUF
           END-STRING.
           PERFORM WRITE-LINE.
           MOVE "              READ DATA-FILE NEXT RECORD"
             TO WS-LINE-BUF.
           PERFORM WRITE-LINE.
           STRING "                 AT END MOVE " WS-Q "Y" WS-Q
                  " TO WS-EOF"
              DELIMITED BY SIZE INTO WS-LINE-BUF
           END-STRING.
           PERFORM WRITE-LINE.
           MOVE "                 NOT AT END" TO WS-LINE-BUF.
           PERFORM WRITE-LINE.
           MOVE "                    ADD 1 TO WS-CNT" TO WS-LINE-BUF.
           PERFORM WRITE-LINE.
           STRING "                    MOVE REC-"
                  FUNCTION TRIM(WT-NAME(WS-KEY-IDX))
                  " TO GR-KEY(WS-CNT)"
              DELIMITED BY SIZE INTO WS-LINE-BUF
           END-STRING.
           PERFORM WRITE-LINE.
           PERFORM VARYING WS-IDX FROM 1 BY 1 UNTIL WS-IDX > WS-FLD-CNT
              IF WT-TYPE(WS-IDX) = "X" AND WT-LEN(WS-IDX) > 35
                 STRING "                    MOVE REC-"
                        FUNCTION TRIM(WT-NAME(WS-IDX))
                        "(1:35) TO GR-C-"
                        FUNCTION TRIM(WT-NAME(WS-IDX))
                        "(WS-CNT)"
                    DELIMITED BY SIZE INTO WS-LINE-BUF
                 END-STRING
              ELSE
                 STRING "                    MOVE REC-"
                        FUNCTION TRIM(WT-NAME(WS-IDX))
                        " TO GR-C-" FUNCTION TRIM(WT-NAME(WS-IDX))
                        "(WS-CNT)"
                    DELIMITED BY SIZE INTO WS-LINE-BUF
                 END-STRING
              END-IF
              PERFORM WRITE-LINE
           END-PERFORM.
           MOVE "              END-READ" TO WS-LINE-BUF.
           PERFORM WRITE-LINE.
           MOVE "           END-PERFORM." TO WS-LINE-BUF.
           PERFORM WRITE-LINE.

           MOVE "       DO-ADD." TO WS-LINE-BUF.
           PERFORM WRITE-LINE.
           MOVE "           INITIALIZE WS-SCR-REC." TO WS-LINE-BUF.
           PERFORM WRITE-LINE.
           STRING "           MOVE " WS-Q "Nieuw record invoeren"
                  WS-Q " TO WS-MSG."
              DELIMITED BY SIZE INTO WS-LINE-BUF
           END-STRING.
           PERFORM WRITE-LINE.
           MOVE "           DISPLAY SCR-EDIT." TO WS-LINE-BUF.
           PERFORM WRITE-LINE.
           MOVE "           ACCEPT SCR-EDIT." TO WS-LINE-BUF.
           PERFORM WRITE-LINE.
           
           MOVE "           IF WS-CRT-STATUS NOT = 2005" TO WS-LINE-BUF.
           PERFORM WRITE-LINE.
           
           IF WT-TYPE(WS-KEY-IDX) = "9"
              STRING "              IF SCR-"
                     FUNCTION TRIM(WT-NAME(WS-KEY-IDX)) " = 0"
                 DELIMITED BY SIZE INTO WS-LINE-BUF
              END-STRING
           ELSE
              STRING "              IF SCR-"
                     FUNCTION TRIM(WT-NAME(WS-KEY-IDX)) " = SPACES"
                 DELIMITED BY SIZE INTO WS-LINE-BUF
              END-STRING
           END-IF.
           PERFORM WRITE-LINE.
           STRING "                 MOVE " WS-Q
                  "Fout: Sleutelveld mag niet leeg zijn!" WS-Q
                  " TO WS-MSG"
              DELIMITED BY SIZE INTO WS-LINE-BUF
           END-STRING.
           PERFORM WRITE-LINE.
           MOVE "                 EXIT PARAGRAPH" TO WS-LINE-BUF.
           PERFORM WRITE-LINE.
           MOVE "              END-IF" TO WS-LINE-BUF.
           PERFORM WRITE-LINE.
           
           
           IF WS-HAS-REF = 1
              MOVE "              PERFORM CHECK-REFS" TO WS-LINE-BUF
              PERFORM WRITE-LINE
              MOVE "              IF WS-REF-ERR = 1 EXIT PARAGRAPH END-IF"
                 TO WS-LINE-BUF
              PERFORM WRITE-LINE
           END-IF.

           MOVE "              MOVE WS-SCR-REC TO DATA-REC"
             TO WS-LINE-BUF.
           PERFORM WRITE-LINE.
           MOVE "              WRITE DATA-REC"
             TO WS-LINE-BUF.
           PERFORM WRITE-LINE.
           MOVE "                 INVALID KEY"
             TO WS-LINE-BUF.
           PERFORM WRITE-LINE.
           STRING "                    MOVE " WS-Q
                  "Sleutel bestaat al!" WS-Q " TO WS-MSG"
              DELIMITED BY SIZE INTO WS-LINE-BUF
           END-STRING.
           PERFORM WRITE-LINE.
           MOVE "                 NOT INVALID KEY"
             TO WS-LINE-BUF.
           PERFORM WRITE-LINE.
           STRING "                    MOVE " WS-Q
                  "Record toegevoegd." WS-Q " TO WS-MSG"
              DELIMITED BY SIZE INTO WS-LINE-BUF
           END-STRING.
           PERFORM WRITE-LINE.
           MOVE "              END-WRITE" TO WS-LINE-BUF.
           PERFORM WRITE-LINE.
           MOVE "              PERFORM LOAD-PAGE" TO WS-LINE-BUF.
           PERFORM WRITE-LINE.
           MOVE "           ELSE" TO WS-LINE-BUF.
           PERFORM WRITE-LINE.
           STRING "              MOVE " WS-Q "Invoer geannuleerd."
                  WS-Q " TO WS-MSG"
              DELIMITED BY SIZE INTO WS-LINE-BUF
           END-STRING.
           PERFORM WRITE-LINE.
           MOVE "              MOVE 0 TO WS-CRT-STATUS"
             TO WS-LINE-BUF.
           PERFORM WRITE-LINE.
           MOVE "           END-IF." TO WS-LINE-BUF.
           PERFORM WRITE-LINE.

           MOVE "       DO-EDIT." TO WS-LINE-BUF.
           PERFORM WRITE-LINE.
           MOVE "           IF WS-CNT = 0 EXIT PARAGRAPH END-IF."
             TO WS-LINE-BUF.
           PERFORM WRITE-LINE.
           STRING "           MOVE GR-KEY(WS-SEL) TO REC-"
                  FUNCTION TRIM(WT-NAME(WS-KEY-IDX)) "."
              DELIMITED BY SIZE INTO WS-LINE-BUF
           END-STRING.
           PERFORM WRITE-LINE.
           MOVE "           READ DATA-FILE" TO WS-LINE-BUF.
           PERFORM WRITE-LINE.
           MOVE "              INVALID KEY EXIT PARAGRAPH"
             TO WS-LINE-BUF.
           PERFORM WRITE-LINE.
           MOVE "           END-READ." TO WS-LINE-BUF.
           PERFORM WRITE-LINE.
           MOVE "           MOVE DATA-REC TO WS-SCR-REC." TO WS-LINE-BUF.
           PERFORM WRITE-LINE.
           STRING "           MOVE " WS-Q
                  "Wijzig velden en druk ENTER" WS-Q " TO WS-MSG."
              DELIMITED BY SIZE INTO WS-LINE-BUF
           END-STRING.
           PERFORM WRITE-LINE.
           MOVE "           DISPLAY SCR-EDIT." TO WS-LINE-BUF.
           PERFORM WRITE-LINE.
           MOVE "           ACCEPT SCR-EDIT." TO WS-LINE-BUF.
           PERFORM WRITE-LINE.
           
           MOVE "           IF WS-CRT-STATUS NOT = 2005" TO WS-LINE-BUF.
           PERFORM WRITE-LINE.
           
           IF WT-TYPE(WS-KEY-IDX) = "9"
              STRING "              IF SCR-"
                     FUNCTION TRIM(WT-NAME(WS-KEY-IDX)) " = 0"
                 DELIMITED BY SIZE INTO WS-LINE-BUF
              END-STRING
           ELSE
              STRING "              IF SCR-"
                     FUNCTION TRIM(WT-NAME(WS-KEY-IDX)) " = SPACES"
                 DELIMITED BY SIZE INTO WS-LINE-BUF
              END-STRING
           END-IF.
           PERFORM WRITE-LINE.
           STRING "                 MOVE " WS-Q
                  "Fout: Sleutelveld mag niet leeg zijn!" WS-Q
                  " TO WS-MSG"
              DELIMITED BY SIZE INTO WS-LINE-BUF
           END-STRING.
           PERFORM WRITE-LINE.
           MOVE "                 EXIT PARAGRAPH" TO WS-LINE-BUF.
           PERFORM WRITE-LINE.
           MOVE "              END-IF" TO WS-LINE-BUF.
           PERFORM WRITE-LINE.
           
           
           IF WS-HAS-REF = 1
              MOVE "              PERFORM CHECK-REFS" TO WS-LINE-BUF
              PERFORM WRITE-LINE
              MOVE "              IF WS-REF-ERR = 1 EXIT PARAGRAPH END-IF"
                 TO WS-LINE-BUF
              PERFORM WRITE-LINE
           END-IF.

           MOVE "              MOVE WS-SCR-REC TO DATA-REC"
             TO WS-LINE-BUF.
           PERFORM WRITE-LINE.
           MOVE "              REWRITE DATA-REC" TO WS-LINE-BUF.
           PERFORM WRITE-LINE.
           MOVE "                 INVALID KEY"
             TO WS-LINE-BUF.
           PERFORM WRITE-LINE.
           STRING "                    MOVE " WS-Q
                  "Fout bij opslaan!" WS-Q " TO WS-MSG"
              DELIMITED BY SIZE INTO WS-LINE-BUF
           END-STRING.
           PERFORM WRITE-LINE.
           MOVE "                 NOT INVALID KEY"
             TO WS-LINE-BUF.
           PERFORM WRITE-LINE.
           STRING "                    MOVE " WS-Q
                  "Record bijgewerkt." WS-Q " TO WS-MSG"
              DELIMITED BY SIZE INTO WS-LINE-BUF
           END-STRING.
           PERFORM WRITE-LINE.
           MOVE "              END-REWRITE" TO WS-LINE-BUF.
           PERFORM WRITE-LINE.
           MOVE "              PERFORM LOAD-PAGE" TO WS-LINE-BUF.
           PERFORM WRITE-LINE.
           MOVE "           ELSE" TO WS-LINE-BUF.
           PERFORM WRITE-LINE.
           STRING "              MOVE " WS-Q "Wijzigen geannuleerd."
                  WS-Q " TO WS-MSG"
              DELIMITED BY SIZE INTO WS-LINE-BUF
           END-STRING.
           PERFORM WRITE-LINE.
           MOVE "              MOVE 0 TO WS-CRT-STATUS"
             TO WS-LINE-BUF.
           PERFORM WRITE-LINE.
           MOVE "           END-IF." TO WS-LINE-BUF.
           PERFORM WRITE-LINE.

           MOVE "       DO-DELETE." TO WS-LINE-BUF.
           PERFORM WRITE-LINE.
           MOVE "           IF WS-CNT = 0 EXIT PARAGRAPH END-IF."
             TO WS-LINE-BUF.
           PERFORM WRITE-LINE.
           MOVE "           MOVE SPACE TO WS-CONF." TO WS-LINE-BUF.
           PERFORM WRITE-LINE.
           MOVE "           DISPLAY SCR-CONFIRM." TO WS-LINE-BUF.
           PERFORM WRITE-LINE.
           MOVE "           ACCEPT SCR-CONFIRM." TO WS-LINE-BUF.
           PERFORM WRITE-LINE.
           STRING "           IF WS-CONF = " WS-Q "J" WS-Q
                  " OR WS-CONF = " WS-Q "j" WS-Q
              DELIMITED BY SIZE INTO WS-LINE-BUF
           END-STRING.
           PERFORM WRITE-LINE.
           STRING "              MOVE GR-KEY(WS-SEL) TO REC-"
                  FUNCTION TRIM(WT-NAME(WS-KEY-IDX))
              DELIMITED BY SIZE INTO WS-LINE-BUF
           END-STRING.
           PERFORM WRITE-LINE.
           MOVE "              DELETE DATA-FILE" TO WS-LINE-BUF.
           PERFORM WRITE-LINE.
           MOVE "                 INVALID KEY"
             TO WS-LINE-BUF.
           PERFORM WRITE-LINE.
           STRING "                    MOVE " WS-Q
                  "Verwijderen mislukt!" WS-Q " TO WS-MSG"
              DELIMITED BY SIZE INTO WS-LINE-BUF
           END-STRING.
           PERFORM WRITE-LINE.
           MOVE "                 NOT INVALID KEY"
             TO WS-LINE-BUF.
           PERFORM WRITE-LINE.
           STRING "                    MOVE " WS-Q
                  "Record verwijderd." WS-Q " TO WS-MSG"
              DELIMITED BY SIZE INTO WS-LINE-BUF
           END-STRING.
           PERFORM WRITE-LINE.
           MOVE "              END-DELETE" TO WS-LINE-BUF.
           PERFORM WRITE-LINE.
           MOVE "              PERFORM LOAD-PAGE" TO WS-LINE-BUF.
           PERFORM WRITE-LINE.
           MOVE "           ELSE" TO WS-LINE-BUF.
           PERFORM WRITE-LINE.
           STRING "              MOVE " WS-Q "Verwijderen geannuleerd."
                  WS-Q " TO WS-MSG"
              DELIMITED BY SIZE INTO WS-LINE-BUF
           END-STRING.
           PERFORM WRITE-LINE.
           MOVE "           END-IF." TO WS-LINE-BUF.
           PERFORM WRITE-LINE.
           MOVE "           MOVE 0 TO WS-CRT-STATUS." TO WS-LINE-BUF.
           PERFORM WRITE-LINE.

           IF WS-HAS-REF = 1
              MOVE "       CHECK-REFS." TO WS-LINE-BUF
              PERFORM WRITE-LINE
              MOVE "           MOVE 0 TO WS-REF-ERR." TO WS-LINE-BUF
              PERFORM WRITE-LINE
              PERFORM VARYING WS-IDX FROM 1 BY 1 UNTIL WS-IDX > WS-FLD-CNT
                 IF WT-REF(WS-IDX) NOT = SPACES
                    MOVE WS-IDX TO WS-TMP-NUM
                    PERFORM FMT-2DIG
                    STRING "           OPEN INPUT REF-FILE-" WS-FMT-OUT(1:2) "."
                       DELIMITED BY SIZE INTO WS-LINE-BUF
                    END-STRING
                    PERFORM WRITE-LINE
                    STRING "           IF WS-REF-FS = " WS-Q "00" WS-Q
                       DELIMITED BY SIZE INTO WS-LINE-BUF
                    END-STRING
                    PERFORM WRITE-LINE
                    STRING "              MOVE SCR-"
                           FUNCTION TRIM(WT-NAME(WS-IDX))
                           " TO REF-KEY-" WS-FMT-OUT(1:2)
                       DELIMITED BY SIZE INTO WS-LINE-BUF
                    END-STRING
                    PERFORM WRITE-LINE
                    STRING "              READ REF-FILE-" WS-FMT-OUT(1:2)
                       DELIMITED BY SIZE INTO WS-LINE-BUF
                    END-STRING
                    PERFORM WRITE-LINE
                    MOVE "                 INVALID KEY MOVE 1 TO WS-REF-ERR"
                      TO WS-LINE-BUF
                    PERFORM WRITE-LINE
                    MOVE "              END-READ" TO WS-LINE-BUF
                    PERFORM WRITE-LINE
                    STRING "              CLOSE REF-FILE-" WS-FMT-OUT(1:2)
                       DELIMITED BY SIZE INTO WS-LINE-BUF
                    END-STRING
                    PERFORM WRITE-LINE
                    MOVE "           ELSE" TO WS-LINE-BUF
                    PERFORM WRITE-LINE
                    MOVE "              MOVE 1 TO WS-REF-ERR" TO WS-LINE-BUF
                    PERFORM WRITE-LINE
                    MOVE "           END-IF." TO WS-LINE-BUF
                    PERFORM WRITE-LINE
                    MOVE "           IF WS-REF-ERR = 1" TO WS-LINE-BUF
                    PERFORM WRITE-LINE
                    STRING "              MOVE " WS-Q
                           "Fout: Verwijzing in "
                           FUNCTION TRIM(WT-REF(WS-IDX))
                           " niet gevonden!" WS-Q " TO WS-MSG"
                       DELIMITED BY SIZE INTO WS-LINE-BUF
                    END-STRING
                    PERFORM WRITE-LINE
                    MOVE "              EXIT PARAGRAPH" TO WS-LINE-BUF
                    PERFORM WRITE-LINE
                    MOVE "           END-IF." TO WS-LINE-BUF
                    PERFORM WRITE-LINE
                 END-IF
              END-PERFORM
           END-IF.
       
           IF WS-CHILD-CNT > 0
              MOVE "       DO-SHOW-CHILDREN." TO WS-LINE-BUF
              PERFORM WRITE-LINE
              MOVE "           IF WS-CNT = 0 EXIT PARAGRAPH END-IF." TO WS-LINE-BUF
              PERFORM WRITE-LINE
              MOVE "           MOVE GR-KEY(WS-SEL) TO WS-CH-HDR-KEY."
                TO WS-LINE-BUF
              PERFORM WRITE-LINE
              PERFORM VARYING WS-IDX FROM 1 BY 1 UNTIL WS-IDX > WS-CHILD-CNT
                 STRING "           INITIALIZE CH-C-"
                        FUNCTION TRIM(WC-NAME(WS-IDX)) "."
                    DELIMITED BY SIZE INTO WS-LINE-BUF
                 END-STRING
                 PERFORM WRITE-LINE
              END-PERFORM
              MOVE "           MOVE 0 TO WS-CH-CNT." TO WS-LINE-BUF
              PERFORM WRITE-LINE
              STRING "           MOVE " WS-Q "N" WS-Q " TO WS-EOF."
                 DELIMITED BY SIZE INTO WS-LINE-BUF
              END-STRING
              PERFORM WRITE-LINE
              MOVE "           OPEN INPUT CHILD-FILE." TO WS-LINE-BUF
              PERFORM WRITE-LINE
              STRING "           IF WS-CH-FS = " WS-Q "00" WS-Q
                 DELIMITED BY SIZE INTO WS-LINE-BUF
              END-STRING
              PERFORM WRITE-LINE
              STRING "              MOVE GR-KEY(WS-SEL) TO CH-"
                     FUNCTION TRIM(WS-CHILD-FK-NAME)
                 DELIMITED BY SIZE INTO WS-LINE-BUF
              END-STRING
              PERFORM WRITE-LINE
              STRING "              START CHILD-FILE KEY IS = CH-"
                     FUNCTION TRIM(WS-CHILD-FK-NAME)
                 DELIMITED BY SIZE INTO WS-LINE-BUF
              END-STRING
              PERFORM WRITE-LINE
              STRING "                 INVALID KEY MOVE " WS-Q "Y" WS-Q " TO WS-EOF"
                 DELIMITED BY SIZE INTO WS-LINE-BUF
              END-STRING
              PERFORM WRITE-LINE
              MOVE "              END-START" TO WS-LINE-BUF
              PERFORM WRITE-LINE
              STRING "              PERFORM UNTIL WS-EOF = " WS-Q "Y" WS-Q
                     " OR WS-CH-CNT = 12"
                 DELIMITED BY SIZE INTO WS-LINE-BUF
              END-STRING
              PERFORM WRITE-LINE
              MOVE "                 READ CHILD-FILE NEXT RECORD" TO WS-LINE-BUF
              PERFORM WRITE-LINE
              STRING "                    AT END MOVE " WS-Q "Y" WS-Q " TO WS-EOF"
                 DELIMITED BY SIZE INTO WS-LINE-BUF
              END-STRING
              PERFORM WRITE-LINE
              MOVE "                    NOT AT END" TO WS-LINE-BUF
              PERFORM WRITE-LINE
              STRING "                       IF CH-"
                     FUNCTION TRIM(WS-CHILD-FK-NAME)
                     " = GR-KEY(WS-SEL)"
                 DELIMITED BY SIZE INTO WS-LINE-BUF
              END-STRING
              PERFORM WRITE-LINE
              MOVE "                          ADD 1 TO WS-CH-CNT" TO WS-LINE-BUF
              PERFORM WRITE-LINE
              PERFORM VARYING WS-IDX FROM 1 BY 1 UNTIL WS-IDX > WS-CHILD-CNT
                 STRING "                          MOVE CH-"
                        FUNCTION TRIM(WC-NAME(WS-IDX))
                        " TO CH-C-" FUNCTION TRIM(WC-NAME(WS-IDX))
                        "(WS-CH-CNT)"
                    DELIMITED BY SIZE INTO WS-LINE-BUF
                 END-STRING
                 PERFORM WRITE-LINE
              END-PERFORM
              MOVE "                       ELSE" TO WS-LINE-BUF
              PERFORM WRITE-LINE
              STRING "                          MOVE " WS-Q "Y" WS-Q " TO WS-EOF"
                 DELIMITED BY SIZE INTO WS-LINE-BUF
              END-STRING
              PERFORM WRITE-LINE
              MOVE "                       END-IF" TO WS-LINE-BUF
              PERFORM WRITE-LINE
              MOVE "                 END-READ" TO WS-LINE-BUF
              PERFORM WRITE-LINE
              MOVE "              END-PERFORM" TO WS-LINE-BUF
              PERFORM WRITE-LINE
              MOVE "              CLOSE CHILD-FILE" TO WS-LINE-BUF
              PERFORM WRITE-LINE
              MOVE "           END-IF." TO WS-LINE-BUF
              PERFORM WRITE-LINE
              STRING "           MOVE " WS-Q "Overzicht gekoppelde records" WS-Q
                     " TO WS-MSG."
                 DELIMITED BY SIZE INTO WS-LINE-BUF
              END-STRING
              
              MOVE "           DISPLAY SCR-CHILD." TO WS-LINE-BUF
              PERFORM WRITE-LINE
              MOVE "           ACCEPT SCR-CHILD." TO WS-LINE-BUF
              PERFORM WRITE-LINE
              MOVE "           IF WS-CRT-STATUS = 1002" TO WS-LINE-BUF
              PERFORM WRITE-LINE
              MOVE "              PERFORM DO-ADD-CHILD" TO WS-LINE-BUF
              PERFORM WRITE-LINE
              MOVE "              PERFORM DO-SHOW-CHILDREN" TO WS-LINE-BUF
              PERFORM WRITE-LINE
              MOVE "           END-IF." TO WS-LINE-BUF
              PERFORM WRITE-LINE
              MOVE "           MOVE 0 TO WS-CRT-STATUS." TO WS-LINE-BUF
              PERFORM WRITE-LINE
              MOVE "           MOVE SPACES TO WS-MSG." TO WS-LINE-BUF
              PERFORM WRITE-LINE
         
              MOVE "       DO-ADD-CHILD." TO WS-LINE-BUF
              PERFORM WRITE-LINE
              MOVE "           INITIALIZE WS-CH-SCR-REC." TO WS-LINE-BUF
              PERFORM WRITE-LINE
              STRING "           MOVE WS-CH-HDR-KEY TO CH-SCR-"
                     FUNCTION TRIM(WS-CHILD-FK-NAME) "."
                 DELIMITED BY SIZE INTO WS-LINE-BUF
              END-STRING
              PERFORM WRITE-LINE
              STRING "           MOVE " WS-Q "Nieuw gekoppeld record invoeren"
                     WS-Q " TO WS-MSG."
                 DELIMITED BY SIZE INTO WS-LINE-BUF
              END-STRING
              PERFORM WRITE-LINE
              MOVE "           DISPLAY SCR-CH-EDIT." TO WS-LINE-BUF
              PERFORM WRITE-LINE
              MOVE "           ACCEPT SCR-CH-EDIT." TO WS-LINE-BUF
              PERFORM WRITE-LINE
              MOVE "           IF WS-CRT-STATUS NOT = 2005" TO WS-LINE-BUF
              PERFORM WRITE-LINE
              
              IF WC-TYPE(WS-CHILD-KEY-IDX) = "9"
                 STRING "              IF CH-SCR-"
                        FUNCTION TRIM(WC-NAME(WS-CHILD-KEY-IDX)) " = 0"
                    DELIMITED BY SIZE INTO WS-LINE-BUF
                 END-STRING
              ELSE
                 STRING "              IF CH-SCR-"
                        FUNCTION TRIM(WC-NAME(WS-CHILD-KEY-IDX)) " = SPACES"
                    DELIMITED BY SIZE INTO WS-LINE-BUF
                 END-STRING
              END-IF
              PERFORM WRITE-LINE
              STRING "                 MOVE " WS-Q
                     "Fout: Sleutelveld mag niet leeg zijn!" WS-Q
                     " TO WS-MSG"
                 DELIMITED BY SIZE INTO WS-LINE-BUF
              END-STRING
              PERFORM WRITE-LINE
              MOVE "                 EXIT PARAGRAPH" TO WS-LINE-BUF
              PERFORM WRITE-LINE
              MOVE "              END-IF" TO WS-LINE-BUF
              PERFORM WRITE-LINE
              
              MOVE "              OPEN I-O CHILD-FILE" TO WS-LINE-BUF
              PERFORM WRITE-LINE
              STRING "              IF WS-CH-FS = " WS-Q "35" WS-Q
                 DELIMITED BY SIZE INTO WS-LINE-BUF
              END-STRING
              PERFORM WRITE-LINE
              MOVE "                 OPEN OUTPUT CHILD-FILE" TO WS-LINE-BUF
              PERFORM WRITE-LINE
              MOVE "                 CLOSE CHILD-FILE" TO WS-LINE-BUF
              PERFORM WRITE-LINE
              MOVE "                 OPEN I-O CHILD-FILE" TO WS-LINE-BUF
              PERFORM WRITE-LINE
              MOVE "              END-IF" TO WS-LINE-BUF
              PERFORM WRITE-LINE
              MOVE "              MOVE WS-CH-SCR-REC TO CHILD-REC" TO WS-LINE-BUF
              PERFORM WRITE-LINE
              MOVE "              WRITE CHILD-REC" TO WS-LINE-BUF
              PERFORM WRITE-LINE
              MOVE "                 INVALID KEY" TO WS-LINE-BUF
              PERFORM WRITE-LINE
              STRING "                    MOVE " WS-Q
                     "Sleutel bestaat al!" WS-Q " TO WS-MSG"
                 DELIMITED BY SIZE INTO WS-LINE-BUF
              END-STRING
              PERFORM WRITE-LINE
              MOVE "                 NOT INVALID KEY" TO WS-LINE-BUF
              PERFORM WRITE-LINE
              STRING "                    MOVE " WS-Q
                     "Gekoppeld record toegevoegd." WS-Q " TO WS-MSG"
                 DELIMITED BY SIZE INTO WS-LINE-BUF
              END-STRING
              PERFORM WRITE-LINE
              MOVE "              END-WRITE" TO WS-LINE-BUF
              PERFORM WRITE-LINE
              MOVE "              CLOSE CHILD-FILE" TO WS-LINE-BUF
              PERFORM WRITE-LINE
              MOVE "           END-IF." TO WS-LINE-BUF
              PERFORM WRITE-LINE
           END-IF.
     
