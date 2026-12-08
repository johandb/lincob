       IDENTIFICATION DIVISION.
       PROGRAM-ID. TEST-SIGN-CONVERSIE.

       ENVIRONMENT DIVISION.
       INPUT-OUTPUT SECTION.
       FILE-CONTROL.
           SELECT IN-LEADING ASSIGN TO "klanten_cobol.txt"
               ORGANIZATION IS LINE SEQUENTIAL.
           SELECT UIT-TRAILING ASSIGN TO "klanten_uit_trailing.txt"
               ORGANIZATION IS LINE SEQUENTIAL.
           SELECT IN-TRAILING ASSIGN TO "klanten_trailing.txt"
               ORGANIZATION IS LINE SEQUENTIAL.

       DATA DIVISION.
       FILE SECTION.
       FD  IN-LEADING.
       01  REC-LEADING.
           05  IN-L-ID             PIC 9(08).
           05  IN-L-NAAM           PIC X(30).
           05  IN-L-STRAAT         PIC X(30).
           05  IN-L-POSTCODE       PIC X(06).
           05  IN-L-PLAATS         PIC X(20).
           05  IN-L-GEB-DATUM      PIC 9(08).
           05  IN-L-SALDO          PIC S9(07)V99
                                   SIGN IS LEADING SEPARATE.
           05  IN-L-STATUS         PIC X(01).

       FD  UIT-TRAILING.
       01  REC-TRAILING.
           05  UIT-T-ID            PIC 9(08).
           05  UIT-T-NAAM          PIC X(30).
           05  UIT-T-STRAAT        PIC X(30).
           05  UIT-T-POSTCODE      PIC X(06).
           05  UIT-T-PLAATS        PIC X(20).
           05  UIT-T-GEB-DATUM     PIC 9(08).
           05  UIT-T-SALDO         PIC S9(07)V99
                                   SIGN IS TRAILING SEPARATE.
           05  UIT-T-STATUS        PIC X(01).

       FD  IN-TRAILING.
       01  REC-IN-T.
           05  T-ID                PIC 9(08).
           05  T-NAAM              PIC X(30).
           05  T-STRAAT            PIC X(30).
           05  T-POSTCODE          PIC X(06).
           05  T-PLAATS            PIC X(20).
           05  T-GEB-DATUM         PIC 9(08).
           05  T-SALDO             PIC S9(07)V99
                                   SIGN IS TRAILING SEPARATE.
           05  T-STATUS            PIC X(01).

       WORKING-STORAGE SECTION.
       01  WS-EOF-L                PIC X(01) VALUE "N".
           88  EOF-LEADING         VALUE "J".
       01  WS-EOF-T                PIC X(01) VALUE "N".
           88  EOF-TRAILING        VALUE "J".
       01  WS-TELLER               PIC 9(04) VALUE 0.
       01  WS-AANTAL-ACTIEF        PIC 9(04) VALUE 0.
       01  WS-AANTAL-NEGATIEF      PIC 9(04) VALUE 0.
       01  WS-TOTAAL-SALDO         PIC S9(11)V99 VALUE 0.

       PROCEDURE DIVISION.
       HOOFDPROGRAMMA.
           PERFORM CONVERTEER-BESTAND.
           PERFORM LEES-EN-BEREKEN-TOTAAL.
           PERFORM TOON-SAMENVATTING.
           STOP RUN.

       CONVERTEER-BESTAND.
           OPEN INPUT IN-LEADING.
           OPEN OUTPUT UIT-TRAILING.

           PERFORM UNTIL EOF-LEADING
               READ IN-LEADING
                   AT END
                       SET EOF-LEADING TO TRUE
                   NOT AT END
                       MOVE IN-L-ID        TO UIT-T-ID
                       MOVE IN-L-NAAM      TO UIT-T-NAAM
                       MOVE IN-L-STRAAT    TO UIT-T-STRAAT
                       MOVE IN-L-POSTCODE  TO UIT-T-POSTCODE
                       MOVE IN-L-PLAATS    TO UIT-T-PLAATS
                       MOVE IN-L-GEB-DATUM TO UIT-T-GEB-DATUM
                       MOVE IN-L-SALDO     TO UIT-T-SALDO
                       MOVE IN-L-STATUS    TO UIT-T-STATUS
                       WRITE REC-TRAILING
               END-READ
           END-PERFORM.

           CLOSE IN-LEADING.
           CLOSE UIT-TRAILING.

       LEES-EN-BEREKEN-TOTAAL.
           OPEN INPUT IN-TRAILING.

           DISPLAY "EERSTE 10 RECORDS UIT KLANTEN_TRAILING.TXT:".
           DISPLAY "KLANT-ID  NAAM                            "
                   "SALDO        ST".
           DISPLAY "--------  ------------------------------  "
                   "-----------  --".

           PERFORM UNTIL EOF-TRAILING
               READ IN-TRAILING
                   AT END
                       SET EOF-TRAILING TO TRUE
                   NOT AT END
                       ADD 1 TO WS-TELLER
                       COMPUTE WS-TOTAAL-SALDO =
                           WS-TOTAAL-SALDO + T-SALDO
                       IF T-STATUS = "A"
                           ADD 1 TO WS-AANTAL-ACTIEF
                       END-IF
                       IF T-SALDO < 0
                           ADD 1 TO WS-AANTAL-NEGATIEF
                       END-IF
                       IF WS-TELLER <= 10
                           DISPLAY T-ID "  "
                                   T-NAAM "  "
                                   T-SALDO "  "
                                   T-STATUS
                       END-IF
               END-READ
           END-PERFORM.

           CLOSE IN-TRAILING.

       TOON-SAMENVATTING.
           DISPLAY "---------------------------------------------------".
           DISPLAY "SAMENVATTING KLANTEN_TRAILING.TXT:".
           DISPLAY "Totaal aantal records : " WS-TELLER.
           DISPLAY "Actieve klanten (A)   : " WS-AANTAL-ACTIEF.
           DISPLAY "Klanten met min-saldo : " WS-AANTAL-NEGATIEF.
           DISPLAY "Totaalsaldo alle recs : " WS-TOTAAL-SALDO.
