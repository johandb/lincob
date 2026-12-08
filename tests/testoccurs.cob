       IDENTIFICATION DIVISION.
       PROGRAM-ID. VUL-KLANTEN.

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
       01 WS-I               PIC 9(4)    VALUE 1.
       01 WS-NAAM-IDX        PIC 9(2)    VALUE 1.
       01 WS-SEED            PIC 9(8)    VALUE 12345.
       01 WS-MOD             PIC 9(8)    VALUE 0.
       01 WS-NAMEN           PIC X(20)   OCCURS 10 TIMES.

       PROCEDURE DIVISION.
           MOVE "Jan de Vries"       TO WS-NAMEN(1).
           MOVE "Sanne Bakker"       TO WS-NAMEN(2).
           MOVE "Pieter Jansen"      TO WS-NAMEN(3).
           MOVE "Anouk Visser"       TO WS-NAMEN(4).
           MOVE "Daan Smit"          TO WS-NAMEN(5).
           MOVE "Emma Meijer"        TO WS-NAMEN(6).
           MOVE "Lucas de Boer"      TO WS-NAMEN(7).
           MOVE "Sophie Mulder"      TO WS-NAMEN(8).
           MOVE "Bram Bos"           TO WS-NAMEN(9).
           MOVE "Lotte Vos"          TO WS-NAMEN(10).

           OPEN OUTPUT KLANT-BESTAND.

           PERFORM VARYING WS-I FROM 1 BY 1 UNTIL WS-I > 100
              COMPUTE FD-KLANT-ID = 1000 + WS-I

              MOVE WS-NAMEN(WS-NAAM-IDX) TO FD-KLANT-NAAM
              ADD 1 TO WS-NAAM-IDX
              IF WS-NAAM-IDX > 10
                 MOVE 1 TO WS-NAAM-IDX
              END-IF

              COMPUTE WS-SEED = (WS-SEED * 1103515245 + 12345)
              IF WS-SEED < 0
                 COMPUTE WS-SEED = 0 - WS-SEED
              END-IF
              COMPUTE WS-MOD = WS-SEED / 65536
              COMPUTE FD-KLANT-SALDO = (WS-MOD - (WS-MOD / 50000) * 50000) / 100

              WRITE FD-KLANT-RECORD
                 INVALID KEY
                    DISPLAY "Fout bij schrijven record!"
              END-WRITE
           END-PERFORM.

           CLOSE KLANT-BESTAND.
           DISPLAY "100 klanten aangemaakt in klanten.dat (ID 1001 t/m 1100).".
           STOP RUN.
