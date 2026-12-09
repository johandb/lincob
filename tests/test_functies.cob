       IDENTIFICATION DIVISION.
       PROGRAM-ID. TEST-FUNCTIES.

       DATA DIVISION.
       WORKING-STORAGE SECTION.
       01 WS-NU                PIC X(21) VALUE SPACES.
       01 WS-TEKST             PIC X(20) VALUE "   Hallo Cobol!     ".
       01 WS-GROOT             PIC X(20) VALUE SPACES.
       01 WS-KLEIN             PIC X(20) VALUE SPACES.
       01 WS-GETRIMD           PIC X(20) VALUE SPACES.
       01 WS-GENEST-TEKST      PIC X(20) VALUE SPACES.

       01 WS-PRIJS-TEKST       PIC X(10) VALUE "  125.50  ".
       01 WS-LENGTE            PIC 9(3)  VALUE 0.
       01 WS-BEDRAG-EXCL       PIC 9(5)V99 VALUE 0.
       01 WS-BEDRAG-INCL       PIC 9(5)V99 VALUE 0.
       01 WS-BEDRAG-Z          PIC Z(4)9.99 VALUE 0.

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
           MOVE WS-BEDRAG-INCL TO WS-BEDRAG-Z.
           DISPLAY "Bedrag excl. BTW    : " WS-BEDRAG-EXCL.
           DISPLAY "Bedrag incl. (PIC 9): " WS-BEDRAG-INCL.
           DISPLAY "Bedrag incl. (PIC Z): " WS-BEDRAG-Z.

      * 6. Geneste functies (binnenste resultaat direct naar buitenste functie)
           MOVE FUNCTION UPPER-CASE(FUNCTION TRIM(WS-TEKST)) TO WS-GENEST-TEKST.
           DISPLAY "Genest MOVE         : [" WS-GENEST-TEKST "]".
           DISPLAY "Genest DISPLAY      : [" FUNCTION LOWER-CASE(FUNCTION TRIM(WS-TEKST)) "]".

           COMPUTE WS-LENGTE = FUNCTION LENGTH(FUNCTION TRIM(WS-TEKST)).
           DISPLAY "Getrimde lengte     : " WS-LENGTE.

           COMPUTE WS-BEDRAG-EXCL = FUNCTION NUMVAL(FUNCTION TRIM(WS-PRIJS-TEKST)) * 2.
           DISPLAY "Genest NUMVAL * 2   : " WS-BEDRAG-EXCL.

           DISPLAY "=== EINDE TEST ===".
           STOP RUN.
