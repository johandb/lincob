      ******************************************************************
      * PROGRAM-ID: RELATIE-TEST
      * DOEL      : TEST VAN 1-OP-N RELATIE MET ALTERNATE RECORD KEY
      *             TUSSEN KLANTEN EN ORDERS
      ******************************************************************
       IDENTIFICATION DIVISION.
       PROGRAM-ID. RELATIE-TEST.

       ENVIRONMENT DIVISION.
       INPUT-OUTPUT SECTION.
       FILE-CONTROL.
           SELECT KLANT-FILE ASSIGN TO "KLANT.DAT"
               ORGANIZATION IS INDEXED
               ACCESS MODE IS DYNAMIC
               RECORD KEY IS KLT-ID
               FILE STATUS IS WS-FS-KLT.

           SELECT ORDER-FILE ASSIGN TO "ORDERS.DAT"
               ORGANIZATION IS INDEXED
               ACCESS MODE IS DYNAMIC
               RECORD KEY IS ORD-ID
               ALTERNATE RECORD KEY IS ORD-KLANT-ID WITH DUPLICATES
               FILE STATUS IS WS-FS-ORD.

       DATA DIVISION.
       FILE SECTION.
       FD  KLANT-FILE.
       01  KLANT-REC.
           05 KLT-ID               PIC X(05).
           05 KLT-NAAM             PIC X(25).

       FD  ORDER-FILE.
       01  ORDER-REC.
           05 ORD-ID               PIC X(06).
           05 ORD-KLANT-ID         PIC X(05).
           05 ORD-OMSCHRIJVING     PIC X(20).
           05 ORD-BEDRAG           PIC 9(05)V99.

       WORKING-STORAGE SECTION.
       01  WS-FS-KLT               PIC XX VALUE SPACES.
       01  WS-FS-ORD               PIC XX VALUE SPACES.
       01  WS-ZOEK-KLANT           PIC X(05) VALUE SPACES.
       01  WS-EOF                  PIC X VALUE "N".

       PROCEDURE DIVISION.
       MAIN-LOGIC.
           PERFORM VUL-TESTDATA.

           MOVE "K0001" TO WS-ZOEK-KLANT.
           PERFORM TOON-KLANT-ORDERS.

           MOVE "K0002" TO WS-ZOEK-KLANT.
           PERFORM TOON-KLANT-ORDERS.

           STOP RUN.

       VUL-TESTDATA.
           OPEN OUTPUT KLANT-FILE.
           OPEN OUTPUT ORDER-FILE.

           MOVE "K0001" TO KLT-ID.
           MOVE "Jansen Metaal BV" TO KLT-NAAM.
           WRITE KLANT-REC.

           MOVE "K0002" TO KLT-ID.
           MOVE "Bakkerij De Vries" TO KLT-NAAM.
           WRITE KLANT-REC.

           MOVE "ORD001" TO ORD-ID.
           MOVE "K0001" TO ORD-KLANT-ID.
           MOVE "Stalen balken" TO ORD-OMSCHRIJVING.
           MOVE 1250.50 TO ORD-BEDRAG.
           WRITE ORDER-REC.

           MOVE "ORD002" TO ORD-ID.
           MOVE "K0002" TO ORD-KLANT-ID.
           MOVE "Zakken bloem 25kg" TO ORD-OMSCHRIJVING.
           MOVE 340.00 TO ORD-BEDRAG.
           WRITE ORDER-REC.

           MOVE "ORD003" TO ORD-ID.
           MOVE "K0001" TO ORD-KLANT-ID.
           MOVE "Lasapparatuur" TO ORD-OMSCHRIJVING.
           MOVE 895.00 TO ORD-BEDRAG.
           WRITE ORDER-REC.

           MOVE "ORD004" TO ORD-ID.
           MOVE "K0001" TO ORD-KLANT-ID.
           MOVE "Veiligheidsbrillen" TO ORD-OMSCHRIJVING.
           MOVE 75.25 TO ORD-BEDRAG.
           WRITE ORDER-REC.

           CLOSE KLANT-FILE.
           CLOSE ORDER-FILE.

       TOON-KLANT-ORDERS.
           OPEN INPUT KLANT-FILE.
           OPEN INPUT ORDER-FILE.

           MOVE WS-ZOEK-KLANT TO KLT-ID.
           READ KLANT-FILE
               INVALID KEY
                   DISPLAY "Klant niet gevonden: " WS-ZOEK-KLANT
               NOT INVALID KEY
                   DISPLAY "=========================================="
                   DISPLAY "Klant: " KLT-ID " - " KLT-NAAM
                   DISPLAY "Orders:"
                   PERFORM LEES-ORDERS-VAN-KLANT
           END-READ.

           CLOSE KLANT-FILE.
           CLOSE ORDER-FILE.

       LEES-ORDERS-VAN-KLANT.
           MOVE "N" TO WS-EOF.
           MOVE WS-ZOEK-KLANT TO ORD-KLANT-ID.
           START ORDER-FILE KEY IS = ORD-KLANT-ID
               INVALID KEY
                   DISPLAY "  (Geen orders gevonden)"
                   MOVE "Y" TO WS-EOF
           END-START.

           PERFORM UNTIL WS-EOF = "Y"
               READ ORDER-FILE NEXT RECORD
                   AT END
                       MOVE "Y" TO WS-EOF
                   NOT AT END
                       IF ORD-KLANT-ID = WS-ZOEK-KLANT
                           DISPLAY "  - " ORD-ID " | "
                                   ORD-OMSCHRIJVING " | EUR "
                                   ORD-BEDRAG
                       ELSE
                           MOVE "Y" TO WS-EOF
                       END-IF
               END-READ
           END-PERFORM.
