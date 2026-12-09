       IDENTIFICATION DIVISION.
       PROGRAM-ID. GEN-DATA.

       ENVIRONMENT DIVISION.
       INPUT-OUTPUT SECTION.
       FILE-CONTROL.
           SELECT CUST-FILE ASSIGN TO "customers.dat"
               ORGANIZATION IS INDEXED
               ACCESS MODE IS DYNAMIC
               RECORD KEY IS CUST-ID
               FILE STATUS IS WS-CUST-STATUS.

           SELECT ORDER-FILE ASSIGN TO "orders.dat"
               ORGANIZATION IS INDEXED
               ACCESS MODE IS DYNAMIC
               RECORD KEY IS ORD-KEY
               FILE STATUS IS WS-ORD-STATUS.

       DATA DIVISION.
       FILE SECTION.
       FD CUST-FILE.
       01 CUST-REC.
          05 CUST-ID            PIC 9(4).
          05 CUST-NAAM          PIC X(22).
          05 CUST-STAD          PIC X(15).

       FD ORDER-FILE.
       01 ORDER-REC.
          05 ORD-KEY            PIC 9(8).
          05 ORD-CUST-ID        PIC 9(4).
          05 ORD-ID             PIC 9(4).
          05 ORD-DATUM          PIC X(10).
          05 ORD-DESC           PIC X(22).
          05 ORD-AANTAL         PIC 9(3).
          05 ORD-PRIJS          PIC 9(4)V99.

       WORKING-STORAGE SECTION.
       01 WS-2CIJFER-TXT        PIC X(2) OCCURS 31 TIMES.

       01 WS-CUST-STATUS        PIC X(2) VALUE SPACES.
       01 WS-ORD-STATUS         PIC X(2) VALUE SPACES.

       01 WS-VOORNAMEN          PIC X(10) OCCURS 10 TIMES.
       01 WS-ACHTERNAMEN        PIC X(12) OCCURS 10 TIMES.
       01 WS-STEDEN             PIC X(15) OCCURS 10 TIMES.
       01 WS-ARTIKELEN          PIC X(22) OCCURS 10 TIMES.

       01 WS-SEED               PIC 9(8) VALUE 12345678.
       01 WS-R1                 PIC 9(4) VALUE 0.
       01 WS-R2                 PIC 9(4) VALUE 0.
       01 WS-R3                 PIC 9(4) VALUE 0.
       01 WS-DAG                PIC 9(2) VALUE 0.
       01 WS-MAAND              PIC 9(2) VALUE 0.

       01 WS-I                  PIC 9(4) VALUE 0.
       01 WS-J                  PIC 9(4) VALUE 0.
       01 WS-AANTAL-ORDERS      PIC 9(2) VALUE 0.
       01 WS-ORD-TELLER         PIC 9(4) VALUE 1000.
       01 WS-TIJD               PIC X(8) VALUE SPACES.

       PROCEDURE DIVISION.
           DISPLAY "=== GENEREREN VAN 100 CUSTOMERS EN ORDERS ===".

           PERFORM VUL-WS-2CIJFERS.

           MOVE "Jan"        TO WS-VOORNAMEN(1).
           MOVE "Piet"       TO WS-VOORNAMEN(2).
           MOVE "Klaas"      TO WS-VOORNAMEN(3).
           MOVE "Sanne"      TO WS-VOORNAMEN(4).
           MOVE "Lisa"       TO WS-VOORNAMEN(5).
           MOVE "Bram"       TO WS-VOORNAMEN(6).
           MOVE "Emma"       TO WS-VOORNAMEN(7).
           MOVE "Daan"       TO WS-VOORNAMEN(8).
           MOVE "Sophie"     TO WS-VOORNAMEN(9).
           MOVE "Lucas"      TO WS-VOORNAMEN(10).

           MOVE "de Vries"   TO WS-ACHTERNAMEN(1).
           MOVE "Jansen"     TO WS-ACHTERNAMEN(2).
           MOVE "Bakker"     TO WS-ACHTERNAMEN(3).
           MOVE "Visser"     TO WS-ACHTERNAMEN(4).
           MOVE "Smit"       TO WS-ACHTERNAMEN(5).
           MOVE "Meijer"     TO WS-ACHTERNAMEN(6).
           MOVE "de Boer"    TO WS-ACHTERNAMEN(7).
           MOVE "Mulder"     TO WS-ACHTERNAMEN(8).
           MOVE "de Groot"   TO WS-ACHTERNAMEN(9).
           MOVE "Bos"        TO WS-ACHTERNAMEN(10).

           MOVE "Rotterdam"  TO WS-STEDEN(1).
           MOVE "Amsterdam"  TO WS-STEDEN(2).
           MOVE "Utrecht"    TO WS-STEDEN(3).
           MOVE "Den Haag"   TO WS-STEDEN(4).
           MOVE "Eindhoven"  TO WS-STEDEN(5).
           MOVE "Groningen"  TO WS-STEDEN(6).
           MOVE "Breda"      TO WS-STEDEN(7).
           MOVE "Tilburg"    TO WS-STEDEN(8).
           MOVE "Nijmegen"   TO WS-STEDEN(9).
           MOVE "Haarlem"    TO WS-STEDEN(10).

           MOVE "Laptop Pro 15"          TO WS-ARTIKELEN(1).
           MOVE "Draadloze Muis"         TO WS-ARTIKELEN(2).
           MOVE "Mechanisch Toetsenbord" TO WS-ARTIKELEN(3).
           MOVE "27-inch 4K Monitor"     TO WS-ARTIKELEN(4).
           MOVE "USB-C Docking Station"  TO WS-ARTIKELEN(5).
           MOVE "Noise-Cancel Headset"   TO WS-ARTIKELEN(6).
           MOVE "Externe SSD 2TB"        TO WS-ARTIKELEN(7).
           MOVE "Webcam Full-HD"         TO WS-ARTIKELEN(8).
           MOVE "Ergonomische Bureausto" TO WS-ARTIKELEN(9).
           MOVE "Netwerkkabel Cat6 10m"  TO WS-ARTIKELEN(10).

           ACCEPT WS-TIJD FROM TIME.
           COMPUTE WS-SEED = FUNCTION NUMVAL(WS-TIJD) + 13579.

           OPEN OUTPUT CUST-FILE.
           OPEN OUTPUT ORDER-FILE.

           PERFORM VARYING WS-I FROM 1 BY 1 UNTIL WS-I > 100
               PERFORM NEXT-RANDOM
               COMPUTE WS-R1 = WS-SEED - ((WS-SEED / 10) * 10) + 1
               PERFORM NEXT-RANDOM
               COMPUTE WS-R2 = WS-SEED - ((WS-SEED / 10) * 10) + 1
               PERFORM NEXT-RANDOM
               COMPUTE WS-R3 = WS-SEED - ((WS-SEED / 10) * 10) + 1

               MOVE WS-I TO CUST-ID
               MOVE SPACES TO CUST-NAAM
               STRING FUNCTION TRIM(WS-VOORNAMEN(WS-R1)) DELIMITED BY SIZE
                      " " DELIMITED BY SIZE
                      FUNCTION TRIM(WS-ACHTERNAMEN(WS-R2)) DELIMITED BY SIZE
                      INTO CUST-NAAM
               END-STRING
               MOVE WS-STEDEN(WS-R3) TO CUST-STAD

               WRITE CUST-REC
                   INVALID KEY DISPLAY "Fout bij schrijven customer " WS-I
               END-WRITE

      * Genereer 2 tot 5 orders voor deze customer
               PERFORM NEXT-RANDOM
               COMPUTE WS-AANTAL-ORDERS = WS-SEED - ((WS-SEED / 4) * 4) + 2

               PERFORM VARYING WS-J FROM 1 BY 1 UNTIL WS-J > WS-AANTAL-ORDERS
                   ADD 1 TO WS-ORD-TELLER
                   PERFORM NEXT-RANDOM
                   COMPUTE WS-R1 = WS-SEED - ((WS-SEED / 10) * 10) + 1
                   COMPUTE WS-DAG = WS-SEED - ((WS-SEED / 28) * 28) + 1
                   PERFORM NEXT-RANDOM
                   COMPUTE WS-MAAND = WS-SEED - ((WS-SEED / 12) * 12) + 1

                   COMPUTE ORD-KEY = (WS-I * 10000) + WS-ORD-TELLER
                   MOVE WS-I TO ORD-CUST-ID
                   MOVE WS-ORD-TELLER TO ORD-ID

                   MOVE SPACES TO ORD-DATUM
                   STRING WS-2CIJFER-TXT(WS-DAG) "-"
                          WS-2CIJFER-TXT(WS-MAAND) "-2026"
                          DELIMITED BY SIZE
                          INTO ORD-DATUM
                   END-STRING

                   MOVE WS-ARTIKELEN(WS-R1) TO ORD-DESC
                   COMPUTE ORD-AANTAL = WS-J + 1
                   COMPUTE ORD-PRIJS = (WS-R1 * 24.50) + 9.95

                   WRITE ORDER-REC
                       INVALID KEY DISPLAY "Fout bij schrijven order " ORD-ID
                   END-WRITE
               END-PERFORM
           END-PERFORM.

           CLOSE CUST-FILE.
           CLOSE ORDER-FILE.

           DISPLAY "Klaar! 100 klanten en " WS-ORD-TELLER " orders aangemaakt.".
           STOP RUN.

       NEXT-RANDOM.
           COMPUTE WS-SEED = (WS-SEED * 1103515245) + 12345.
           IF WS-SEED < 0
               COMPUTE WS-SEED = 0 - WS-SEED
           END-IF.
           COMPUTE WS-SEED = WS-SEED / 65536.

       VUL-WS-2CIJFERS.
           MOVE "01" TO WS-2CIJFER-TXT(1).
           MOVE "02" TO WS-2CIJFER-TXT(2).
           MOVE "03" TO WS-2CIJFER-TXT(3).
           MOVE "04" TO WS-2CIJFER-TXT(4).
           MOVE "05" TO WS-2CIJFER-TXT(5).
           MOVE "06" TO WS-2CIJFER-TXT(6).
           MOVE "07" TO WS-2CIJFER-TXT(7).
           MOVE "08" TO WS-2CIJFER-TXT(8).
           MOVE "09" TO WS-2CIJFER-TXT(9).
           MOVE "10" TO WS-2CIJFER-TXT(10).
           MOVE "11" TO WS-2CIJFER-TXT(11).
           MOVE "12" TO WS-2CIJFER-TXT(12).
           MOVE "13" TO WS-2CIJFER-TXT(13).
           MOVE "14" TO WS-2CIJFER-TXT(14).
           MOVE "15" TO WS-2CIJFER-TXT(15).
           MOVE "16" TO WS-2CIJFER-TXT(16).
           MOVE "17" TO WS-2CIJFER-TXT(17).
           MOVE "18" TO WS-2CIJFER-TXT(18).
           MOVE "19" TO WS-2CIJFER-TXT(19).
           MOVE "20" TO WS-2CIJFER-TXT(20).
           MOVE "21" TO WS-2CIJFER-TXT(21).
           MOVE "22" TO WS-2CIJFER-TXT(22).
           MOVE "23" TO WS-2CIJFER-TXT(23).
           MOVE "24" TO WS-2CIJFER-TXT(24).
           MOVE "25" TO WS-2CIJFER-TXT(25).
           MOVE "26" TO WS-2CIJFER-TXT(26).
           MOVE "27" TO WS-2CIJFER-TXT(27).
           MOVE "28" TO WS-2CIJFER-TXT(28).
           MOVE "29" TO WS-2CIJFER-TXT(29).
           MOVE "30" TO WS-2CIJFER-TXT(30).
           MOVE "31" TO WS-2CIJFER-TXT(31).
