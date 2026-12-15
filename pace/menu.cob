       IDENTIFICATION DIVISION.
       PROGRAM-ID. HOOFDMENU.
       ENVIRONMENT DIVISION.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       01  WS-SEL            PIC 9(02) VALUE 1.
       01  WS-IDX            PIC 9(02) VALUE 0.
       01  WS-CNT            PIC 9(02) VALUE 3.
       01  WS-MSG            PIC X(76) VALUE SPACES.
       01  WS-DUMMY          PIC X(01) VALUE SPACE.
       01  WS-FILTER-KEY     PIC X(20) VALUE SPACES.
       01  GR-SEL            PIC 9(01) OCCURS 3 TIMES.
       01  GR-OPTIE          PIC X(35) OCCURS 3 TIMES.

       SCREEN SECTION.
       01  SCR-MENU.
           05 BLANK SCREEN.
           05 LINE 01 COLUMN 01 VALUE " HOOFDMENU: KLANTEN & ORDERS "
              REVERSE-VIDEO.
           05 BOX LINE 03 COLUMN 03 WIDTH 45 HEIGHT 09.
           05 LINE 04 COLUMN 05 VALUE "Kies een onderdeel:" HIGHLIGHT.
           05 LINE 06 COLUMN 05 PIC X(35) FROM GR-OPTIE
              OCCURS 3 REVERSE-VIDEO USING GR-SEL.
           05 LINE 21 COLUMN 02 VALUE
              "Pijltjes=Selecteer   ENTER=Open   ESC=Afsluiten".
           05 LINE 23 COLUMN 02 PIC X(76) FROM WS-MSG
              HIGHLIGHT.
           05 LINE 23 COLUMN 79 PIC X USING WS-DUMMY.

       PROCEDURE DIVISION.
       MAIN-LOGIC.
           MOVE "1. Klanten beheren (KLANT-CRUD)" TO GR-OPTIE(1).
           MOVE "2. Orders beheren  (ORDERS-CRUD)" TO GR-OPTIE(2).
           MOVE "3. Programma afsluiten"          TO GR-OPTIE(3).
           MOVE "Gebruik de pijltjes en druk op ENTER." TO WS-MSG.

           PERFORM UNTIL WS-CRT-STATUS = 2005
              PERFORM UPDATE-SEL
              DISPLAY SCR-MENU
              ACCEPT SCR-MENU
              EVALUATE WS-CRT-STATUS
                 WHEN 2001
                    IF WS-SEL > 1
                       SUBTRACT 1 FROM WS-SEL
                    END-IF
                 WHEN 2002
                    IF WS-SEL < WS-CNT
                       ADD 1 TO WS-SEL
                    END-IF
                 WHEN 0
                    PERFORM VOER-KEUZE-UIT
              END-EVALUATE
           END-PERFORM.

           STOP RUN.

       UPDATE-SEL.
           PERFORM VARYING WS-IDX FROM 1 BY 1
              UNTIL WS-IDX > 3
              IF WS-IDX = WS-SEL
                 MOVE 1 TO GR-SEL(WS-IDX)
              ELSE
                 MOVE 0 TO GR-SEL(WS-IDX)
              END-IF
           END-PERFORM.

       VOER-KEUZE-UIT.
           EVALUATE WS-SEL
              WHEN 1
                 MOVE SPACES TO WS-FILTER-KEY
                 CALL "KLANT-CRUD" USING WS-FILTER-KEY
                 MOVE 0 TO WS-CRT-STATUS
                 MOVE "Terug in hoofdmenu." TO WS-MSG
              WHEN 2
                 MOVE SPACES TO WS-FILTER-KEY
                 CALL "ORDERS-CRUD" USING WS-FILTER-KEY
                 MOVE 0 TO WS-CRT-STATUS
                 MOVE "Terug in hoofdmenu." TO WS-MSG
              WHEN 3
                 MOVE 2005 TO WS-CRT-STATUS
           END-EVALUATE.

