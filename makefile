CC = gcc
CFLAGS = -Wall -Wextra -g
LEX = flex
YACC = bison

TARGET = lincob-bin
WRAPPER = lincob
PREFIX = /usr/local/bin

OBJS = cobol.tab.o lex.yy.o ast.o symtab.o preproc.o
RUNTIME_OBJS = cobol_screen.o

all: $(TARGET) $(RUNTIME_OBJS)
	@chmod +x $(WRAPPER) 2>/dev/null || true

cobol_screen.o: cobol_screen.c cobol_screen.h
	$(CC) $(CFLAGS) -c cobol_screen.c -o cobol_screen.o

$(TARGET): $(OBJS) $(RUNTIME_OBJS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJS) $(RUNTIME_OBJS) -lncurses

cobol.tab.c cobol.tab.h: cobol.y
	$(YACC) -d cobol.y

lex.yy.c: cobol.l cobol.tab.h
	$(LEX) cobol.l

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

install: all
	install -d $(PREFIX)
	install -m 755 $(TARGET) $(PREFIX)/$(TARGET)
	install -m 755 $(WRAPPER) $(PREFIX)/$(WRAPPER)

clean:
	rm -f $(TARGET) $(OBJS) $(RUNTIME_OBJS) cobol.tab.c cobol.tab.h lex.yy.c output.c *.gen.c screen_editor crud_gen

.PHONY: all install clean
