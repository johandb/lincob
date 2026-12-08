/* A Bison parser, made by GNU Bison 3.8.2.  */

/* Bison interface for Yacc-like parsers in C

   Copyright (C) 1984, 1989-1990, 2000-2015, 2018-2021 Free Software Foundation,
   Inc.

   This program is free software: you can redistribute it and/or modify
   it under the terms of the GNU General Public License as published by
   the Free Software Foundation, either version 3 of the License, or
   (at your option) any later version.

   This program is distributed in the hope that it will be useful,
   but WITHOUT ANY WARRANTY; without even the implied warranty of
   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
   GNU General Public License for more details.

   You should have received a copy of the GNU General Public License
   along with this program.  If not, see <https://www.gnu.org/licenses/>.  */

/* As a special exception, you may create a larger work that contains
   part or all of the Bison parser skeleton and distribute that work
   under terms of your choice, so long as that work isn't itself a
   parser generator using the skeleton or a modified version thereof
   as a parser skeleton.  Alternatively, if you modify or redistribute
   the parser skeleton itself, you may (at your option) remove this
   special exception, which will cause the skeleton and the resulting
   Bison output files to be licensed under the GNU General Public
   License without this special exception.

   This special exception was added by the Free Software Foundation in
   version 2.2 of Bison.  */

/* DO NOT RELY ON FEATURES THAT ARE NOT DOCUMENTED in the manual,
   especially those whose name start with YY_ or yy_.  They are
   private implementation details that can be changed or removed.  */

#ifndef YY_YY_COBOL_TAB_H_INCLUDED
# define YY_YY_COBOL_TAB_H_INCLUDED
/* Debug traces.  */
#ifndef YYDEBUG
# define YYDEBUG 0
#endif
#if YYDEBUG
extern int yydebug;
#endif

