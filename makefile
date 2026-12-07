CC = gcc
CFLAGS = -Wall -Wextra -g
LDFLAGS = -lncurses
RUNTIME = cobol_screen.c
LEX = flex
YACC = bison

TARGET = cobolc-bin
OBJS = cobol.tab.o lex.yy.o preproc.o ast.o symtab.o cobol_btree.o

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJS)

cobol.tab.c cobol.tab.h: cobol.y
	$(YACC) -d cobol.y

lex.yy.c: cobol.l cobol.tab.h
	$(LEX) cobol.l

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

test: testhello testdec testklant testread testsign testall testindex testindexall testform

testhello: $(TARGET) testhello.cob $(RUNTIME)
	./$(TARGET) testhello.cob
	$(CC) $(CFLAGS) output.c $(RUNTIME) -o testhello $(LDFLAGS)

testdec: $(TARGET) testdec.cob $(RUNTIME)
	./$(TARGET) testdec.cob
	$(CC) $(CFLAGS) output.c $(RUNTIME) -o testdec $(LDFLAGS)

testklant: $(TARGET) testklant.cob $(RUNTIME)
	./$(TARGET) testklant.cob
	$(CC) $(CFLAGS) output.c $(RUNTIME) -o testklant $(LDFLAGS)

testread: $(TARGET) testread.cob $(RUNTIME)
	./$(TARGET) testread.cob
	$(CC) $(CFLAGS) output.c $(RUNTIME) -o testread $(LDFLAGS)

testsign: $(TARGET) testsign.cob $(RUNTIME)
	./$(TARGET) testsign.cob
	$(CC) $(CFLAGS) output.c $(RUNTIME) -o testsign $(LDFLAGS)

testall: $(TARGET) testall.cob $(RUNTIME)
	./$(TARGET) testall.cob
	$(CC) $(CFLAGS) output.c $(RUNTIME) -o testall $(LDFLAGS)

testindex: $(TARGET) testindex.cob cobol_btree.c $(RUNTIME)
	./$(TARGET) testindex.cob
	$(CC) $(CFLAGS) output.c cobol_btree.c $(RUNTIME) -o testindex $(LDFLAGS)

testindexall: $(TARGET) testindexall.cob cobol_btree.c $(RUNTIME)
	./$(TARGET) testindexall.cob
	$(CC) $(CFLAGS) output.c cobol_btree.c $(RUNTIME) -o testindexall $(LDFLAGS)

testform: $(TARGET) testform.cob $(RUNTIME)
	./$(TARGET) testform.cob
	$(CC) $(CFLAGS) output.c $(RUNTIME) -o testform $(LDFLAGS)

clean:
	rm -f $(TARGET) $(OBJS) cobol_screen.o cobol.tab.c cobol.tab.h lex.yy.c output.c testhello testdec testklant testsign testread uitvoer.txt testall testindex testindexall testform

.PHONY: all test clean
