       IDENTIFICATION DIVISION.
       PROGRAM-ID. KLANTENLIJST.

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

       PROCEDURE DIVISION.
       HOOFDPROGRAMMA.
           OPEN INPUT KLANT-BESTAND.

           DISPLAY "KLANT-ID  NAAM                            "
                   "STRAAT                          "
                   "POSTC.  SALDO        ST".
           DISPLAY "--------  ------------------------------  "
                   "------------------------------  "
                   "------  -----------  --".

           PERFORM UNTIL EINDE-BESTAND
               READ KLANT-BESTAND
                   AT END
                       SET EINDE-BESTAND TO TRUE
                   NOT AT END
                       DISPLAY KLANT-ID "  "
                               KLANT-NAAM "  "
                               KLANT-STRAAT "  "
                               KLANT-POSTCODE "  "
                               KLANT-SALDO "  "
                               KLANT-STATUS
               END-READ
           END-PERFORM.

           CLOSE KLANT-BESTAND.
           STOP RUN.
