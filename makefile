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

clean:
	rm -f $(TARGET) $(OBJS) cobol_screen.o cobol.tab.c cobol.tab.h lex.yy.c output.c testhello \
	testdec testklant testsign testread uitvoer.txt testall testindex testindexall testsubprog \
	testform testoccurs teststring testoverzicht testcopy testinspect testdate testaccept \
	testfilestatus testmainprog testfiller testlevel88 testif testredefines testsearch testmaster

.PHONY: all test clean
