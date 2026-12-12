       IDENTIFICATION DIVISION.
       PROGRAM-ID. KLANT-CRUD.
       ENVIRONMENT DIVISION.
       INPUT-OUTPUT SECTION.
       FILE-CONTROL.
           SELECT DATA-FILE ASSIGN TO "KLANT.DAT"
               ORGANIZATION IS INDEXED
               ACCESS MODE IS DYNAMIC
               RECORD KEY IS REC-KLT-ID
               FILE STATUS IS WS-FS.
           SELECT CHILD-FILE ASSIGN TO "ORDERS.DAT"
               ORGANIZATION IS INDEXED
               ACCESS MODE IS DYNAMIC
               RECORD KEY IS CH-ORD-ID
               ALTERNATE RECORD KEY IS CH-ORD-KLANT-ID
                  WITH DUPLICATES
               FILE STATUS IS WS-CH-FS.
       DATA DIVISION.
       FILE SECTION.
       FD  DATA-FILE.
       01  DATA-REC.
           05 REC-KLT-ID PIC X(005).
           05 REC-KLT-NAAM PIC X(025).
       FD  CHILD-FILE.
       01  CHILD-REC.
           05 CH-ORD-ID PIC X(006).
           05 CH-ORD-KLANT-ID PIC X(005).
           05 CH-ORD-OMSCHR PIC X(020).
           05 CH-ORD-BEDRAG PIC 9(005)V9(02).
       WORKING-STORAGE SECTION.
       01  WS-FS             PIC XX VALUE SPACES.

       01  WS-MSG            PIC X(76) VALUE SPACES.
       01  WS-CONF           PIC X VALUE SPACE.
       01  WS-EOF            PIC X VALUE "N".
       01  WS-IDX            PIC 9(02) VALUE 0.
       01  WS-SEL            PIC 9(02) VALUE 1.
       01  WS-CNT            PIC 9(02) VALUE 0.
       01  WS-SCR-REC.
           05 SCR-KLT-ID PIC X(005).
           05 SCR-KLT-NAAM PIC X(025).
       01  GR-KEY            PIC X(005) OCCURS 12 TIMES.
       01  GR-SEL            PIC 9(01) OCCURS 12 TIMES.
       01  GR-C-KLT-ID PIC X(010) OCCURS 12 TIMES.
       01  GR-C-KLT-NAAM PIC X(025) OCCURS 12 TIMES.
       01  WS-CH-FS          PIC XX VALUE SPACES.
       01  WS-CH-CNT         PIC 9(02) VALUE 0.
       01  WS-CH-KEY         PIC X(01) VALUE SPACE.
       01  WS-CH-HDR-KEY     PIC X(005).
       01  WS-CH-SCR-REC.
           05 CH-SCR-ORD-ID PIC X(006).
           05 CH-SCR-ORD-KLANT-ID PIC X(005).
           05 CH-SCR-ORD-OMSCHR PIC X(020).
           05 CH-SCR-ORD-BEDRAG PIC 9(005)V9(02).
       01  CH-C-ORD-ID PIC X(006) OCCURS 12 TIMES.
       01  CH-C-ORD-KLANT-ID PIC X(005) OCCURS 12 TIMES.
       01  CH-C-ORD-OMSCHR PIC X(020) OCCURS 12 TIMES.
       01  CH-C-ORD-BEDRAG PIC Z(005).9(02) OCCURS 12 TIMES.
       SCREEN SECTION.
       01  SCR-LIST.
           05 BLANK SCREEN.
           05 LINE 01 COLUMN 01 VALUE " CRUD BEHEER: KLANT "
              REVERSE-VIDEO.
           05 LINE 03 COLUMN 02 VALUE "KLT-ID" HIGHLIGHT.
           05 LINE 05 COLUMN 02 PIC X(010) FROM GR-C-KLT-ID
              OCCURS 12 REVERSE-VIDEO USING GR-SEL.
           05 LINE 03 COLUMN 14 VALUE "KLT-NAAM" HIGHLIGHT.
           05 LINE 05 COLUMN 14 PIC X(025) FROM GR-C-KLT-NAAM
              OCCURS 12 REVERSE-VIDEO USING GR-SEL.
           05 LINE 21 COLUMN 02 VALUE
              "F2=Nieuw  F3=Wijzig  F4=Wis  F5=Details  ESC=Stop".
           05 LINE 23 COLUMN 02 PIC X(76) FROM WS-MSG
              HIGHLIGHT.
           05 LINE 23 COLUMN 78 PIC X USING WS-CONF.
       01  SCR-EDIT.
           05 BLANK SCREEN.
           05 LINE 01 COLUMN 01 VALUE " MUTATIE SCHERM: KLANT "
              REVERSE-VIDEO.
           05 LINE 04 COLUMN 02 VALUE "KLT-ID : ".
           05 LINE 04 COLUMN 20 PIC X(005) USING SCR-KLT-ID
              BACKGROUND-COLOR 7 FOREGROUND-COLOR 0.
           05 LINE 05 COLUMN 02 VALUE "KLT-NAAM : ".
           05 LINE 05 COLUMN 20 PIC X(025) USING SCR-KLT-NAAM
              BACKGROUND-COLOR 7 FOREGROUND-COLOR 0.
           05 LINE 21 COLUMN 02 VALUE
              "ENTER=Opslaan   ESC=Annuleren".
           05 LINE 23 COLUMN 02 PIC X(76) FROM WS-MSG
              HIGHLIGHT.
       01  SCR-CONFIRM.
           05 LINE 23 COLUMN 02 BLANK LINE.
           05 LINE 23 COLUMN 02 VALUE
              "Record verwijderen? (J/N): "
              HIGHLIGHT.
           05 LINE 23 COLUMN 30 PIC X USING WS-CONF
              BACKGROUND-COLOR 7 FOREGROUND-COLOR 0.
       01  SCR-CHILD.
           05 BLANK SCREEN.
           05 LINE 01 COLUMN 01 VALUE " DETAILS (ORDERS) VOOR: "
              REVERSE-VIDEO.
           05 LINE 01 COLUMN 32 PIC X(005) FROM WS-CH-HDR-KEY REVERSE-VIDEO.
           05 LINE 03 COLUMN 02 VALUE "ORD-ID" HIGHLIGHT.
           05 LINE 05 COLUMN 02 PIC X(006) FROM CH-C-ORD-ID OCCURS 12.
           05 LINE 03 COLUMN 14 VALUE "ORD-KLANT-ID" HIGHLIGHT.
           05 LINE 05 COLUMN 14 PIC X(005) FROM CH-C-ORD-KLANT-ID OCCURS 12.
           05 LINE 03 COLUMN 26 VALUE "ORD-OMSCHR" HIGHLIGHT.
           05 LINE 05 COLUMN 26 PIC X(020) FROM CH-C-ORD-OMSCHR OCCURS 12.
           05 LINE 03 COLUMN 48 VALUE "ORD-BEDRAG" HIGHLIGHT.
           05 LINE 05 COLUMN 48 PIC Z(005).9(02) FROM CH-C-ORD-BEDRAG
              OCCURS 12 BLANK WHEN ZERO.
           05 LINE 21 COLUMN 02 VALUE
              "F2=Nieuw  ENTER/ESC=Terug".
           05 LINE 23 COLUMN 02 PIC X(76) FROM WS-MSG HIGHLIGHT.
           05 LINE 23 COLUMN 78 PIC X USING WS-CH-KEY.
       01  SCR-CH-EDIT.
           05 BLANK SCREEN.
           05 LINE 01 COLUMN 01 VALUE " NIEUW DETAIL RECORD: ORDERS "
              REVERSE-VIDEO.
           05 LINE 04 COLUMN 02 VALUE "ORD-ID : ".
           05 LINE 04 COLUMN 20 PIC X(006) USING CH-SCR-ORD-ID
              BACKGROUND-COLOR 7 FOREGROUND-COLOR 0.

           05 LINE 05 COLUMN 02 VALUE "ORD-KLANT-ID : ".
           05 LINE 05 COLUMN 20 PIC X(005) FROM CH-SCR-ORD-KLANT-ID
              HIGHLIGHT.

           05 LINE 06 COLUMN 02 VALUE "ORD-OMSCHR : ".
           05 LINE 06 COLUMN 20 PIC X(020) USING CH-SCR-ORD-OMSCHR
              BACKGROUND-COLOR 7 FOREGROUND-COLOR 0.

           05 LINE 07 COLUMN 02 VALUE "ORD-BEDRAG : ".
           05 LINE 07 COLUMN 20 PIC Z(005).9(02) USING CH-SCR-ORD-BEDRAG
              BLANK WHEN ZERO
              BACKGROUND-COLOR 7 FOREGROUND-COLOR 0.

           05 LINE 21 COLUMN 02 VALUE
              "ENTER=Opslaan   ESC=Annuleren".
           05 LINE 23 COLUMN 02 PIC X(76) FROM WS-MSG HIGHLIGHT.
       PROCEDURE DIVISION.
       MAIN-LOGIC.
           OPEN I-O DATA-FILE.
           IF WS-FS = "35"
              OPEN OUTPUT DATA-FILE
              CLOSE DATA-FILE
              OPEN I-O DATA-FILE
           END-IF.
           PERFORM LOAD-PAGE.
           PERFORM UNTIL WS-CRT-STATUS = 2005
              PERFORM UPDATE-SEL
              DISPLAY SCR-LIST
              ACCEPT SCR-LIST
              EVALUATE WS-CRT-STATUS
                 WHEN 1002
                    PERFORM DO-ADD
                 WHEN 1003
                    PERFORM DO-EDIT
                 WHEN 1004
                    PERFORM DO-DELETE
                 WHEN 1005
                    PERFORM DO-SHOW-CHILDREN
                 WHEN 2001
                    IF WS-SEL > 1
                       SUBTRACT 1 FROM WS-SEL
                    END-IF
                 WHEN 2002
                    IF WS-SEL < WS-CNT
                       ADD 1 TO WS-SEL
                    END-IF
                 WHEN 2003
                    PERFORM LOAD-PREV-PAGE
                 WHEN 2004
                    PERFORM LOAD-NEXT-PAGE
              END-EVALUATE
           END-PERFORM.
           CLOSE DATA-FILE.
           STOP RUN.
       UPDATE-SEL.
           PERFORM VARYING WS-IDX FROM 1 BY 1
              UNTIL WS-IDX > 12
              IF WS-IDX = WS-SEL AND WS-CNT > 0
                 MOVE 1 TO GR-SEL(WS-IDX)
              ELSE
                 MOVE 0 TO GR-SEL(WS-IDX)
              END-IF
           END-PERFORM.
       CLEAR-GRID.
           INITIALIZE GR-KEY.
           INITIALIZE GR-C-KLT-ID.
           INITIALIZE GR-C-KLT-NAAM.
       LOAD-PAGE.
           PERFORM CLEAR-GRID.
           MOVE 0 TO WS-CNT.
           MOVE 1 TO WS-SEL.
           MOVE "N" TO WS-EOF.
           MOVE LOW-VALUES TO DATA-REC.
           START DATA-FILE KEY IS >= REC-KLT-ID
              INVALID KEY MOVE "Y" TO WS-EOF
           END-START.
           PERFORM READ-BATCH.
       LOAD-NEXT-PAGE.
           IF WS-CNT = 0 EXIT PARAGRAPH END-IF.
           MOVE GR-KEY(WS-CNT) TO REC-KLT-ID.
           START DATA-FILE KEY IS > REC-KLT-ID
              INVALID KEY EXIT PARAGRAPH
           END-START.
           PERFORM CLEAR-GRID.
           MOVE 0 TO WS-CNT.
           MOVE 1 TO WS-SEL.
           MOVE "N" TO WS-EOF.
           PERFORM READ-BATCH.
       LOAD-PREV-PAGE.
           IF WS-CNT = 0 EXIT PARAGRAPH END-IF.
           MOVE GR-KEY(1) TO REC-KLT-ID.
           START DATA-FILE KEY IS < REC-KLT-ID
              INVALID KEY EXIT PARAGRAPH
           END-START.
           MOVE "N" TO WS-EOF.
           PERFORM VARYING WS-IDX FROM 1 BY 1 UNTIL WS-IDX > 12 OR WS-EOF = "Y"
              READ DATA-FILE PREVIOUS RECORD
                 AT END MOVE "Y" TO WS-EOF
              END-READ
           END-PERFORM.
           PERFORM CLEAR-GRID.
           MOVE 0 TO WS-CNT.
           MOVE 1 TO WS-SEL.
           MOVE "N" TO WS-EOF.
           PERFORM READ-BATCH.
       READ-BATCH.
           PERFORM UNTIL WS-EOF = "Y" OR WS-CNT = 12
              READ DATA-FILE NEXT RECORD
                 AT END MOVE "Y" TO WS-EOF
                 NOT AT END
                    ADD 1 TO WS-CNT
                    MOVE REC-KLT-ID TO GR-KEY(WS-CNT)
                    MOVE REC-KLT-ID TO GR-C-KLT-ID(WS-CNT)
                    MOVE REC-KLT-NAAM TO GR-C-KLT-NAAM(WS-CNT)
              END-READ
           END-PERFORM.
       DO-ADD.
           INITIALIZE WS-SCR-REC.
           MOVE "Nieuw record invoeren" TO WS-MSG.
           DISPLAY SCR-EDIT.
           ACCEPT SCR-EDIT.
           IF WS-CRT-STATUS NOT = 2005
              IF SCR-KLT-ID = SPACES
                 MOVE "Fout: Sleutelveld mag niet leeg zijn!" TO WS-MSG
                 EXIT PARAGRAPH
              END-IF
              MOVE WS-SCR-REC TO DATA-REC
              WRITE DATA-REC
                 INVALID KEY
                    MOVE "Sleutel bestaat al!" TO WS-MSG
                 NOT INVALID KEY
                    MOVE "Record toegevoegd." TO WS-MSG
              END-WRITE
              PERFORM LOAD-PAGE
           ELSE
              MOVE "Invoer geannuleerd." TO WS-MSG
              MOVE 0 TO WS-CRT-STATUS
           END-IF.
       DO-EDIT.
           IF WS-CNT = 0 EXIT PARAGRAPH END-IF.
           MOVE GR-KEY(WS-SEL) TO REC-KLT-ID.
           READ DATA-FILE
              INVALID KEY EXIT PARAGRAPH
           END-READ.
           MOVE DATA-REC TO WS-SCR-REC.
           MOVE "Wijzig velden en druk ENTER" TO WS-MSG.
           DISPLAY SCR-EDIT.
           ACCEPT SCR-EDIT.
           IF WS-CRT-STATUS NOT = 2005
              IF SCR-KLT-ID = SPACES
                 MOVE "Fout: Sleutelveld mag niet leeg zijn!" TO WS-MSG
                 EXIT PARAGRAPH
              END-IF
              MOVE WS-SCR-REC TO DATA-REC
              REWRITE DATA-REC
                 INVALID KEY
                    MOVE "Fout bij opslaan!" TO WS-MSG
                 NOT INVALID KEY
                    MOVE "Record bijgewerkt." TO WS-MSG
              END-REWRITE
              PERFORM LOAD-PAGE
           ELSE
              MOVE "Wijzigen geannuleerd." TO WS-MSG
              MOVE 0 TO WS-CRT-STATUS
           END-IF.
       DO-DELETE.
           IF WS-CNT = 0 EXIT PARAGRAPH END-IF.
           MOVE SPACE TO WS-CONF.
           DISPLAY SCR-CONFIRM.
           ACCEPT SCR-CONFIRM.
           IF WS-CONF = "J" OR WS-CONF = "j"
              MOVE GR-KEY(WS-SEL) TO REC-KLT-ID
              DELETE DATA-FILE
                 INVALID KEY
                    MOVE "Verwijderen mislukt!" TO WS-MSG
                 NOT INVALID KEY
                    MOVE "Record verwijderd." TO WS-MSG
              END-DELETE
              PERFORM LOAD-PAGE
           ELSE
              MOVE "Verwijderen geannuleerd." TO WS-MSG
           END-IF.
           MOVE 0 TO WS-CRT-STATUS.
       DO-SHOW-CHILDREN.
           IF WS-CNT = 0 EXIT PARAGRAPH END-IF.
           MOVE GR-KEY(WS-SEL) TO WS-CH-HDR-KEY.
           INITIALIZE CH-C-ORD-ID.
           INITIALIZE CH-C-ORD-KLANT-ID.
           INITIALIZE CH-C-ORD-OMSCHR.
           INITIALIZE CH-C-ORD-BEDRAG.
           MOVE 0 TO WS-CH-CNT.
           MOVE "N" TO WS-EOF.
           OPEN INPUT CHILD-FILE.
           IF WS-CH-FS = "00"
              MOVE GR-KEY(WS-SEL) TO CH-ORD-KLANT-ID
              START CHILD-FILE KEY IS = CH-ORD-KLANT-ID
                 INVALID KEY MOVE "Y" TO WS-EOF
              END-START
              PERFORM UNTIL WS-EOF = "Y" OR WS-CH-CNT = 12
                 READ CHILD-FILE NEXT RECORD
                    AT END MOVE "Y" TO WS-EOF
                    NOT AT END
                       IF CH-ORD-KLANT-ID = GR-KEY(WS-SEL)
                          ADD 1 TO WS-CH-CNT
                          MOVE CH-ORD-ID TO CH-C-ORD-ID(WS-CH-CNT)
                          MOVE CH-ORD-KLANT-ID TO CH-C-ORD-KLANT-ID(WS-CH-CNT)
                          MOVE CH-ORD-OMSCHR TO CH-C-ORD-OMSCHR(WS-CH-CNT)
                          MOVE CH-ORD-BEDRAG TO CH-C-ORD-BEDRAG(WS-CH-CNT)
                       ELSE
                          MOVE "Y" TO WS-EOF
                       END-IF
                 END-READ
              END-PERFORM
              CLOSE CHILD-FILE
           END-IF.
           DISPLAY SCR-CHILD.
           ACCEPT SCR-CHILD.
           IF WS-CRT-STATUS = 1002
              PERFORM DO-ADD-CHILD
              PERFORM DO-SHOW-CHILDREN
           END-IF.
           MOVE 0 TO WS-CRT-STATUS.
           MOVE SPACES TO WS-MSG.
       DO-ADD-CHILD.
           INITIALIZE WS-CH-SCR-REC.
           MOVE WS-CH-HDR-KEY TO CH-SCR-ORD-KLANT-ID.
           MOVE "Nieuw gekoppeld record invoeren" TO WS-MSG.
           DISPLAY SCR-CH-EDIT.
           ACCEPT SCR-CH-EDIT.
           IF WS-CRT-STATUS NOT = 2005
              IF CH-SCR-ORD-ID = SPACES
                 MOVE "Fout: Sleutelveld mag niet leeg zijn!" TO WS-MSG
                 EXIT PARAGRAPH
              END-IF
              OPEN I-O CHILD-FILE
              IF WS-CH-FS = "35"
                 OPEN OUTPUT CHILD-FILE
                 CLOSE CHILD-FILE
                 OPEN I-O CHILD-FILE
              END-IF
              MOVE WS-CH-SCR-REC TO CHILD-REC
              WRITE CHILD-REC
                 INVALID KEY
                    MOVE "Sleutel bestaat al!" TO WS-MSG
                 NOT INVALID KEY
                    MOVE "Gekoppeld record toegevoegd." TO WS-MSG
              END-WRITE
              CLOSE CHILD-FILE
           END-IF.
