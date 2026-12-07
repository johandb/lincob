       IDENTIFICATION DIVISION.
       PROGRAM-ID. KLANT-FORMULIER.

       DATA DIVISION.
       WORKING-STORAGE SECTION.
       01 WS-ID        PIC 9(5).
       01 WS-NAAM      PIC X(20) VALUE "Jan de Vries".
       01 WS-LEEFTIJD  PIC 9(3)  VALUE 35.

       SCREEN SECTION.
       01 KLANT-SCHERM.
          05 BLANK SCREEN.
          05 LINE 3 COLUMN 5 VALUE "=== KLANTGEGEVENS INVOEREN ===".
          05 LINE 5 COLUMN 5 VALUE "Id       :".
          05 LINE 5 COLUMN 16 PIC 9(5) USING WS-ID.
          05 LINE 6 COLUMN 5 VALUE "Naam     :".
          05 LINE 6 COLUMN 16 PIC X(20) USING WS-NAAM.
          05 LINE 7 COLUMN 5 VALUE "Leeftijd :".
          05 LINE 7 COLUMN 16 PIC 9(3) USING WS-LEEFTIJD.
          05 LINE 9 COLUMN 5 
               VALUE "[TAB] Volgend veld  [ENTER] Opslaan".

       PROCEDURE DIVISION.
           DISPLAY KLANT-SCHERM.
           ACCEPT KLANT-SCHERM.
           DISPLAY WS-NAAM.
           STOP RUN.
