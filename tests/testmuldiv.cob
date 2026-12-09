       IDENTIFICATION DIVISION.
       PROGRAM-ID. TEST-MUL-DIV.

       ENVIRONMENT DIVISION.
       INPUT-OUTPUT SECTION.
       FILE-CONTROL.
           SELECT KLANT-BESTAND ASSIGN TO "klanten_cobol.txt"
               ORGANIZATION IS LINE SEQUENTIAL.

       DATA DIVISION.
       FILE SECTION.
       FD  KLANT-BESTAND.
       01  KLANT-RECORD.
           05  KLANT-ID            PIC 9(08).
           05  KLANT-NAAM          PIC X(30).
           05  KLANT-STRAAT        PIC X(30).
           05  KLANT-POSTCODE      PIC X(06).
           05  KLANT-PLAATS        PIC X(20).
           05  KLANT-GEB-DATUM     PIC 9(08).
           05  KLANT-SALDO         PIC S9(07)V99
                                   SIGN IS LEADING SEPARATE.
           05  KLANT-STATUS        PIC X(01).

       WORKING-STORAGE SECTION.
       01  WS-EOF                  PIC X(01) VALUE "N".
           88  EINDE-BESTAND       VALUE "J".

       01  WS-TELLER               PIC 9(05) VALUE 0.
       01  WS-RENTE-FACTOR         PIC 9(02)V999 VALUE 1.025.
       01  WS-NIEUW-SALDO          PIC S9(09)V99 VALUE 0.
       01  WS-TOTAAL-OUD           PIC S9(11)V99 VALUE 0.
       01  WS-TOTAAL-NIEUW         PIC S9(11)V99 VALUE 0.
       01  WS-GEMIDDELD-OUD        PIC S9(09)V99 VALUE 0.
       01  WS-GEMIDDELD-NIEUW      PIC S9(09)V99 VALUE 0.
       01  WS-KWARTAAL-GEM         PIC S9(09)V99 VALUE 0.

       PROCEDURE DIVISION.
       HOOFDPROGRAMMA.
           OPEN INPUT KLANT-BESTAND.

           DISPLAY "KLANT-ID  NAAM                            ST  OUD SALDO    NA 2.5% RENTE".
           DISPLAY "--------  ------------------------------  --  -----------  -------------".

           PERFORM UNTIL EINDE-BESTAND
               READ KLANT-BESTAND
                   AT END
                       SET EINDE-BESTAND TO TRUE
                   NOT AT END
                       ADD 1 TO WS-TELLER
                       ADD KLANT-SALDO TO WS-TOTAAL-OUD

                       IF KLANT-SALDO > 0 AND KLANT-STATUS = "A"
                           MULTIPLY KLANT-SALDO BY WS-RENTE-FACTOR GIVING WS-NIEUW-SALDO
                       ELSE
                           MOVE KLANT-SALDO TO WS-NIEUW-SALDO
                       END-IF

                       IF WS-TELLER <= 5
                           DISPLAY KLANT-ID "  "
                                   KLANT-NAAM "  "
                                   KLANT-STATUS "   "
                                   KLANT-SALDO "    "
                                   WS-NIEUW-SALDO
                       END-IF

                       ADD WS-NIEUW-SALDO TO WS-TOTAAL-NIEUW
               END-READ
           END-PERFORM.

           CLOSE KLANT-BESTAND.

           DIVIDE WS-TOTAAL-OUD BY WS-TELLER GIVING WS-GEMIDDELD-OUD.
           DIVIDE WS-TOTAAL-NIEUW BY WS-TELLER GIVING WS-GEMIDDELD-NIEUW.

           MOVE WS-GEMIDDELD-NIEUW TO WS-KWARTAAL-GEM.
           DIVIDE 4 INTO WS-KWARTAAL-GEM.

           DISPLAY "------------------------------------------------------------------------".
           DISPLAY "Verwerkte records        : " WS-TELLER.
           DISPLAY "Totaalsaldo voor         : " WS-TOTAAL-OUD.
           DISPLAY "Totaalsaldo na 2.5%      : " WS-TOTAAL-NIEUW.
           DISPLAY "Gemiddeld saldo voor     : " WS-GEMIDDELD-OUD.
           DISPLAY "Gemiddeld saldo na 2.5%  : " WS-GEMIDDELD-NIEUW.
           DISPLAY "Kwartaalgemiddelde (/4)  : " WS-KWARTAAL-GEM.

           STOP RUN.
