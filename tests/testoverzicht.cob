       IDENTIFICATION DIVISION.
       PROGRAM-ID. KLANT-OVERZICHT.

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
       01 WS-FILE-STATUS     PIC X(2)    VALUE "00".
       01 WS-START-ID        PIC 9(4)    VALUE 1001.
       01 WS-I               PIC 9(2)    VALUE 1.
       01 WS-EOF             PIC 9(1)    VALUE 0.
       01 WS-MELDING         PIC X(50)   VALUE "Gebruik [F7] Vorige  [F8] Volgende  [ESC] Stop".

       01 WS-LIST-ID         PIC 9(4)    OCCURS 10 TIMES.
       01 WS-LIST-NAAM       PIC X(20)   OCCURS 10 TIMES.
       01 WS-LIST-SALDO      PIC 9(5)V99 OCCURS 10 TIMES.

       SCREEN SECTION.
       01 OVERZICHT-SCHERM.
          05 BLANK SCREEN.
          05 BOX LINE 2 COLUMN 3 WIDTH 52 HEIGHT 16 FOREGROUND-COLOR 6.
          05 LINE 3 COLUMN 5 VALUE "KLANTENOVERZICHT (PER 10 RECORDS)"
             FOREGROUND-COLOR 7 BACKGROUND-COLOR 4.
          05 LINE 5 COLUMN 5 VALUE "ID     NAAM                  SALDO"
             FOREGROUND-COLOR 3.
          05 LINE 6 COLUMN 5  PIC 9(4)    FROM WS-LIST-ID    OCCURS 10 TIMES.
          05 LINE 6 COLUMN 12 PIC X(20)   FROM WS-LIST-NAAM  OCCURS 10 TIMES.
          05 LINE 6 COLUMN 34 PIC 9(5)V99 FROM WS-LIST-SALDO OCCURS 10 TIMES
             FOREGROUND-COLOR 2.
          05 LINE 17 COLUMN 5 PIC X(50) FROM WS-MELDING
             FOREGROUND-COLOR 6.

       PROCEDURE DIVISION.
           OPEN INPUT KLANT-BESTAND.

           PERFORM UNTIL WS-CRT-STATUS = 2005
              PERFORM LAAD-PAGINA
              DISPLAY OVERZICHT-SCHERM
              ACCEPT OVERZICHT-SCHERM

              EVALUATE WS-CRT-STATUS
                 WHEN 1007
                    IF WS-START-ID > 1010
                       SUBTRACT 10 FROM WS-START-ID
                    ELSE
                       MOVE 1001 TO WS-START-ID
                    END-IF
                 WHEN 1008
                    IF WS-START-ID < 1091
                       ADD 10 TO WS-START-ID
                    END-IF
              END-EVALUATE
           END-PERFORM.

           CLOSE KLANT-BESTAND.
           STOP RUN.

       LAAD-PAGINA.
           PERFORM VARYING WS-I FROM 1 BY 1 UNTIL WS-I > 10
              MOVE 0 TO WS-LIST-ID(WS-I)
              MOVE SPACES TO WS-LIST-NAAM(WS-I)
              MOVE 0 TO WS-LIST-SALDO(WS-I)
           END-PERFORM.

           MOVE WS-START-ID TO FD-KLANT-ID.
           MOVE 0 TO WS-EOF.

           START KLANT-BESTAND KEY IS >= FD-KLANT-ID
              INVALID KEY
                 MOVE 1 TO WS-EOF
           END-START.

           PERFORM VARYING WS-I FROM 1 BY 1 UNTIL WS-I > 10 OR WS-EOF = 1
              READ KLANT-BESTAND NEXT RECORD
                 AT END
                    MOVE 1 TO WS-EOF
                 NOT AT END
                    MOVE FD-KLANT-ID    TO WS-LIST-ID(WS-I)
                    MOVE FD-KLANT-NAAM  TO WS-LIST-NAAM(WS-I)
                    MOVE FD-KLANT-SALDO TO WS-LIST-SALDO(WS-I)
              END-READ
           END-PERFORM.
