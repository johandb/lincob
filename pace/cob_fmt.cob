      ******************************************************************
      * PROGRAM-ID: COBFMT
      * DOEL      : FORMATTEERT COBOL SOURCE OP DE COMMAND LINE
      * GEBRUIK   : ./COBFMT input.cob output.cob
      ******************************************************************
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBFMT.

       ENVIRONMENT DIVISION.
       INPUT-OUTPUT SECTION.
       FILE-CONTROL.
           SELECT IN-FILE ASSIGN TO WS-IN-NAME
               ORGANIZATION IS LINE SEQUENTIAL
               FILE STATUS IS WS-IN-FS.
           SELECT OUT-FILE ASSIGN TO WS-OUT-NAME
               ORGANIZATION IS LINE SEQUENTIAL
               FILE STATUS IS WS-OUT-FS.

       DATA DIVISION.
       FILE SECTION.
       FD  IN-FILE.
       01  IN-REC                    PIC X(256).
       FD  OUT-FILE.
       01  OUT-REC                   PIC X(120).

       WORKING-STORAGE SECTION.
       01  WS-CMD-ARGS               PIC X(200) VALUE SPACES.
       01  WS-IN-NAME                PIC X(100) VALUE SPACES.
       01  WS-OUT-NAME               PIC X(100) VALUE SPACES.
       01  WS-IN-FS                  PIC XX VALUE SPACES.
       01  WS-OUT-FS                 PIC XX VALUE SPACES.
       01  WS-EOF                    PIC X VALUE "N".

       01  WS-TRIMMED                PIC X(256) VALUE SPACES.
       01  WS-UPPER                  PIC X(256) VALUE SPACES.
       01  WS-LEN                    PIC 9(03) VALUE 0.
       01  WS-INDENT                 PIC 9(02) VALUE 12.
       01  WS-COL                    PIC 9(02) VALUE 12.
       01  WS-OUT-BUF                PIC X(120) VALUE SPACES.
       01  WS-SPLIT-POS              PIC 9(03) VALUE 0.
       01  WS-IDX                    PIC 9(03) VALUE 0.

       01  WS-REV                    PIC X(256) VALUE SPACES.
       01  WS-END-COL                PIC 9(03) VALUE 0.

       PROCEDURE DIVISION.
       MAIN-LOGIC.
           ACCEPT WS-CMD-ARGS FROM COMMAND-LINE.
           UNSTRING WS-CMD-ARGS DELIMITED BY ALL SPACES
               INTO WS-IN-NAME WS-OUT-NAME.

           IF WS-IN-NAME = SPACES OR WS-OUT-NAME = SPACES
              DISPLAY "Gebruik: COBFMT <bronbestand> <doelbestand>"
              STOP RUN
           END-IF.

           OPEN INPUT IN-FILE.
           IF WS-IN-FS NOT = "00"
              DISPLAY "Fout bij openen bronbestand: " WS-IN-FS
              STOP RUN
           END-IF.

           OPEN OUTPUT OUT-FILE.
           PERFORM UNTIL WS-EOF = "Y"
              READ IN-FILE
                 AT END MOVE "Y" TO WS-EOF
                 NOT AT END PERFORM FORMAT-LINE
              END-READ
           END-PERFORM.

           CLOSE IN-FILE. 
           CLOSE OUT-FILE.
           DISPLAY "Klaar! Geformatteerd naar: "
                   FUNCTION TRIM(WS-OUT-NAME).
           STOP RUN.

       FORMAT-LINE.
           IF IN-REC = SPACES
              MOVE SPACES TO OUT-REC
              WRITE OUT-REC
              EXIT PARAGRAPH
           END-IF.

           IF IN-REC(7:1) = "*" OR IN-REC(1:1) = "*"
              MOVE SPACES TO OUT-REC
              MOVE "*" TO OUT-REC(7:1)
              IF IN-REC(1:1) = "*"
                 MOVE IN-REC(2:65) TO OUT-REC(8:65)
              ELSE
                 MOVE IN-REC(8:65) TO OUT-REC(8:65)
              END-IF
              WRITE OUT-REC
              EXIT PARAGRAPH
           END-IF.

           IF LENGTH OF FUNCTION TRIM(IN-REC) > 6
              AND IN-REC(1:6) IS NUMERIC
              MOVE SPACES TO IN-REC(1:6)
           END-IF.

           MOVE FUNCTION TRIM(IN-REC) TO WS-TRIMMED.
           MOVE FUNCTION UPPER-CASE(WS-TRIMMED) TO WS-UPPER.

           IF WS-UPPER(1:4) = "END-" OR WS-UPPER(1:4) = "ELSE"
              OR WS-UPPER(1:4) = "WHEN"
              IF WS-INDENT >= 15
                 SUBTRACT 3 FROM WS-INDENT
              END-IF
           END-IF.

           PERFORM DETERMINE-COLUMN.
           PERFORM WRITE-WRAPPED.

           IF WS-UPPER(1:3) = "IF " OR WS-UPPER(1:8) = "PERFORM "
              OR WS-UPPER(1:9) = "EVALUATE " OR WS-UPPER(1:4) = "ELSE"
              OR WS-UPPER(1:4) = "WHEN"
              MOVE FUNCTION TRIM(WS-UPPER) TO WS-REV
              MOVE FUNCTION REVERSE(WS-REV) TO WS-REV
              IF WS-REV(1:1) NOT = "."
                 IF WS-INDENT < 36
                    ADD 3 TO WS-INDENT
                 END-IF
              END-IF
           END-IF.

       DETERMINE-COLUMN.
           MOVE WS-INDENT TO WS-COL.
           IF WS-UPPER(1:3) = "FD " OR WS-UPPER(1:3) = "SD "
              OR WS-UPPER(1:3) = "01 " OR WS-UPPER(1:3) = "77 "
              MOVE 8 TO WS-COL
              MOVE 12 TO WS-INDENT
              EXIT PARAGRAPH
           END-IF.

           IF WS-UPPER(1:14) = "IDENTIFICATION"
              OR WS-UPPER(1:11) = "ENVIRONMENT"
              OR WS-UPPER(1:4) = "DATA"
              OR WS-UPPER(1:9) = "PROCEDURE"
              OR WS-UPPER(1:13) = "PROGRAM-ID."
              OR WS-UPPER(1:7) = "AUTHOR."
              MOVE 8 TO WS-COL
              MOVE 12 TO WS-INDENT
              EXIT PARAGRAPH
           END-IF.

           PERFORM VARYING WS-IDX FROM 1 BY 1 UNTIL WS-IDX > 200
              IF WS-UPPER(WS-IDX:8) = "SECTION."
                 OR WS-UPPER(WS-IDX:9) = "DIVISION."
                 MOVE 8 TO WS-COL
                 MOVE 12 TO WS-INDENT
                 EXIT PARAGRAPH
              END-IF
           END-PERFORM.

           MOVE FUNCTION TRIM(WS-UPPER) TO WS-REV.
           MOVE FUNCTION REVERSE(WS-REV) TO WS-REV.

           IF WS-REV(1:1) = "."
              AND WS-UPPER(1:3) NOT = "END"
              AND WS-UPPER(1:4) NOT = "MOVE"
              AND WS-UPPER(1:4) NOT = "CALL"
              AND WS-UPPER(1:4) NOT = "OPEN"
              AND WS-UPPER(1:5) NOT = "CLOSE"
              AND WS-UPPER(1:4) NOT = "READ"
              AND WS-UPPER(1:5) NOT = "WRITE"
              AND WS-UPPER(1:7) NOT = "DISPLAY"
              AND WS-UPPER(1:6) NOT = "ACCEPT"
              AND WS-UPPER(1:7) NOT = "PERFORM"
              AND WS-UPPER(1:4) NOT = "STOP"
              AND WS-UPPER(1:4) NOT = "EXIT"
              AND WS-UPPER(1:6) NOT = "STRING"
              AND WS-UPPER(1:3) NOT = "ADD"
              AND WS-UPPER(1:8) NOT = "SUBTRACT"
              AND WS-UPPER(1:7) NOT = "COMPUTE"
              AND WS-UPPER(1:6) NOT = "DIVIDE"
              AND WS-UPPER(1:10) NOT = "INITIALIZE"
              MOVE 8 TO WS-COL
              MOVE 12 TO WS-INDENT
           END-IF.

       WRITE-WRAPPED.
           MOVE FUNCTION LENGTH(FUNCTION TRIM(WS-TRIMMED)) TO WS-LEN.

           COMPUTE WS-END-COL = WS-COL + WS-LEN - 1.
           IF WS-END-COL <= 100
              MOVE SPACES TO WS-OUT-BUF
              MOVE WS-TRIMMED(1:WS-LEN) TO WS-OUT-BUF(WS-COL:WS-LEN)
              MOVE WS-OUT-BUF TO OUT-REC
              WRITE OUT-REC
              EXIT PARAGRAPH
           END-IF.
    
           COMPUTE WS-SPLIT-POS = 100 - WS-COL + 1.
           PERFORM VARYING WS-IDX FROM WS-SPLIT-POS BY -1
              UNTIL WS-IDX <= 10 OR WS-TRIMMED(WS-IDX:1) = SPACE
           END-PERFORM.
           IF WS-IDX > 10
              MOVE WS-IDX TO WS-SPLIT-POS
           END-IF.

           MOVE SPACES TO WS-OUT-BUF.

           MOVE WS-TRIMMED(1:WS-SPLIT-POS)
             TO WS-OUT-BUF(WS-COL:WS-SPLIT-POS).
           MOVE WS-OUT-BUF TO OUT-REC.
           WRITE OUT-REC.

           ADD 1 TO WS-SPLIT-POS.
           MOVE FUNCTION TRIM(WS-TRIMMED(WS-SPLIT-POS:))
               TO WS-TRIMMED.

           ADD 3 TO WS-COL.
           IF WS-TRIMMED NOT = SPACES
              PERFORM WRITE-WRAPPED
           END-IF.