/* Token kinds.  */
#ifndef YYTOKENTYPE
# define YYTOKENTYPE
  enum yytokentype
  {
    YYEMPTY = -2,
    YYEOF = 0,                     /* "end of file"  */
    YYerror = 256,                 /* error  */
    YYUNDEF = 257,                 /* "invalid token"  */
    ENVIRONMENT = 258,             /* ENVIRONMENT  */
    INPUT_OUTPUT = 259,            /* INPUT_OUTPUT  */
    FILE_CONTROL = 260,            /* FILE_CONTROL  */
    SELECT = 261,                  /* SELECT  */
    ASSIGN = 262,                  /* ASSIGN  */
    ORGANIZATION = 263,            /* ORGANIZATION  */
    IS = 264,                      /* IS  */
    LINE = 265,                    /* LINE  */
    SEQUENTIAL = 266,              /* SEQUENTIAL  */
    FILE_KW = 267,                 /* FILE_KW  */
    FD = 268,                      /* FD  */
    OPEN = 269,                    /* OPEN  */
    OUTPUT = 270,                  /* OUTPUT  */
    EXTEND = 271,                  /* EXTEND  */
    INPUT = 272,                   /* INPUT  */
    READ = 273,                    /* READ  */
    WRITE = 274,                   /* WRITE  */
    CLOSE = 275,                   /* CLOSE  */
    AT = 276,                      /* AT  */
    END_KW = 277,                  /* END_KW  */
    NOT = 278,                     /* NOT  */
    END_READ = 279,                /* END_READ  */
    IDENTIFICATION = 280,          /* IDENTIFICATION  */
    DIVISION = 281,                /* DIVISION  */
    PROGRAM_ID = 282,              /* PROGRAM_ID  */
    DATA = 283,                    /* DATA  */
    WORKING_STORAGE = 284,         /* WORKING_STORAGE  */
    SECTION = 285,                 /* SECTION  */
    PIC = 286,                     /* PIC  */
    VALUE = 287,                   /* VALUE  */
    PROCEDURE = 288,               /* PROCEDURE  */
    DISPLAY = 289,                 /* DISPLAY  */
    MOVE = 290,                    /* MOVE  */
    TO = 291,                      /* TO  */
    ADD = 292,                     /* ADD  */
    SUBTRACT = 293,                /* SUBTRACT  */
    FROM = 294,                    /* FROM  */
    MULTIPLY = 295,                /* MULTIPLY  */
    BY = 296,                      /* BY  */
    DIVIDE = 297,                  /* DIVIDE  */
    INTO = 298,                    /* INTO  */
    GIVING = 299,                  /* GIVING  */
    WITH = 300,                    /* WITH  */
    NO = 301,                      /* NO  */
    ADVANCING = 302,               /* ADVANCING  */
    INITIALIZE = 303,              /* INITIALIZE  */
    FILLER = 304,                  /* FILLER  */
    INSPECT = 305,                 /* INSPECT  */
    TALLYING = 306,                /* TALLYING  */
    REPLACING = 307,               /* REPLACING  */
    FOR = 308,                     /* FOR  */
    ALL = 309,                     /* ALL  */
    LEADING = 310,                 /* LEADING  */
    FIRST = 311,                   /* FIRST  */
    CHARACTERS = 312,              /* CHARACTERS  */
    IF = 313,                      /* IF  */
    ELSE = 314,                    /* ELSE  */
    END_IF = 315,                  /* END_IF  */
    PERFORM = 316,                 /* PERFORM  */
    UNTIL = 317,                   /* UNTIL  */
    END_PERFORM = 318,             /* END_PERFORM  */
    SET = 319,                     /* SET  */
    REDEFINES = 320,               /* REDEFINES  */
    STOP = 321,                    /* STOP  */
    RUN = 322,                     /* RUN  */
    DOT = 323,                     /* DOT  */
    EQ = 324,                      /* EQ  */
    GT = 325,                      /* GT  */
    LT = 326,                      /* LT  */
    GE = 327,                      /* GE  */
    LE = 328,                      /* LE  */
    NE = 329,                      /* NE  */
    SIGN = 330,                    /* SIGN  */
    TRAILING = 331,                /* TRAILING  */
    SEPARATE = 332,                /* SEPARATE  */
    STRING_LITERAL = 333,          /* STRING_LITERAL  */
    IDENTIFIER = 334,              /* IDENTIFIER  */
    PIC_PATTERN = 335,             /* PIC_PATTERN  */
    DEC_LITERAL = 336,             /* DEC_LITERAL  */
    NUMBER = 337,                  /* NUMBER  */
    COMPUTE = 338,                 /* COMPUTE  */
    PLUS = 339,                    /* PLUS  */
    MINUS = 340,                   /* MINUS  */
    MUL = 341,                     /* MUL  */
    DIV = 342,                     /* DIV  */
    LPAREN = 343,                  /* LPAREN  */
    RPAREN = 344,                  /* RPAREN  */
    AND = 345,                     /* AND  */
    OR = 346,                      /* OR  */
    INDEXED = 347,                 /* INDEXED  */
    ACCESS = 348,                  /* ACCESS  */
    MODE = 349,                    /* MODE  */
    RANDOM = 350,                  /* RANDOM  */
    DYNAMIC = 351,                 /* DYNAMIC  */
    RECORD = 352,                  /* RECORD  */
    KEY = 353,                     /* KEY  */
    STATUS = 354,                  /* STATUS  */
    I_O = 355,                     /* I_O  */
    INVALID = 356,                 /* INVALID  */
    NEXT = 357,                    /* NEXT  */
    REWRITE = 358,                 /* REWRITE  */
    DELETE = 359,                  /* DELETE  */
    START = 360,                   /* START  */
    END_WRITE = 361,               /* END_WRITE  */
    END_REWRITE = 362,             /* END_REWRITE  */
    END_DELETE = 363,              /* END_DELETE  */
    END_START = 364,               /* END_START  */
    SCREEN = 365,                  /* SCREEN  */
    BLANK = 366,                   /* BLANK  */
    COLUMN = 367,                  /* COLUMN  */
    USING = 368,                   /* USING  */
    ACCEPT = 369,                  /* ACCEPT  */
    FOREGROUND_COLOR = 370,        /* FOREGROUND_COLOR  */
    BACKGROUND_COLOR = 371,        /* BACKGROUND_COLOR  */
    BOX = 372,                     /* BOX  */
    WIDTH = 373,                   /* WIDTH  */
    HEIGHT = 374,                  /* HEIGHT  */
    EVALUATE = 375,                /* EVALUATE  */
    WHEN = 376,                    /* WHEN  */
    OTHER = 377,                   /* OTHER  */
    TRUE_KW = 378,                 /* TRUE_KW  */
    END_EVALUATE = 379,            /* END_EVALUATE  */
    SPACES_KW = 380,               /* SPACES_KW  */
    ZEROS_KW = 381,                /* ZEROS_KW  */
    OCCURS = 382,                  /* OCCURS  */
    TIMES = 383,                   /* TIMES  */
    VARYING = 384,                 /* VARYING  */
    STRING_KW = 385,               /* STRING_KW  */
    UNSTRING_KW = 386,             /* UNSTRING_KW  */
    DELIMITED = 387,               /* DELIMITED  */
    SIZE_KW = 388,                 /* SIZE_KW  */
    END_STRING = 389,              /* END_STRING  */
    END_UNSTRING = 390,            /* END_UNSTRING  */
    LINKAGE = 391,                 /* LINKAGE  */
    CALL = 392,                    /* CALL  */
    REFERENCE = 393,               /* REFERENCE  */
    CONTENT = 394,                 /* CONTENT  */
    EXIT_KW = 395,                 /* EXIT_KW  */
    PROGRAM_KW = 396,              /* PROGRAM_KW  */
    GOBACK = 397,                  /* GOBACK  */
    DATE_KW = 398,                 /* DATE_KW  */
    YYYYMMDD_KW = 399,             /* YYYYMMDD_KW  */
    TIME_KW = 400,                 /* TIME_KW  */
    DAY_OF_WEEK_KW = 401,          /* DAY_OF_WEEK_KW  */
    SEARCH = 402,                  /* SEARCH  */
    END_SEARCH = 403,              /* END_SEARCH  */
    UP = 404,                      /* UP  */
    DOWN = 405                     /* DOWN  */
  };
  typedef enum yytokentype yytoken_kind_t;
