CC = gcc
CFLAGS = -Wall -Wextra -g
LEX = flex
YACC = bison

TARGET = cobolc
OBJS = cobol.tab.o lex.yy.o preproc.o ast.o symtab.o cobol_btree.o

# Standaard doel: bouw de compiler
all: $(TARGET)

# Link alle objectbestanden tot de uiteindelijke compiler
$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJS)

# Genereer de parser (cobol.tab.c en cobol.tab.h) met Bison
cobol.tab.c cobol.tab.h: cobol.y
	$(YACC) -d cobol.y

# Genereer de lexer (lex.yy.c) met Flex, afhankelijk van de Bison header
lex.yy.c: cobol.l cobol.tab.h
	$(LEX) cobol.l

# Compileer alle C-bestanden naar objectbestanden (.o)
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

test: testhello testdec	testklant testread testsign testall testindex testindexall

testhello: $(TARGET) testhello.cob
	./$(TARGET) testhello.cob
	$(CC) $(CFLAGS) output.c -o testhello

testdec: $(TARGET) testdec.cob
	./$(TARGET) testdec.cob
	$(CC) $(CFLAGS) output.c -o testdec

testklant: $(TARGET) testklant.cob
	./$(TARGET) testklant.cob
	$(CC) $(CFLAGS) output.c -o testklant

testread: $(TARGET) testread.cob
	./$(TARGET) testread.cob
	$(CC) $(CFLAGS) output.c -o testread

testsign: $(TARGET) testsign.cob
	./$(TARGET) testsign.cob
	$(CC) $(CFLAGS) output.c -o testsign

testall: $(TARGET) testall.cob
	./$(TARGET) testall.cob
	$(CC) $(CFLAGS) output.c -o testall

testindex: $(TARGET) testindex.cob cobol_btree.c
	./$(TARGET) testindex.cob
	$(CC) $(CFLAGS) output.c cobol_btree.c -o testindex

testindexall: $(TARGET) testindexall.cob cobol_btree.c
	./$(TARGET) testindexall.cob
	$(CC) $(CFLAGS) output.c cobol_btree.c -o testindexall

clean:
	rm -f $(TARGET) $(OBJS) cobol.tab.c cobol.tab.h lex.yy.c output.c testhello testdec testklant testsign testread uitvoer.txt testall testindex testindexall

.PHONY: all test clean

