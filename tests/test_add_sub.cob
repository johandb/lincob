       IDENTIFICATION DIVISION.
       PROGRAM-ID. TEST-ADD-SUB.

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
       01  WS-TOTAAL-VOOR          PIC S9(11)V99 VALUE 0.
       01  WS-TOTAAL-NA            PIC S9(11)V99 VALUE 0.
       01  WS-NETTO-VERSCHIL       PIC S9(11)V99 VALUE 0.
       01  WS-TOTAAL-MET-BONUS     PIC S9(11)V99 VALUE 0.

       PROCEDURE DIVISION.
       HOOFDPROGRAMMA.
           OPEN INPUT KLANT-BESTAND.

           DISPLAY "KLANT-ID  NAAM                            ST  OUD SALDO    NIEUW SALDO".
           DISPLAY "--------  ------------------------------  --  -----------  -----------".

           PERFORM UNTIL EINDE-BESTAND
               READ KLANT-BESTAND
                   AT END
                       SET EINDE-BESTAND TO TRUE
                   NOT AT END
                       ADD 1 TO WS-TELLER
                       ADD KLANT-SALDO TO WS-TOTAAL-VOOR

                       IF WS-TELLER <= 5
                           DISPLAY KLANT-ID "  "
                                   KLANT-NAAM "  "
                                   KLANT-STATUS "   "
                                   KLANT-SALDO "  " WITH NO ADVANCING
                       END-IF

                       EVALUATE KLANT-STATUS
                           WHEN "A"
                               ADD 12.50 TO KLANT-SALDO
                           WHEN "B"
                               SUBTRACT 4.75 FROM KLANT-SALDO
                           WHEN OTHER
                               ADD 0.00 TO KLANT-SALDO
                       END-EVALUATE

                       IF WS-TELLER <= 5
                           DISPLAY KLANT-SALDO
                       END-IF

                       ADD KLANT-SALDO TO WS-TOTAAL-NA
               END-READ
           END-PERFORM.

           CLOSE KLANT-BESTAND.

           SUBTRACT WS-TOTAAL-VOOR FROM WS-TOTAAL-NA GIVING WS-NETTO-VERSCHIL.
           ADD 100.25 TO WS-TOTAAL-NA GIVING WS-TOTAAL-MET-BONUS.

           DISPLAY "----------------------------------------------------------------------".
           DISPLAY "Verwerkte records     : " WS-TELLER.
           DISPLAY "Totaalsaldo voor      : " WS-TOTAAL-VOOR.
           DISPLAY "Totaalsaldo na        : " WS-TOTAAL-NA.
           DISPLAY "Netto mutatieverschil : " WS-NETTO-VERSCHIL.
           DISPLAY "Totaal + 100.25 bonus : " WS-TOTAAL-MET-BONUS.

           STOP RUN.
