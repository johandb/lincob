%{
#include "ast.h"
#include "cobol.tab.h"
#include <string.h>
#include <stdlib.h>
%}

%option caseless noyywrap nounput noinput yylineno
%x ID_COMMENT

%%
"AUTHOR"            { BEGIN(ID_COMMENT); return AUTHOR_KW; }
"INSTALLATION"      { BEGIN(ID_COMMENT); return INSTALLATION_KW; }
"DATE-WRITTEN"      { BEGIN(ID_COMMENT); return DATE_WRITTEN_KW; }
"DATE-COMPILED"     { BEGIN(ID_COMMENT); return DATE_COMPILED_KW; }
<ID_COMMENT>[^\.\n]+ { /* Negeer vrije metadata-tekst */ }
<ID_COMMENT>\n      { /* Houd regelnummers synchroon */ }
<ID_COMMENT>"."     { BEGIN(INITIAL); return DOT; }

"CONFIGURATION"     { return CONFIGURATION; }
"SOURCE-COMPUTER"   { return SOURCE_COMPUTER; }
"OBJECT-COMPUTER"   { return OBJECT_COMPUTER; }

"SCREEN"            { return SCREEN; }
"BLANK"             { return BLANK; }
"COLUMN"|"COL"      { return COLUMN; }
"USING"             { return USING; }
"ACCEPT"            { return ACCEPT; }
"COMMAND-LINE"      { return COMMAND_LINE_KW; }
"FOREGROUND-COLOR"  { return FOREGROUND_COLOR; }
"BACKGROUND-COLOR"  { return BACKGROUND_COLOR; }
"REVERSE-VIDEO"     { return REVERSE_VIDEO; }
"BOX"               { return BOX; }
"HLINE"             { return HLINE; }    
"WIDTH"             { return WIDTH; }
"HEIGHT"            { return HEIGHT; }
"HIGHLIGHT"         { return HIGHLIGHT; }
"BLINK"             { return BLINK; }
"SECURE"            { return SECURE; }
"AUTO"|"AUTO-SKIP"  { return AUTO_SKIP; }

"ENVIRONMENT"       { return ENVIRONMENT; }
"INPUT-OUTPUT"      { return INPUT_OUTPUT; }
"FILE-CONTROL"      { return FILE_CONTROL; }
"SELECT"            { return SELECT; }
"ASSIGN"            { return ASSIGN; }
"ORGANIZATION"      { return ORGANIZATION; }
"IS"                { return IS; }
"LINE"              { return LINE; }
"SEQUENTIAL"        { return SEQUENTIAL; }
"FILE"              { return FILE_KW; }
"FD"                { return FD; }
"OPEN"              { return OPEN; }
"OUTPUT"            { return OUTPUT; }
"EXTEND"            { return EXTEND; }
"INPUT"             { return INPUT; }
"READ"              { return READ; }
"WRITE"             { return WRITE; }
"CLOSE"             { return CLOSE; }
"AT"                { return AT; }
"END"               { return END_KW; }
"NOT"               { return NOT; }
"END-READ"          { return END_READ; }
"INDEXED"           { return INDEXED; }
"ACCESS"            { return ACCESS; }
"MODE"              { return MODE; }
"RANDOM"            { return RANDOM; }
"DYNAMIC"           { return DYNAMIC; }
"RECORD"            { return RECORD; }
"KEY"               { return KEY; }
"STATUS"            { return STATUS; }
"I-O"               { return I_O; }
"INVALID"           { return INVALID; }
"ALTERNATE"         { return ALTERNATE; }
"DUPLICATES"        { return DUPLICATES; }
"NEXT"              { return NEXT; }
"PREVIOUS"          { return PREVIOUS; }
"REWRITE"           { return REWRITE; }
"DELETE"            { return DELETE; }
"START"             { return START; }
"END-WRITE"         { return END_WRITE; }
"END-REWRITE"       { return END_REWRITE; }
"END-DELETE"        { return END_DELETE; }
"END-START"         { return END_START; }

