       IDENTIFICATION DIVISION.
       PROGRAM-ID. TESTSIGN.

       ENVIRONMENT DIVISION.
       INPUT-OUTPUT SECTION.
       FILE-CONTROL.
           SELECT IN-LEADING ASSIGN TO "klanten_cobol.txt"
               ORGANIZATION IS LINE SEQUENTIAL.
           SELECT OUT-TRAILING ASSIGN TO "klanten_uit_trailing.txt"
               ORGANIZATION IS LINE SEQUENTIAL.
           SELECT IN-TRAILING ASSIGN TO "klanten_trailing.txt"
               ORGANIZATION IS LINE SEQUENTIAL.

       DATA DIVISION.
       FILE SECTION.
       FD  IN-LEADING.
       01  REC-LEADING.
           05  LD-ID               PIC 9(08).
           05  LD-NAAM             PIC X(30).
           05  LD-STRAAT           PIC X(30).
           05  LD-POSTCODE         PIC X(06).
           05  LD-PLAATS           PIC X(20).
           05  LD-GEB-DATUM        PIC 9(08).
           05  LD-SALDO            PIC S9(07)V99
                                   SIGN IS LEADING SEPARATE.
           05  LD-STATUS           PIC X(01).

       FD  OUT-TRAILING.
       01  REC-OUT-TRAILING.
           05  OT-ID               PIC 9(08).
           05  OT-NAAM             PIC X(30).
           05  OT-STRAAT           PIC X(30).
           05  OT-POSTCODE         PIC X(06).
           05  OT-PLAATS           PIC X(20).
           05  OT-GEB-DATUM        PIC 9(08).
           05  OT-SALDO            PIC S9(07)V99
                                   SIGN IS TRAILING SEPARATE.
           05  OT-STATUS           PIC X(01).

       FD  IN-TRAILING.
       01  REC-IN-TRAILING.
           05  IT-ID               PIC 9(08).
           05  IT-NAAM             PIC X(30).
           05  IT-STRAAT           PIC X(30).
           05  IT-POSTCODE         PIC X(06).
           05  IT-PLAATS           PIC X(20).
           05  IT-GEB-DATUM        PIC 9(08).
           05  IT-SALDO            PIC S9(07)V99
                                   SIGN IS TRAILING SEPARATE.
           05  IT-STATUS           PIC X(01).

       WORKING-STORAGE SECTION.
       01  WS-EOF                  PIC X(01) VALUE "N".
           88  EINDE-BESTAND       VALUE "J".
       01  WS-TELLER               PIC 9(05) VALUE 0.

       PROCEDURE DIVISION.
       HOOFDPROGRAMMA.
           PERFORM CONVERTEER-LEADING-NAAR-TRAILING.
           PERFORM VERIFIEER-TRAILING-BESTAND.
           STOP RUN.

       CONVERTEER-LEADING-NAAR-TRAILING.
           OPEN INPUT IN-LEADING.
           OPEN OUTPUT OUT-TRAILING.
           MOVE "N" TO WS-EOF.

           PERFORM UNTIL EINDE-BESTAND
               READ IN-LEADING
                   AT END
                       SET EINDE-BESTAND TO TRUE
                   NOT AT END
                       MOVE LD-ID TO OT-ID
                       MOVE LD-NAAM TO OT-NAAM
                       MOVE LD-STRAAT TO OT-STRAAT
                       MOVE LD-POSTCODE TO OT-POSTCODE
                       MOVE LD-PLAATS TO OT-PLAATS
                       MOVE LD-GEB-DATUM TO OT-GEB-DATUM
                       MOVE LD-SALDO TO OT-SALDO
                       MOVE LD-STATUS TO OT-STATUS
                       WRITE REC-OUT-TRAILING
               END-READ
           END-PERFORM.

           CLOSE IN-LEADING.
           CLOSE OUT-TRAILING.
           DISPLAY "Stap 1 voltooid: klanten_uit_trailing.txt geschreven.".

       VERIFIEER-TRAILING-BESTAND.
           OPEN INPUT IN-TRAILING.
           MOVE "N" TO WS-EOF.
           MOVE 0 TO WS-TELLER.

           DISPLAY "ID        NAAM                            "
                   "SALDO        ST".
           DISPLAY "--------  ------------------------------  "
                   "-----------  --".

           PERFORM UNTIL EINDE-BESTAND
               READ IN-TRAILING
                   AT END
                       SET EINDE-BESTAND TO TRUE
                   NOT AT END
                       ADD 1 TO WS-TELLER
                       IF WS-TELLER <= 10
                           DISPLAY IT-ID "  "
                                   IT-NAAM "  "
                                   IT-SALDO "  "
                                   IT-STATUS
                       END-IF
               END-READ
           END-PERFORM.

           CLOSE IN-TRAILING.
           DISPLAY "Stap 2 voltooid: gelezen records = " WS-TELLER.