#endif

/* Value type.  */
#if ! defined YYSTYPE && ! defined YYSTYPE_IS_DECLARED
union YYSTYPE
{
#line 63 "cobol.y"

    char *str;
    int num;
    ASTNode *node;
    ExprNode *expr;
    Condition *cond;
    Condition simple_cond;
    struct {
        int sign_separate;
        int occurs_cnt;
        char *idx_var;
        int has_val;
        int is_dec;
        int num_val;
        char *str_val;
    } var_attrs;
    struct {
        int is_indexed;
        int access_mode;   /* 0 = sequential, 1 = random, 2 = dynamic */
        char key_name[64];
        char status_name[64];
    } file_opts;
    struct { 
        int fg; 
        int bg; 
    } scr_colors;
    WhenBranch *when_branch;
    int occurs_cnt;

    VarRef var_ref;
    CallArg *call_arg;
    DisplayItem *disp_item;

    StringPart *str_part;
    UnstringTarget *unstr_target;
    struct { 
        int dtype; 
        char *dstr; 
    } str_delim;

#line 255 "cobol.tab.h"

};
typedef union YYSTYPE YYSTYPE;
# define YYSTYPE_IS_TRIVIAL 1
# define YYSTYPE_IS_DECLARED 1
#endif


extern YYSTYPE yylval;


int yyparse (void);


#endif /* !YY_YY_COBOL_TAB_H_INCLUDED  */