"IDENTIFICATION"    { return IDENTIFICATION; }
"DIVISION"          { return DIVISION; }
"PROGRAM-ID"        { return PROGRAM_ID; }
"DATA"              { return DATA; }
"WORKING-STORAGE"   { return WORKING_STORAGE; }
"SECTION"           { return SECTION; }
"PIC"|"PICTURE"     { return PIC; }
"VALUE"             { return VALUE; }
"PROCEDURE"         { return PROCEDURE; }
"DISPLAY"           { return DISPLAY; }
"WITH"              { return WITH; }
"NO"                { return NO; }
"CONTINUE"          { return CONTINUE_KW; }
"ADVANCING"         { return ADVANCING; }
"MOVE"              { return MOVE; }
"INITIALIZE"        { return INITIALIZE; }
"TO"                { return TO; }
"ADD"               { return ADD; }
"SUBTRACT"          { return SUBTRACT; }
"FROM"              { return FROM; }
"MULTIPLY"          { return MULTIPLY; }
"BY"                { return BY; }
"DIVIDE"            { return DIVIDE; }
"INTO"              { return INTO; }
"GIVING"            { return GIVING; }
"IF"                { return IF; }
"THEN"              { /* Optioneel in COBOL, mag genegeerd worden */ }
"ELSE"              { return ELSE; }
"END-IF"            { return END_IF; }
"AND"               { return AND; }
"OR"                { return OR; }
"PERFORM"           { return PERFORM; }
"UNTIL"             { return UNTIL; }
"END-PERFORM"       { return END_PERFORM; }
"STOP"              { return STOP; }
"RUN"               { return RUN; }
"COMPUTE"           { return COMPUTE; }
"EVALUATE"          { return EVALUATE; }
"WHEN"              { return WHEN; }
"OTHER"             { return OTHER; }
"TRUE"              { return TRUE_KW; }
"END-EVALUATE"      { return END_EVALUATE; }
"REDEFINES"         { return REDEFINES; }
"SEARCH"            { return SEARCH; }
"END-SEARCH"        { return END_SEARCH; }
"UP"                { return UP; }
"DOWN"              { return DOWN; }

"FILLER"            { return FILLER; }
"OCCURS"            { return OCCURS; }
"TIMES"             { return TIMES; }
"VARYING"           { return VARYING; }
"SET"               { return SET; }

"DATE"              { return DATE_KW; }
"YYYYMMDD"          { return YYYYMMDD_KW; }
"TIME"              { return TIME_KW; }
"DAY-OF-WEEK"       { return DAY_OF_WEEK_KW; }

"INSPECT"           { return INSPECT; }
"TALLYING"          { return TALLYING; }
"REPLACING"         { return REPLACING; }
"FOR"               { return FOR; }
"ALL"               { return ALL; }
"LEADING"           { return LEADING; }
"TRAILING"          { return TRAILING; }
"FIRST"             { return FIRST; }
"CHARACTERS"        { return CHARACTERS; }
"SIGN"              { return SIGN; }
"SEPARATE"          { return SEPARATE; }
"CHARACTER"         { /* Optioneel in SIGN IS LEADING SEPARATE CHARACTER */ }

"LINKAGE"           { return LINKAGE; }
"CALL"              { return CALL; }
"REFERENCE"         { return REFERENCE; }
"CONTENT"           { return CONTENT; }
"EXIT"              { return EXIT_KW; }
"PROGRAM"           { return PROGRAM_KW; }
"PARAGRAPH"         { return PARAGRAPH_KW; }
"GOBACK"            { return GOBACK; }

"STRING"            { return STRING_KW; }
"UNSTRING"          { return UNSTRING_KW; }
"DELIMITED"         { return DELIMITED; }
"SIZE"              { return SIZE_KW; }
"END-STRING"        { return END_STRING; }
"END-UNSTRING"      { return END_UNSTRING; }

"FUNCTION"          { return FUNCTION_KW; }
"LENGTH"            { return LENGTH_KW; }
"OF"                { /* Optioneel koppelwoord, mag genegeerd worden */ }

">="                { return GE; }
"<="                { return LE; }
"<>"|"!="           { return NE; }
"="                 { return EQ; }
">"                 { return GT; }
"<"                 { return LT; }

\"[^\"]*\"          { yylval.str = strdup(yytext); return STRING_LITERAL; }
-?[0-9]+\.[0-9]+    { yylval.str = strdup(yytext); return DEC_LITERAL; }
-?[0-9]+            { yylval.num = atoi(yytext); return NUMBER; }

"+"                 { return PLUS; }
"-"                 { return MINUS; }
"*"                 { return MUL; }
"/"                 { return DIV; }
"("                 { return LPAREN; }
")"                 { return RPAREN; }
":"                 { return COLON; }

"SPACES"|"SPACE"            { return SPACES_KW; }
"ZEROS"|"ZEROES"|"ZERO"     { return ZEROS_KW; }
"NUMERIC"                   { return NUMERIC_KW; }
"QUOTE"|"QUOTES"            { yylval.str = strdup("\"\\\"\""); return STRING_LITERAL; }
"LOW-VALUE"     |
"LOW-VALUES"    { return LOW_VALUES; }
"HIGH-VALUE"    |
"HIGH-VALUES"   { return HIGH_VALUES; }


S?[9XZ](\([0-9]+\)|[9XZ])*(\.[9Z](\([0-9]+\)|[9Z])*)?(V9(\([0-9]+\)|9*))? { 
    yylval.str = strdup(yytext); 
    return PIC_PATTERN; 
}
[A-Z0-9-]+          { yylval.str = strdup(yytext); return IDENTIFIER; }

"."                 { return DOT; }
[ \t\r\n]+          { /* Negeer witruimte */ }
.                   { printf("Onbekend teken: %s\n", yytext); }

%%
