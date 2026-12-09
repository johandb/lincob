       IDENTIFICATION DIVISION.
       PROGRAM-ID. TEST-FUNCTIES.

       DATA DIVISION.
       WORKING-STORAGE SECTION.
       01 WS-NU                PIC X(21) VALUE SPACES.
       01 WS-TEKST             PIC X(20) VALUE "   Hallo Cobol!     ".
       01 WS-GROOT             PIC X(20) VALUE SPACES.
       01 WS-KLEIN             PIC X(20) VALUE SPACES.
       01 WS-GETRIMD           PIC X(20) VALUE SPACES.

       01 WS-PRIJS-TEKST       PIC X(10) VALUE "  125.50  ".
       01 WS-LENGTE            PIC 9(3)  VALUE 0.
       01 WS-BEDRAG-EXCL       PIC 9(6)V99 VALUE 0.
       01 WS-BEDRAG-INCL       PIC SZ(4)9V99 VALUE 0.

       PROCEDURE DIVISION.
           DISPLAY "=== START TEST INTRINSIEKE FUNCTIES ===".

      * 1. CURRENT-DATE (21-cijferige timestamp)
           MOVE FUNCTION CURRENT-DATE TO WS-NU.
           DISPLAY "Volledige timestamp : " WS-NU.
           DISPLAY "Datum (YYYY-MM-DD)  : " WS-NU(1:4) "-" WS-NU(5:2) "-" WS-NU(7:2).
           DISPLAY "Tijd  (HH:MM:SS)    : " WS-NU(9:2) ":" WS-NU(11:2) ":" WS-NU(13:2).

      * 2. UPPER-CASE en LOWER-CASE
           MOVE FUNCTION UPPER-CASE(WS-TEKST) TO WS-GROOT.
           MOVE FUNCTION LOWER-CASE(WS-TEKST) TO WS-KLEIN.
           DISPLAY "Hoofdletters        : [" WS-GROOT "]".
           DISPLAY "Kleine letters      : [" WS-KLEIN "]".

      * 3. TRIM (voorloop- en naloopspaties verwijderen)
           MOVE FUNCTION TRIM(WS-TEKST) TO WS-GETRIMD.
           DISPLAY "Na TRIM in variabele: [" WS-GETRIMD "]".
           DISPLAY "Direct in DISPLAY   : [" FUNCTION TRIM(WS-TEKST) "]".

      * 4. LENGTH (lengte van variabele en string-literal)
           COMPUTE WS-LENGTE = FUNCTION LENGTH(WS-TEKST).
           DISPLAY "Lengte van WS-TEKST : " WS-LENGTE.
           COMPUTE WS-LENGTE = FUNCTION LENGTH("COBOL").
           DISPLAY "Lengte van 'COBOL'  : " WS-LENGTE.

      * 5. NUMVAL (tekst omzetten naar decimaal getal en mee rekenen)
           COMPUTE WS-BEDRAG-EXCL = FUNCTION NUMVAL(WS-PRIJS-TEKST).
           COMPUTE WS-BEDRAG-INCL = FUNCTION NUMVAL(WS-PRIJS-TEKST) * 1.21.
           DISPLAY "Bedrag excl. BTW    : " WS-BEDRAG-EXCL.
           DISPLAY "Bedrag incl. 21% BTW: " WS-BEDRAG-INCL.
           MOVE -123.65 TO WS-BEDRAG-INCL.
           DISPLAY "Bedrag incl. 21% BTW: " WS-BEDRAG-INCL.

           DISPLAY "=== EINDE TEST ===".
           STOP RUN.
