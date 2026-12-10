      * Gegenereerd door LinCob Screen Editor
       WORKING-STORAGE SECTION.
       01  WS-VELD              PIC X(15) VALUE SPACES.
       01  WS-CUSTID            PIC 9(5) VALUE ZEROS.

       SCREEN SECTION.
       01  MIJN-SCHERM.
           05  BLANK SCREEN.
           05  LINE 2 COLUMN 4 PIC X(15) FROM WS-VELD.
           05  LINE 4 COLUMN 4 PIC 9(5) USING WS-CUSTID.
