/* A Bison parser, made by GNU Bison 3.8.2.  */

/* Bison implementation for Yacc-like parsers in C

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

/* C LALR(1) parser skeleton written by Richard Stallman, by
   simplifying the original so-called "semantic" parser.  */

/* DO NOT RELY ON FEATURES THAT ARE NOT DOCUMENTED in the manual,
   especially those whose name start with YY_ or yy_.  They are
   private implementation details that can be changed or removed.  */

/* All symbols defined below should begin with yy or YY, to avoid
   infringing on user name space.  This should be done even for local
   variables, as they might otherwise be expanded by user macros.
   There are some unavoidable exceptions within include files to
   define necessary library symbols; they are noted "INFRINGES ON
   USER NAME SPACE" below.  */

/* Identify Bison output, and Bison version.  */
#define YYBISON 30802

/* Bison version string.  */
#define YYBISON_VERSION "3.8.2"

/* Skeleton name.  */
#define YYSKELETON_NAME "yacc.c"

/* Pure parsers.  */
#define YYPURE 0

/* Push parsers.  */
#define YYPUSH 0

/* Pull parsers.  */
#define YYPULL 1




/* First part of user prologue.  */
#line 1 "cobol.y"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stddef.h>

#include "ast.h"
#include "symtab.h"
#include "cobol_btree.h"

extern int yylex();
extern FILE *yyin;
extern int yylineno;
extern char *yytext;

FILE* preprocess_cobol(const char *input_filename);
void yyerror(const char *s);
FILE *out;
char current_01_record[64] = "";
char struct_init_buf[2048] = "";
int struct_init_count = 0;
int parse_failed = 0;
char last_declared_var[64] = "";

ScreenEntry *current_screen = NULL;

static void flush_current_01_record(void) {
    if (current_01_record[0] != '\0') {
        char prev_c[64];
        to_c_name(current_01_record, prev_c);
        if (struct_init_count > 0) {
            fprintf(out, "} %s = { %s };\n", prev_c, struct_init_buf);
        } else {
            fprintf(out, "} %s;\n", prev_c);
        }
        current_01_record[0] = '\0';
        struct_init_buf[0] = '\0';
        struct_init_count = 0;
    }
}

static void append_struct_init(const char *val_str) {
    if (struct_init_count > 0) {
        strncat(struct_init_buf, ", ", sizeof(struct_init_buf) - strlen(struct_init_buf) - 1);
    }
    strncat(struct_init_buf, val_str, sizeof(struct_init_buf) - strlen(struct_init_buf) - 1);
    struct_init_count++;
}

static int filler_counter = 0;

static char* next_filler_name(void) {
    char buf[32];
    snprintf(buf, sizeof(buf), "FILLER-%d", ++filler_counter);
    return strdup(buf);
}


#line 131 "cobol.tab.c"

# ifndef YY_CAST
#  ifdef __cplusplus
#   define YY_CAST(Type, Val) static_cast<Type> (Val)
#   define YY_REINTERPRET_CAST(Type, Val) reinterpret_cast<Type> (Val)
#  else
#   define YY_CAST(Type, Val) ((Type) (Val))
#   define YY_REINTERPRET_CAST(Type, Val) ((Type) (Val))
#  endif
# endif
# ifndef YY_NULLPTR
#  if defined __cplusplus
#   if 201103L <= __cplusplus
#    define YY_NULLPTR nullptr
#   else
#    define YY_NULLPTR 0
#   endif
#  else
#   define YY_NULLPTR ((void*)0)
#  endif
# endif

#include "cobol.tab.h"
/* Symbol kind.  */
enum yysymbol_kind_t
{
  YYSYMBOL_YYEMPTY = -2,
  YYSYMBOL_YYEOF = 0,                      /* "end of file"  */
  YYSYMBOL_YYerror = 1,                    /* error  */
  YYSYMBOL_YYUNDEF = 2,                    /* "invalid token"  */
  YYSYMBOL_ENVIRONMENT = 3,                /* ENVIRONMENT  */
  YYSYMBOL_INPUT_OUTPUT = 4,               /* INPUT_OUTPUT  */
  YYSYMBOL_FILE_CONTROL = 5,               /* FILE_CONTROL  */
  YYSYMBOL_SELECT = 6,                     /* SELECT  */
  YYSYMBOL_ASSIGN = 7,                     /* ASSIGN  */
  YYSYMBOL_ORGANIZATION = 8,               /* ORGANIZATION  */
  YYSYMBOL_IS = 9,                         /* IS  */
  YYSYMBOL_LINE = 10,                      /* LINE  */
  YYSYMBOL_SEQUENTIAL = 11,                /* SEQUENTIAL  */
  YYSYMBOL_FILE_KW = 12,                   /* FILE_KW  */
  YYSYMBOL_FD = 13,                        /* FD  */
  YYSYMBOL_OPEN = 14,                      /* OPEN  */
  YYSYMBOL_OUTPUT = 15,                    /* OUTPUT  */
  YYSYMBOL_EXTEND = 16,                    /* EXTEND  */
  YYSYMBOL_INPUT = 17,                     /* INPUT  */
  YYSYMBOL_READ = 18,                      /* READ  */
  YYSYMBOL_WRITE = 19,                     /* WRITE  */
  YYSYMBOL_CLOSE = 20,                     /* CLOSE  */
  YYSYMBOL_AT = 21,                        /* AT  */
  YYSYMBOL_END_KW = 22,                    /* END_KW  */
  YYSYMBOL_NOT = 23,                       /* NOT  */
  YYSYMBOL_END_READ = 24,                  /* END_READ  */
  YYSYMBOL_IDENTIFICATION = 25,            /* IDENTIFICATION  */
  YYSYMBOL_DIVISION = 26,                  /* DIVISION  */
  YYSYMBOL_PROGRAM_ID = 27,                /* PROGRAM_ID  */
  YYSYMBOL_DATA = 28,                      /* DATA  */
  YYSYMBOL_WORKING_STORAGE = 29,           /* WORKING_STORAGE  */
  YYSYMBOL_SECTION = 30,                   /* SECTION  */
  YYSYMBOL_PIC = 31,                       /* PIC  */
  YYSYMBOL_VALUE = 32,                     /* VALUE  */
  YYSYMBOL_PROCEDURE = 33,                 /* PROCEDURE  */
  YYSYMBOL_DISPLAY = 34,                   /* DISPLAY  */
  YYSYMBOL_MOVE = 35,                      /* MOVE  */
  YYSYMBOL_TO = 36,                        /* TO  */
  YYSYMBOL_ADD = 37,                       /* ADD  */
  YYSYMBOL_SUBTRACT = 38,                  /* SUBTRACT  */
  YYSYMBOL_FROM = 39,                      /* FROM  */
  YYSYMBOL_MULTIPLY = 40,                  /* MULTIPLY  */
  YYSYMBOL_BY = 41,                        /* BY  */
  YYSYMBOL_DIVIDE = 42,                    /* DIVIDE  */
  YYSYMBOL_INTO = 43,                      /* INTO  */
  YYSYMBOL_GIVING = 44,                    /* GIVING  */
  YYSYMBOL_WITH = 45,                      /* WITH  */
  YYSYMBOL_NO = 46,                        /* NO  */
  YYSYMBOL_ADVANCING = 47,                 /* ADVANCING  */
  YYSYMBOL_INITIALIZE = 48,                /* INITIALIZE  */
  YYSYMBOL_FILLER = 49,                    /* FILLER  */
  YYSYMBOL_INSPECT = 50,                   /* INSPECT  */
  YYSYMBOL_TALLYING = 51,                  /* TALLYING  */
  YYSYMBOL_REPLACING = 52,                 /* REPLACING  */
  YYSYMBOL_FOR = 53,                       /* FOR  */
  YYSYMBOL_ALL = 54,                       /* ALL  */
  YYSYMBOL_LEADING = 55,                   /* LEADING  */
  YYSYMBOL_FIRST = 56,                     /* FIRST  */
  YYSYMBOL_CHARACTERS = 57,                /* CHARACTERS  */
  YYSYMBOL_IF = 58,                        /* IF  */
  YYSYMBOL_ELSE = 59,                      /* ELSE  */
  YYSYMBOL_END_IF = 60,                    /* END_IF  */
  YYSYMBOL_PERFORM = 61,                   /* PERFORM  */
  YYSYMBOL_UNTIL = 62,                     /* UNTIL  */
  YYSYMBOL_END_PERFORM = 63,               /* END_PERFORM  */
  YYSYMBOL_SET = 64,                       /* SET  */
  YYSYMBOL_REDEFINES = 65,                 /* REDEFINES  */
  YYSYMBOL_STOP = 66,                      /* STOP  */
  YYSYMBOL_RUN = 67,                       /* RUN  */
  YYSYMBOL_DOT = 68,                       /* DOT  */
  YYSYMBOL_EQ = 69,                        /* EQ  */
  YYSYMBOL_GT = 70,                        /* GT  */
  YYSYMBOL_LT = 71,                        /* LT  */
  YYSYMBOL_GE = 72,                        /* GE  */
  YYSYMBOL_LE = 73,                        /* LE  */
  YYSYMBOL_NE = 74,                        /* NE  */
  YYSYMBOL_SIGN = 75,                      /* SIGN  */
  YYSYMBOL_TRAILING = 76,                  /* TRAILING  */
  YYSYMBOL_SEPARATE = 77,                  /* SEPARATE  */
  YYSYMBOL_STRING_LITERAL = 78,            /* STRING_LITERAL  */
  YYSYMBOL_IDENTIFIER = 79,                /* IDENTIFIER  */
  YYSYMBOL_PIC_PATTERN = 80,               /* PIC_PATTERN  */
  YYSYMBOL_DEC_LITERAL = 81,               /* DEC_LITERAL  */
  YYSYMBOL_NUMBER = 82,                    /* NUMBER  */
  YYSYMBOL_COMPUTE = 83,                   /* COMPUTE  */
  YYSYMBOL_PLUS = 84,                      /* PLUS  */
  YYSYMBOL_MINUS = 85,                     /* MINUS  */
  YYSYMBOL_MUL = 86,                       /* MUL  */
  YYSYMBOL_DIV = 87,                       /* DIV  */
  YYSYMBOL_LPAREN = 88,                    /* LPAREN  */
  YYSYMBOL_RPAREN = 89,                    /* RPAREN  */
  YYSYMBOL_AND = 90,                       /* AND  */
  YYSYMBOL_OR = 91,                        /* OR  */
  YYSYMBOL_INDEXED = 92,                   /* INDEXED  */
  YYSYMBOL_ACCESS = 93,                    /* ACCESS  */
  YYSYMBOL_MODE = 94,                      /* MODE  */
  YYSYMBOL_RANDOM = 95,                    /* RANDOM  */
  YYSYMBOL_DYNAMIC = 96,                   /* DYNAMIC  */
  YYSYMBOL_RECORD = 97,                    /* RECORD  */
  YYSYMBOL_KEY = 98,                       /* KEY  */
  YYSYMBOL_STATUS = 99,                    /* STATUS  */
  YYSYMBOL_I_O = 100,                      /* I_O  */
  YYSYMBOL_INVALID = 101,                  /* INVALID  */
  YYSYMBOL_NEXT = 102,                     /* NEXT  */
  YYSYMBOL_REWRITE = 103,                  /* REWRITE  */
  YYSYMBOL_DELETE = 104,                   /* DELETE  */
  YYSYMBOL_START = 105,                    /* START  */
  YYSYMBOL_END_WRITE = 106,                /* END_WRITE  */
  YYSYMBOL_END_REWRITE = 107,              /* END_REWRITE  */
  YYSYMBOL_END_DELETE = 108,               /* END_DELETE  */
  YYSYMBOL_END_START = 109,                /* END_START  */
  YYSYMBOL_SCREEN = 110,                   /* SCREEN  */
  YYSYMBOL_BLANK = 111,                    /* BLANK  */
  YYSYMBOL_COLUMN = 112,                   /* COLUMN  */
  YYSYMBOL_USING = 113,                    /* USING  */
  YYSYMBOL_ACCEPT = 114,                   /* ACCEPT  */
  YYSYMBOL_FOREGROUND_COLOR = 115,         /* FOREGROUND_COLOR  */
  YYSYMBOL_BACKGROUND_COLOR = 116,         /* BACKGROUND_COLOR  */
  YYSYMBOL_BOX = 117,                      /* BOX  */
  YYSYMBOL_WIDTH = 118,                    /* WIDTH  */
  YYSYMBOL_HEIGHT = 119,                   /* HEIGHT  */
  YYSYMBOL_EVALUATE = 120,                 /* EVALUATE  */
  YYSYMBOL_WHEN = 121,                     /* WHEN  */
  YYSYMBOL_OTHER = 122,                    /* OTHER  */
  YYSYMBOL_TRUE_KW = 123,                  /* TRUE_KW  */
  YYSYMBOL_END_EVALUATE = 124,             /* END_EVALUATE  */
  YYSYMBOL_SPACES_KW = 125,                /* SPACES_KW  */
  YYSYMBOL_ZEROS_KW = 126,                 /* ZEROS_KW  */
  YYSYMBOL_OCCURS = 127,                   /* OCCURS  */
  YYSYMBOL_TIMES = 128,                    /* TIMES  */
  YYSYMBOL_VARYING = 129,                  /* VARYING  */
  YYSYMBOL_STRING_KW = 130,                /* STRING_KW  */
  YYSYMBOL_UNSTRING_KW = 131,              /* UNSTRING_KW  */
  YYSYMBOL_DELIMITED = 132,                /* DELIMITED  */
  YYSYMBOL_SIZE_KW = 133,                  /* SIZE_KW  */
  YYSYMBOL_END_STRING = 134,               /* END_STRING  */
  YYSYMBOL_END_UNSTRING = 135,             /* END_UNSTRING  */
  YYSYMBOL_LINKAGE = 136,                  /* LINKAGE  */
  YYSYMBOL_CALL = 137,                     /* CALL  */
  YYSYMBOL_REFERENCE = 138,                /* REFERENCE  */
  YYSYMBOL_CONTENT = 139,                  /* CONTENT  */
  YYSYMBOL_EXIT_KW = 140,                  /* EXIT_KW  */
  YYSYMBOL_PROGRAM_KW = 141,               /* PROGRAM_KW  */
  YYSYMBOL_GOBACK = 142,                   /* GOBACK  */
  YYSYMBOL_DATE_KW = 143,                  /* DATE_KW  */
  YYSYMBOL_YYYYMMDD_KW = 144,              /* YYYYMMDD_KW  */
  YYSYMBOL_TIME_KW = 145,                  /* TIME_KW  */
  YYSYMBOL_DAY_OF_WEEK_KW = 146,           /* DAY_OF_WEEK_KW  */
  YYSYMBOL_SEARCH = 147,                   /* SEARCH  */
  YYSYMBOL_END_SEARCH = 148,               /* END_SEARCH  */
  YYSYMBOL_UP = 149,                       /* UP  */
  YYSYMBOL_DOWN = 150,                     /* DOWN  */
  YYSYMBOL_YYACCEPT = 151,                 /* $accept  */
  YYSYMBOL_program = 152,                  /* program  */
  YYSYMBOL_id_division = 153,              /* id_division  */
  YYSYMBOL_env_division = 154,             /* env_division  */
  YYSYMBOL_file_controls = 155,            /* file_controls  */
  YYSYMBOL_file_control = 156,             /* file_control  */
  YYSYMBOL_file_clauses = 157,             /* file_clauses  */
  YYSYMBOL_opt_is = 158,                   /* opt_is  */
  YYSYMBOL_opt_mode = 159,                 /* opt_mode  */
  YYSYMBOL_opt_file = 160,                 /* opt_file  */
  YYSYMBOL_opt_access_mode = 161,          /* opt_access_mode  */
  YYSYMBOL_data_division = 162,            /* data_division  */
  YYSYMBOL_linkage_section = 163,          /* linkage_section  */
  YYSYMBOL_linkage_declarations = 164,     /* linkage_declarations  */
  YYSYMBOL_linkage_decl = 165,             /* linkage_decl  */
  YYSYMBOL_screen_section = 166,           /* screen_section  */
  YYSYMBOL_screen_entries = 167,           /* screen_entries  */
  YYSYMBOL_screen_header = 168,            /* screen_header  */
  YYSYMBOL_opt_colors = 169,               /* opt_colors  */
  YYSYMBOL_screen_item = 170,              /* screen_item  */
  YYSYMBOL_file_section = 171,             /* file_section  */
  YYSYMBOL_fd_entries = 172,               /* fd_entries  */
  YYSYMBOL_fd_entry = 173,                 /* fd_entry  */
  YYSYMBOL_174_1 = 174,                    /* $@1  */
  YYSYMBOL_field_name = 175,               /* field_name  */
  YYSYMBOL_opt_sign = 176,                 /* opt_sign  */
  YYSYMBOL_sub_fields = 177,               /* sub_fields  */
  YYSYMBOL_sub_field = 178,                /* sub_field  */
  YYSYMBOL_working_storage = 179,          /* working_storage  */
  YYSYMBOL_var_declarations = 180,         /* var_declarations  */
  YYSYMBOL_opt_occurs = 181,               /* opt_occurs  */
  YYSYMBOL_opt_redefines = 182,            /* opt_redefines  */
  YYSYMBOL_var_clauses = 183,              /* var_clauses  */
  YYSYMBOL_var_decl = 184,                 /* var_decl  */
  YYSYMBOL_var_ref = 185,                  /* var_ref  */
  YYSYMBOL_proc_division = 186,            /* proc_division  */
  YYSYMBOL_opt_proc_using = 187,           /* opt_proc_using  */
  YYSYMBOL_proc_using_list = 188,          /* proc_using_list  */
  YYSYMBOL_top_statements = 189,           /* top_statements  */
  YYSYMBOL_plain_statements = 190,         /* plain_statements  */
  YYSYMBOL_plain_statement = 191,          /* plain_statement  */
  YYSYMBOL_paragraphs = 192,               /* paragraphs  */
  YYSYMBOL_paragraph = 193,                /* paragraph  */
  YYSYMBOL_inner_statements = 194,         /* inner_statements  */
  YYSYMBOL_rel_op = 195,                   /* rel_op  */
  YYSYMBOL_simple_condition = 196,         /* simple_condition  */
  YYSYMBOL_condition = 197,                /* condition  */
  YYSYMBOL_stmt_core = 198,                /* stmt_core  */
  YYSYMBOL_arith_operand = 199,            /* arith_operand  */
  YYSYMBOL_display_items = 200,            /* display_items  */
  YYSYMBOL_display_item = 201,             /* display_item  */
  YYSYMBOL_inspect_mode = 202,             /* inspect_mode  */
  YYSYMBOL_accept_dt_source = 203,         /* accept_dt_source  */
  YYSYMBOL_opt_no_advancing = 204,         /* opt_no_advancing  */
  YYSYMBOL_opt_search_at_end = 205,        /* opt_search_at_end  */
  YYSYMBOL_search_whens = 206,             /* search_whens  */
  YYSYMBOL_search_when = 207,              /* search_when  */
  YYSYMBOL_opt_record_kw = 208,            /* opt_record_kw  */
  YYSYMBOL_start_op = 209,                 /* start_op  */
  YYSYMBOL_expr = 210,                     /* expr  */
  YYSYMBOL_when_clauses = 211,             /* when_clauses  */
  YYSYMBOL_when_clause = 212,              /* when_clause  */
  YYSYMBOL_when_true_clauses = 213,        /* when_true_clauses  */
  YYSYMBOL_when_true_clause = 214,         /* when_true_clause  */
  YYSYMBOL_opt_by = 215,                   /* opt_by  */
  YYSYMBOL_opt_end_string = 216,           /* opt_end_string  */
  YYSYMBOL_opt_end_unstring = 217,         /* opt_end_unstring  */
  YYSYMBOL_opt_delimited = 218,            /* opt_delimited  */
  YYSYMBOL_string_parts = 219,             /* string_parts  */
  YYSYMBOL_string_part = 220,              /* string_part  */
  YYSYMBOL_unstring_targets = 221,         /* unstring_targets  */
  YYSYMBOL_opt_by_mode = 222,              /* opt_by_mode  */
  YYSYMBOL_call_args = 223,                /* call_args  */
  YYSYMBOL_call_arg = 224                  /* call_arg  */
};
typedef enum yysymbol_kind_t yysymbol_kind_t;




#ifdef short
# undef short
#endif

/* On compilers that do not define __PTRDIFF_MAX__ etc., make sure
   <limits.h> and (if available) <stdint.h> are included
   so that the code can choose integer types of a good width.  */

#ifndef __PTRDIFF_MAX__
# include <limits.h> /* INFRINGES ON USER NAME SPACE */
# if defined __STDC_VERSION__ && 199901 <= __STDC_VERSION__
#  include <stdint.h> /* INFRINGES ON USER NAME SPACE */
#  define YY_STDINT_H
# endif
#endif

/* Narrow types that promote to a signed type and that can represent a
   signed or unsigned integer of at least N bits.  In tables they can
   save space and decrease cache pressure.  Promoting to a signed type
   helps avoid bugs in integer arithmetic.  */

#ifdef __INT_LEAST8_MAX__
typedef __INT_LEAST8_TYPE__ yytype_int8;
#elif defined YY_STDINT_H
typedef int_least8_t yytype_int8;
#else
typedef signed char yytype_int8;
#endif

#ifdef __INT_LEAST16_MAX__
typedef __INT_LEAST16_TYPE__ yytype_int16;
#elif defined YY_STDINT_H
typedef int_least16_t yytype_int16;
#else
typedef short yytype_int16;
#endif

/* Work around bug in HP-UX 11.23, which defines these macros
   incorrectly for preprocessor constants.  This workaround can likely
   be removed in 2023, as HPE has promised support for HP-UX 11.23
   (aka HP-UX 11i v2) only through the end of 2022; see Table 2 of
   <https://h20195.www2.hpe.com/V2/getpdf.aspx/4AA4-7673ENW.pdf>.  */
#ifdef __hpux
# undef UINT_LEAST8_MAX
# undef UINT_LEAST16_MAX
# define UINT_LEAST8_MAX 255
# define UINT_LEAST16_MAX 65535
#endif

#if defined __UINT_LEAST8_MAX__ && __UINT_LEAST8_MAX__ <= __INT_MAX__
typedef __UINT_LEAST8_TYPE__ yytype_uint8;
#elif (!defined __UINT_LEAST8_MAX__ && defined YY_STDINT_H \
       && UINT_LEAST8_MAX <= INT_MAX)
typedef uint_least8_t yytype_uint8;
#elif !defined __UINT_LEAST8_MAX__ && UCHAR_MAX <= INT_MAX
typedef unsigned char yytype_uint8;
#else
typedef short yytype_uint8;
#endif

#if defined __UINT_LEAST16_MAX__ && __UINT_LEAST16_MAX__ <= __INT_MAX__
typedef __UINT_LEAST16_TYPE__ yytype_uint16;
#elif (!defined __UINT_LEAST16_MAX__ && defined YY_STDINT_H \
       && UINT_LEAST16_MAX <= INT_MAX)
typedef uint_least16_t yytype_uint16;
#elif !defined __UINT_LEAST16_MAX__ && USHRT_MAX <= INT_MAX
typedef unsigned short yytype_uint16;
#else
typedef int yytype_uint16;
#endif

#ifndef YYPTRDIFF_T
# if defined __PTRDIFF_TYPE__ && defined __PTRDIFF_MAX__
#  define YYPTRDIFF_T __PTRDIFF_TYPE__
#  define YYPTRDIFF_MAXIMUM __PTRDIFF_MAX__
# elif defined PTRDIFF_MAX
#  ifndef ptrdiff_t
#   include <stddef.h> /* INFRINGES ON USER NAME SPACE */
#  endif
#  define YYPTRDIFF_T ptrdiff_t
#  define YYPTRDIFF_MAXIMUM PTRDIFF_MAX
# else
#  define YYPTRDIFF_T long
#  define YYPTRDIFF_MAXIMUM LONG_MAX
# endif
#endif

#ifndef YYSIZE_T
# ifdef __SIZE_TYPE__
#  define YYSIZE_T __SIZE_TYPE__
# elif defined size_t
#  define YYSIZE_T size_t
# elif defined __STDC_VERSION__ && 199901 <= __STDC_VERSION__
#  include <stddef.h> /* INFRINGES ON USER NAME SPACE */
#  define YYSIZE_T size_t
# else
#  define YYSIZE_T unsigned
# endif
#endif

#define YYSIZE_MAXIMUM                                  \
  YY_CAST (YYPTRDIFF_T,                                 \
           (YYPTRDIFF_MAXIMUM < YY_CAST (YYSIZE_T, -1)  \
            ? YYPTRDIFF_MAXIMUM                         \
            : YY_CAST (YYSIZE_T, -1)))

#define YYSIZEOF(X) YY_CAST (YYPTRDIFF_T, sizeof (X))


/* Stored state numbers (used for stacks). */
typedef yytype_int16 yy_state_t;

/* State numbers in computations.  */
typedef int yy_state_fast_t;

#ifndef YY_
# if defined YYENABLE_NLS && YYENABLE_NLS
#  if ENABLE_NLS
#   include <libintl.h> /* INFRINGES ON USER NAME SPACE */
#   define YY_(Msgid) dgettext ("bison-runtime", Msgid)
#  endif
# endif
# ifndef YY_
#  define YY_(Msgid) Msgid
# endif
#endif


#ifndef YY_ATTRIBUTE_PURE
# if defined __GNUC__ && 2 < __GNUC__ + (96 <= __GNUC_MINOR__)
#  define YY_ATTRIBUTE_PURE __attribute__ ((__pure__))
# else
#  define YY_ATTRIBUTE_PURE
# endif
#endif

#ifndef YY_ATTRIBUTE_UNUSED
# if defined __GNUC__ && 2 < __GNUC__ + (7 <= __GNUC_MINOR__)
#  define YY_ATTRIBUTE_UNUSED __attribute__ ((__unused__))
# else
#  define YY_ATTRIBUTE_UNUSED
# endif
#endif

/* Suppress unused-variable warnings by "using" E.  */
#if ! defined lint || defined __GNUC__
# define YY_USE(E) ((void) (E))
#else
# define YY_USE(E) /* empty */
#endif

/* Suppress an incorrect diagnostic about yylval being uninitialized.  */
#if defined __GNUC__ && ! defined __ICC && 406 <= __GNUC__ * 100 + __GNUC_MINOR__
# if __GNUC__ * 100 + __GNUC_MINOR__ < 407
#  define YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN                           \
    _Pragma ("GCC diagnostic push")                                     \
    _Pragma ("GCC diagnostic ignored \"-Wuninitialized\"")
# else
#  define YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN                           \
    _Pragma ("GCC diagnostic push")                                     \
    _Pragma ("GCC diagnostic ignored \"-Wuninitialized\"")              \
    _Pragma ("GCC diagnostic ignored \"-Wmaybe-uninitialized\"")
# endif
# define YY_IGNORE_MAYBE_UNINITIALIZED_END      \
    _Pragma ("GCC diagnostic pop")
#else
# define YY_INITIAL_VALUE(Value) Value
#endif
#ifndef YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
# define YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
# define YY_IGNORE_MAYBE_UNINITIALIZED_END
#endif
#ifndef YY_INITIAL_VALUE
# define YY_INITIAL_VALUE(Value) /* Nothing. */
#endif

#if defined __cplusplus && defined __GNUC__ && ! defined __ICC && 6 <= __GNUC__
# define YY_IGNORE_USELESS_CAST_BEGIN                          \
    _Pragma ("GCC diagnostic push")                            \
    _Pragma ("GCC diagnostic ignored \"-Wuseless-cast\"")
# define YY_IGNORE_USELESS_CAST_END            \
    _Pragma ("GCC diagnostic pop")
#endif
#ifndef YY_IGNORE_USELESS_CAST_BEGIN
# define YY_IGNORE_USELESS_CAST_BEGIN
# define YY_IGNORE_USELESS_CAST_END
#endif


#define YY_ASSERT(E) ((void) (0 && (E)))

#if 1

/* The parser invokes alloca or malloc; define the necessary symbols.  */

# ifdef YYSTACK_USE_ALLOCA
#  if YYSTACK_USE_ALLOCA
#   ifdef __GNUC__
#    define YYSTACK_ALLOC __builtin_alloca
#   elif defined __BUILTIN_VA_ARG_INCR
#    include <alloca.h> /* INFRINGES ON USER NAME SPACE */
#   elif defined _AIX
#    define YYSTACK_ALLOC __alloca
#   elif defined _MSC_VER
#    include <malloc.h> /* INFRINGES ON USER NAME SPACE */
#    define alloca _alloca
#   else
#    define YYSTACK_ALLOC alloca
#    if ! defined _ALLOCA_H && ! defined EXIT_SUCCESS
#     include <stdlib.h> /* INFRINGES ON USER NAME SPACE */
      /* Use EXIT_SUCCESS as a witness for stdlib.h.  */
#     ifndef EXIT_SUCCESS
#      define EXIT_SUCCESS 0
#     endif
#    endif
#   endif
#  endif
# endif

# ifdef YYSTACK_ALLOC
   /* Pacify GCC's 'empty if-body' warning.  */
#  define YYSTACK_FREE(Ptr) do { /* empty */; } while (0)
#  ifndef YYSTACK_ALLOC_MAXIMUM
    /* The OS might guarantee only one guard page at the bottom of the stack,
       and a page size can be as small as 4096 bytes.  So we cannot safely
       invoke alloca (N) if N exceeds 4096.  Use a slightly smaller number
       to allow for a few compiler-allocated temporary stack slots.  */
#   define YYSTACK_ALLOC_MAXIMUM 4032 /* reasonable circa 2006 */
#  endif
# else
#  define YYSTACK_ALLOC YYMALLOC
#  define YYSTACK_FREE YYFREE
#  ifndef YYSTACK_ALLOC_MAXIMUM
#   define YYSTACK_ALLOC_MAXIMUM YYSIZE_MAXIMUM
#  endif
#  if (defined __cplusplus && ! defined EXIT_SUCCESS \
       && ! ((defined YYMALLOC || defined malloc) \
             && (defined YYFREE || defined free)))
#   include <stdlib.h> /* INFRINGES ON USER NAME SPACE */
#   ifndef EXIT_SUCCESS
#    define EXIT_SUCCESS 0
#   endif
#  endif
#  ifndef YYMALLOC
#   define YYMALLOC malloc
#   if ! defined malloc && ! defined EXIT_SUCCESS
void *malloc (YYSIZE_T); /* INFRINGES ON USER NAME SPACE */
#   endif
#  endif
#  ifndef YYFREE
#   define YYFREE free
#   if ! defined free && ! defined EXIT_SUCCESS
void free (void *); /* INFRINGES ON USER NAME SPACE */
#   endif
#  endif
# endif
#endif /* 1 */

#if (! defined yyoverflow \
     && (! defined __cplusplus \
         || (defined YYSTYPE_IS_TRIVIAL && YYSTYPE_IS_TRIVIAL)))

/* A type that is properly aligned for any stack member.  */
union yyalloc
{
  yy_state_t yyss_alloc;
  YYSTYPE yyvs_alloc;
};

/* The size of the maximum gap between one aligned stack and the next.  */
# define YYSTACK_GAP_MAXIMUM (YYSIZEOF (union yyalloc) - 1)

/* The size of an array large to enough to hold all stacks, each with
   N elements.  */
# define YYSTACK_BYTES(N) \
     ((N) * (YYSIZEOF (yy_state_t) + YYSIZEOF (YYSTYPE)) \
      + YYSTACK_GAP_MAXIMUM)

# define YYCOPY_NEEDED 1

/* Relocate STACK from its old location to the new one.  The
   local variables YYSIZE and YYSTACKSIZE give the old and new number of
   elements in the stack, and YYPTR gives the new location of the
   stack.  Advance YYPTR to a properly aligned location for the next
   stack.  */
# define YYSTACK_RELOCATE(Stack_alloc, Stack)                           \
    do                                                                  \
      {                                                                 \
        YYPTRDIFF_T yynewbytes;                                         \
        YYCOPY (&yyptr->Stack_alloc, Stack, yysize);                    \
        Stack = &yyptr->Stack_alloc;                                    \
        yynewbytes = yystacksize * YYSIZEOF (*Stack) + YYSTACK_GAP_MAXIMUM; \
        yyptr += yynewbytes / YYSIZEOF (*yyptr);                        \
      }                                                                 \
    while (0)

#endif

#if defined YYCOPY_NEEDED && YYCOPY_NEEDED
/* Copy COUNT objects from SRC to DST.  The source and destination do
   not overlap.  */
# ifndef YYCOPY
#  if defined __GNUC__ && 1 < __GNUC__
#   define YYCOPY(Dst, Src, Count) \
      __builtin_memcpy (Dst, Src, YY_CAST (YYSIZE_T, (Count)) * sizeof (*(Src)))
#  else
#   define YYCOPY(Dst, Src, Count)              \
      do                                        \
        {                                       \
          YYPTRDIFF_T yyi;                      \
          for (yyi = 0; yyi < (Count); yyi++)   \
            (Dst)[yyi] = (Src)[yyi];            \
        }                                       \
      while (0)
#  endif
# endif
#endif /* !YYCOPY_NEEDED */

/* YYFINAL -- State number of the termination state.  */
#define YYFINAL  5
/* YYLAST -- Last index in YYTABLE.  */
#define YYLAST   2147

/* YYNTOKENS -- Number of terminals.  */
#define YYNTOKENS  151
/* YYNNTS -- Number of nonterminals.  */
#define YYNNTS  74
/* YYNRULES -- Number of rules.  */
#define YYNRULES  269
/* YYNSTATES -- Number of states.  */
#define YYNSTATES  607

/* YYMAXUTOK -- Last valid token kind.  */
#define YYMAXUTOK   405


/* YYTRANSLATE(TOKEN-NUM) -- Symbol number corresponding to TOKEN-NUM
   as returned by yylex, with out-of-bounds checking.  */
#define YYTRANSLATE(YYX)                                \
  (0 <= (YYX) && (YYX) <= YYMAXUTOK                     \
   ? YY_CAST (yysymbol_kind_t, yytranslate[YYX])        \
   : YYSYMBOL_YYUNDEF)

/* YYTRANSLATE[TOKEN-NUM] -- Symbol number corresponding to TOKEN-NUM
   as returned by yylex.  */
static const yytype_uint8 yytranslate[] =
{
       0,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     1,     2,     3,     4,
       5,     6,     7,     8,     9,    10,    11,    12,    13,    14,
      15,    16,    17,    18,    19,    20,    21,    22,    23,    24,
      25,    26,    27,    28,    29,    30,    31,    32,    33,    34,
      35,    36,    37,    38,    39,    40,    41,    42,    43,    44,
      45,    46,    47,    48,    49,    50,    51,    52,    53,    54,
      55,    56,    57,    58,    59,    60,    61,    62,    63,    64,
      65,    66,    67,    68,    69,    70,    71,    72,    73,    74,
      75,    76,    77,    78,    79,    80,    81,    82,    83,    84,
      85,    86,    87,    88,    89,    90,    91,    92,    93,    94,
      95,    96,    97,    98,    99,   100,   101,   102,   103,   104,
     105,   106,   107,   108,   109,   110,   111,   112,   113,   114,
     115,   116,   117,   118,   119,   120,   121,   122,   123,   124,
     125,   126,   127,   128,   129,   130,   131,   132,   133,   134,
     135,   136,   137,   138,   139,   140,   141,   142,   143,   144,
     145,   146,   147,   148,   149,   150
};

#if YYDEBUG
/* YYRLINE[YYN] -- Source line where rule number YYN was defined.  */
static const yytype_int16 yyrline[] =
{
       0,   159,   159,   163,   173,   175,   178,   180,   184,   208,
     211,   214,   217,   220,   225,   232,   232,   233,   233,   234,
     234,   237,   238,   239,   242,   243,   246,   248,   251,   253,
     257,   291,   293,   301,   303,   304,   308,   320,   321,   322,
     326,   329,   336,   344,   378,   414,   416,   419,   421,   425,
     435,   435,   451,   452,   456,   457,   458,   462,   463,   467,
     505,   520,   522,   527,   529,   533,   534,   535,   539,   540,
     544,   547,   551,   555,   559,   563,   567,   571,   575,   579,
     583,   590,   602,   721,   751,   759,   767,   775,   786,   790,
     794,   801,   806,   808,   812,   821,   833,   839,   840,   844,
     848,   849,   853,   860,   861,   865,   866,   867,   868,   869,
     870,   874,   881,   888,   895,   902,   919,   939,   942,   945,
     948,   954,   963,   976,   983,   990,  1000,  1004,  1008,  1011,
    1015,  1019,  1023,  1026,  1034,  1042,  1055,  1063,  1071,  1079,
    1088,  1097,  1106,  1115,  1124,  1133,  1142,  1151,  1160,  1163,
    1166,  1170,  1173,  1177,  1181,  1184,  1189,  1193,  1197,  1201,
    1204,  1207,  1211,  1218,  1222,  1230,  1234,  1238,  1242,  1246,
    1250,  1254,  1258,  1262,  1266,  1270,  1274,  1278,  1282,  1286,
    1290,  1294,  1298,  1302,  1306,  1310,  1314,  1318,  1322,  1326,
    1329,  1332,  1335,  1338,  1346,  1354,  1358,  1362,  1369,  1372,
    1375,  1386,  1387,  1391,  1394,  1400,  1401,  1402,  1406,  1407,
    1408,  1409,  1413,  1414,  1415,  1419,  1420,  1424,  1425,  1429,
    1432,  1432,  1435,  1436,  1437,  1441,  1444,  1447,  1455,  1458,
    1461,  1464,  1467,  1473,  1474,  1478,  1482,  1486,  1490,  1493,
    1499,  1500,  1504,  1507,  1512,  1512,  1513,  1513,  1514,  1514,
    1517,  1518,  1519,  1520,  1524,  1525,  1529,  1532,  1538,  1539,
    1543,  1544,  1545,  1546,  1547,  1551,  1552,  1556,  1563,  1566
};
#endif

/** Accessing symbol of state STATE.  */
#define YY_ACCESSING_SYMBOL(State) YY_CAST (yysymbol_kind_t, yystos[State])

#if 1
/* The user-facing name of the symbol whose (internal) number is
   YYSYMBOL.  No bounds checking.  */
static const char *yysymbol_name (yysymbol_kind_t yysymbol) YY_ATTRIBUTE_UNUSED;

/* YYTNAME[SYMBOL-NUM] -- String name of the symbol SYMBOL-NUM.
   First, the terminals, then, starting at YYNTOKENS, nonterminals.  */
static const char *const yytname[] =
{
  "\"end of file\"", "error", "\"invalid token\"", "ENVIRONMENT",
  "INPUT_OUTPUT", "FILE_CONTROL", "SELECT", "ASSIGN", "ORGANIZATION", "IS",
  "LINE", "SEQUENTIAL", "FILE_KW", "FD", "OPEN", "OUTPUT", "EXTEND",
  "INPUT", "READ", "WRITE", "CLOSE", "AT", "END_KW", "NOT", "END_READ",
  "IDENTIFICATION", "DIVISION", "PROGRAM_ID", "DATA", "WORKING_STORAGE",
  "SECTION", "PIC", "VALUE", "PROCEDURE", "DISPLAY", "MOVE", "TO", "ADD",
  "SUBTRACT", "FROM", "MULTIPLY", "BY", "DIVIDE", "INTO", "GIVING", "WITH",
  "NO", "ADVANCING", "INITIALIZE", "FILLER", "INSPECT", "TALLYING",
  "REPLACING", "FOR", "ALL", "LEADING", "FIRST", "CHARACTERS", "IF",
  "ELSE", "END_IF", "PERFORM", "UNTIL", "END_PERFORM", "SET", "REDEFINES",
  "STOP", "RUN", "DOT", "EQ", "GT", "LT", "GE", "LE", "NE", "SIGN",
  "TRAILING", "SEPARATE", "STRING_LITERAL", "IDENTIFIER", "PIC_PATTERN",
  "DEC_LITERAL", "NUMBER", "COMPUTE", "PLUS", "MINUS", "MUL", "DIV",
  "LPAREN", "RPAREN", "AND", "OR", "INDEXED", "ACCESS", "MODE", "RANDOM",
  "DYNAMIC", "RECORD", "KEY", "STATUS", "I_O", "INVALID", "NEXT",
  "REWRITE", "DELETE", "START", "END_WRITE", "END_REWRITE", "END_DELETE",
  "END_START", "SCREEN", "BLANK", "COLUMN", "USING", "ACCEPT",
  "FOREGROUND_COLOR", "BACKGROUND_COLOR", "BOX", "WIDTH", "HEIGHT",
  "EVALUATE", "WHEN", "OTHER", "TRUE_KW", "END_EVALUATE", "SPACES_KW",
  "ZEROS_KW", "OCCURS", "TIMES", "VARYING", "STRING_KW", "UNSTRING_KW",
  "DELIMITED", "SIZE_KW", "END_STRING", "END_UNSTRING", "LINKAGE", "CALL",
  "REFERENCE", "CONTENT", "EXIT_KW", "PROGRAM_KW", "GOBACK", "DATE_KW",
  "YYYYMMDD_KW", "TIME_KW", "DAY_OF_WEEK_KW", "SEARCH", "END_SEARCH", "UP",
  "DOWN", "$accept", "program", "id_division", "env_division",
  "file_controls", "file_control", "file_clauses", "opt_is", "opt_mode",
  "opt_file", "opt_access_mode", "data_division", "linkage_section",
  "linkage_declarations", "linkage_decl", "screen_section",
  "screen_entries", "screen_header", "opt_colors", "screen_item",
  "file_section", "fd_entries", "fd_entry", "$@1", "field_name",
  "opt_sign", "sub_fields", "sub_field", "working_storage",
  "var_declarations", "opt_occurs", "opt_redefines", "var_clauses",
  "var_decl", "var_ref", "proc_division", "opt_proc_using",
  "proc_using_list", "top_statements", "plain_statements",
  "plain_statement", "paragraphs", "paragraph", "inner_statements",
  "rel_op", "simple_condition", "condition", "stmt_core", "arith_operand",
  "display_items", "display_item", "inspect_mode", "accept_dt_source",
  "opt_no_advancing", "opt_search_at_end", "search_whens", "search_when",
  "opt_record_kw", "start_op", "expr", "when_clauses", "when_clause",
  "when_true_clauses", "when_true_clause", "opt_by", "opt_end_string",
  "opt_end_unstring", "opt_delimited", "string_parts", "string_part",
  "unstring_targets", "opt_by_mode", "call_args", "call_arg", YY_NULLPTR
};

static const char *
yysymbol_name (yysymbol_kind_t yysymbol)
{
  return yytname[yysymbol];
}
#endif

#define YYPACT_NINF (-446)

#define yypact_value_is_default(Yyn) \
  ((Yyn) == YYPACT_NINF)

#define YYTABLE_NINF (-261)

#define yytable_value_is_error(Yyn) \
  0

/* YYPACT[STATE-NUM] -- Index in YYTABLE of the portion describing
   STATE-NUM.  */
static const yytype_int16 yypact[] =
{
      28,   103,   135,   159,   100,  -446,   138,   148,   167,   118,
     185,   182,   149,   231,   174,   211,  -446,   165,   226,   237,
     147,   195,   197,   255,   258,   210,   224,  -446,   292,   241,
     281,   192,  -446,   251,  -446,   265,  -446,   274,   322,   252,
    -446,  -446,  2000,  -446,   352,  -446,   299,   339,  -446,    47,
     312,   319,   329,   -46,    96,   250,   250,   331,   250,   331,
     331,     0,   -28,   332,   345,   331,   334,   335,   336,   331,
     -57,   102,   331,   338,   276,  -446,   340,  -446,   341,   350,
     415,   343,  -446,   342,  -446,   355,   346,   347,   348,   349,
      64,   333,  -446,  -446,   344,  -446,   179,  -446,   397,   399,
     400,   401,   402,   403,  -446,  -446,  -446,   406,   404,   407,
     408,   409,  -446,   220,   331,     0,   249,  -446,   257,     0,
     -23,   316,   366,   323,    21,   411,  -446,   381,   353,   356,
     360,   423,   351,   359,   337,   337,   176,  -446,   354,   357,
    -446,   446,   414,  -446,  -446,   392,  -446,   416,    -5,  -446,
     395,  -446,  -446,  -446,  -446,  -446,   452,   387,   356,   389,
     -42,   442,   443,  -446,  -446,   331,   331,   331,   331,   331,
     331,   331,   331,   250,   250,   331,   331,   327,  -446,   304,
    -446,  -446,  -446,  -446,  -446,  -446,   188,     0,     0,   170,
     257,   364,   365,  -446,   455,  -446,   454,   456,    90,   180,
     398,  -446,   412,   489,   208,     2,   -79,  -446,   169,    79,
    -446,   459,  -446,  -446,   331,  -446,   459,   -12,   479,   382,
    -446,   497,   426,  -446,   477,   449,   437,  -446,   435,  -446,
    -446,   499,  -446,   432,   433,   476,  -446,  -446,  -446,  -446,
    -446,  -446,  -446,   481,   484,   487,   491,   493,   480,  -446,
    -446,  -446,   280,  -446,  -446,  -446,  -446,  -446,  -446,   448,
    -446,  -446,  -446,   938,  -446,  -446,   996,   127,  1110,   457,
     461,  -446,  -446,  -446,  -446,  -446,   180,  -446,   229,  -446,
     438,  -446,   267,   405,  -446,  -446,  -446,  -446,   257,  -446,
    -446,  -446,  -446,  -446,  -446,  -446,  -446,  -446,  -446,    62,
     413,   -50,   239,  -446,  -446,   204,    -2,  -446,  -446,     0,
     -80,  -446,  2000,   505,   469,   115,   472,     4,   521,    17,
    -446,  -446,   326,   441,   532,   492,  -446,  -446,  -446,   331,
     331,   331,   331,   331,   270,   516,   518,  1161,  -446,  -446,
     519,   522,  -446,  -446,  -446,   219,   180,   180,   180,   180,
     607,  -446,  -446,  -446,  -446,   483,  -446,  2000,  2000,  2000,
    2000,  2000,  2000,  2000,  -446,  -446,  -446,  -446,  -446,   523,
     524,  -446,  -446,  -446,  -446,  -446,  -446,  2000,   257,  -446,
    -446,   486,     5,   500,   501,   502,   506,  -446,   -33,  -446,
     485,   494,   509,   463,   569,   559,  -446,   488,  -446,  -446,
     490,  -446,  -446,  -446,  -446,  -446,  -446,  -446,   307,   310,
     318,  -446,   503,   504,  -446,   314,   314,  -446,  -446,   498,
    -446,   658,   507,   331,   331,  2000,  -446,   510,  -446,  -446,
    -446,  -446,  -446,  -446,  -446,   460,   470,  -446,   525,   512,
     562,   511,   773,   513,  -446,  -446,  -446,  -446,  -446,  -446,
     530,   538,   515,   514,  -446,   520,  -446,   -49,   -49,    99,
     533,   528,    14,    16,   534,   535,   537,  -446,   495,  -446,
    -446,   581,  -446,  -446,     0,     0,  -446,   526,  -446,  -446,
    -446,  -446,  -446,   489,  -446,  -446,   539,   540,   529,  -446,
       8,   528,  -446,   101,  -446,   489,   459,   549,  -446,   508,
    -446,   371,   553,  1275,  1326,   582,  1440,   257,   257,  1491,
    -446,   824,    11,  -446,   489,   489,   489,  -446,   574,  -446,
    -446,  -446,  -446,  -446,  -446,   -24,   541,   531,  -446,   557,
     536,   542,  -446,  -446,  -446,  -446,  1605,  1663,  -446,  1777,
     545,  -446,   606,  -446,     3,   561,   564,    22,   571,   573,
    -446,  -446,   -13,  -446,   570,  1828,  -446,  -446,  -446,   555,
    -446,  -446,  -446,  -446,  -446,  -446,  -446,   576,   586,  -446,
    -446,   331,   331,    86,   543,  -446,  -446,   489,   588,  -446,
     460,   460,  -446,   489,   489,   579,  1942,    87,  -446,  -446,
    -446,   584,   585,  -446,  -446,   587,   592,   117,   123,  -446,
    -446,   130,  -446,  -446,  -446,  -446,  -446
};

/* YYDEFACT[STATE-NUM] -- Default reduction number in state STATE-NUM.
   Performed when YYTABLE does not specify something else to do.  Zero
   means the default is an error.  */
static const yytype_int16 yydefact[] =
{
       0,     0,     0,     4,     0,     1,     0,    24,     0,     0,
       0,     0,     0,     0,     0,     0,     2,     0,     0,    45,
      92,     0,     0,     0,    61,     0,     0,     3,     0,     0,
       0,    26,    94,    93,    97,     0,    47,     0,     0,    31,
      95,    91,   100,     6,    46,    63,     0,     0,    25,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   160,     0,    98,    96,     0,
       5,     0,    48,    62,    28,     0,     0,     0,     0,     0,
     178,   169,   188,   203,    88,   204,   212,   201,     0,     0,
       0,     0,     0,     0,   199,   198,   200,     0,     0,     0,
     200,     0,   123,     0,     0,     0,   115,   117,   103,     0,
     150,     0,     0,     0,    88,     0,   189,     0,   172,   220,
       0,   125,     0,     0,   250,   250,     0,   254,     0,   157,
     159,   215,     0,   101,    99,     0,     7,     0,     0,    64,
      27,    33,   165,   166,   167,   168,     0,     0,   220,     0,
       0,     0,     0,   202,   121,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   116,     0,
     105,   106,   107,   108,   109,   110,     0,     0,     0,     0,
     103,     0,     0,   103,     0,   103,     0,     0,     0,     0,
       0,   221,   175,    15,     0,     0,     0,   240,     0,     0,
     233,   244,   256,   257,     0,   255,   244,   260,     0,     0,
      97,     0,     0,    53,    52,    68,     0,    29,    32,   103,
     103,   183,   103,     0,     0,     0,   213,   136,   134,   133,
     137,   138,   135,   139,   141,   143,     0,   145,     0,   205,
     206,   207,     0,   120,   113,   112,   111,   114,   118,   119,
     103,   148,   104,     0,   155,   156,     0,     0,     0,     0,
       0,   193,   122,   194,   226,   225,     0,   227,   164,   103,
       0,    16,     0,   208,   210,   211,   124,   103,   103,   163,
     241,   103,   103,   103,   103,   103,   162,   234,   245,     0,
     246,     0,     0,   262,   264,     0,   158,   265,   103,     0,
       0,   217,   102,     0,     0,     0,     0,     0,     0,     0,
      34,    35,     0,     0,     0,     0,    90,    89,   214,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   151,   153,
       0,     0,   154,   195,   196,     0,     0,     0,     0,     0,
       0,   103,   222,   223,   224,     0,   209,   243,   242,   237,
     236,   235,   239,   238,   253,   252,   251,   247,   190,     0,
       0,   261,   263,   269,   268,   267,   266,   216,   103,   197,
     218,     0,     0,     0,     0,     0,     0,    69,     0,    81,
       0,     0,     0,     0,     0,     0,   179,     0,   181,   103,
       0,   170,   140,   142,   144,   147,   146,   126,     0,     0,
       0,   149,     0,     0,   232,   228,   229,   230,   231,     0,
     173,     0,     0,     0,     0,   219,     9,     0,    50,    85,
      84,    86,    87,    70,    70,    65,     0,    36,     0,     0,
       0,     0,     0,     0,   127,   128,   129,   131,   130,   132,
       0,     0,     0,     0,   176,     0,   258,   248,   248,    19,
       0,     0,     0,     0,     0,     0,     0,    40,     0,   103,
     103,     0,   184,   103,     0,     0,   103,     0,   103,   249,
     259,   192,   191,    15,    20,     8,    17,     0,     0,    49,
       0,    51,    57,     0,    82,    15,   244,     0,    83,    67,
      30,     0,     0,     0,     0,     0,     0,   103,   103,     0,
     103,     0,     0,    18,    15,    15,    15,    52,     0,    58,
      78,    77,    76,    79,    80,     0,     0,    74,    66,     0,
       0,     0,   180,   182,   103,   171,     0,     0,   174,     0,
       0,   186,     0,    11,     0,     0,     0,     0,     0,     0,
      75,    73,     0,    37,     0,     0,   161,   152,   177,     0,
      10,    21,    22,    23,    12,    13,    14,    54,     0,    71,
      72,     0,     0,     0,     0,   185,   103,    15,     0,    60,
      65,    65,    42,    15,    15,     0,     0,     0,    59,    37,
      37,     0,     0,    37,   187,     0,     0,     0,     0,    38,
      39,     0,    55,    56,    44,    43,    41
};

/* YYPGOTO[NTERM-NUM].  */
static const yytype_int16 yypgoto[] =
{
    -446,  -446,  -446,  -446,  -446,  -446,  -446,  -445,  -446,  -446,
    -446,  -446,  -446,  -446,  -446,  -446,  -446,  -446,  -291,  -446,
    -446,  -446,  -446,  -446,   168,  -446,  -446,   172,  -446,  -446,
    -174,  -446,   236,  -446,   -53,  -446,  -446,  -446,  -446,   462,
    -446,  -446,  -446,  -135,  -446,  -446,   -95,   -31,   -43,  -446,
     578,   363,  -446,  -446,  -446,  -446,   369,   517,  -446,  -198,
    -446,   471,  -446,   478,  -208,  -446,   225,   550,  -446,   551,
     262,  -446,  -446,   383
};

/* YYDEFGOTO[NTERM-NUM].  */
static const yytype_int16 yydefgoto[] =
{
       0,     2,     3,     7,    80,   146,   459,   282,   514,   488,
     564,    11,    39,   150,   227,    48,   228,   320,   573,   321,
      24,    44,    82,   461,   225,   578,   491,   492,    31,    83,
     465,   317,   462,   149,   116,    16,    26,    33,    41,    42,
      77,    78,   143,   189,   186,   117,   118,   262,   107,    96,
      97,   252,   286,   164,   219,   310,   311,   202,   355,   278,
     209,   210,   206,   207,   299,   368,   481,   212,   136,   137,
     457,   305,   306,   307
};

/* YYTABLE[YYPACT[STATE-NUM]] -- What to do in state STATE-NUM.  If
   positive, shift that token.  If negative, reduce the rule whose
   number is the opposite.  If YYTABLE_NINF, syntax error.  */
static const yytype_int16 yytable[] =
{
      95,   103,   106,   106,   109,   110,   112,   113,   301,   123,
     125,    79,   127,   108,   561,   111,   131,   133,   135,   138,
     179,   542,    94,   114,   190,   114,   571,   391,   369,   302,
      94,   548,    93,    94,   119,   388,   427,   233,   512,   302,
     234,   309,   205,    95,   223,   289,   493,   433,   493,   434,
     525,   120,   549,     1,   121,   263,    94,   223,   266,   191,
     268,   178,    86,    87,    88,   160,   132,   192,   379,   544,
     545,   546,   389,   428,   224,   370,  -260,  -260,   345,    94,
    -260,    94,   494,   135,   498,   156,   479,   517,   115,   495,
     115,   495,   258,   259,   322,   323,   392,   325,   562,   563,
     572,   122,   567,   543,   568,   -88,   496,   483,   496,   160,
     288,   484,   237,   238,   239,   240,   241,   242,   243,   244,
     106,   106,   247,   248,   287,   337,   303,   304,   393,     4,
     245,   246,   587,   257,   394,     5,   303,   304,   591,   592,
     364,   497,   595,   497,   350,   273,   277,    89,   415,   416,
     417,   418,   357,   358,   582,   295,   359,   360,   361,   362,
     363,   300,     6,   596,     9,   157,   158,   485,     8,    94,
     196,   197,   271,   377,    98,    94,    10,    99,   100,   520,
     134,    94,   521,   522,    49,   604,    13,   365,    50,    51,
      52,   605,   486,   383,    12,   366,   487,   384,   606,   336,
     208,   583,   584,   296,    53,    54,   340,    55,    56,   341,
      57,    14,    58,   272,   378,    15,   421,    17,    59,   214,
      60,   101,   102,   277,   161,   162,   523,   524,    61,   260,
     261,    62,   583,   584,    63,    18,    64,    20,   583,   584,
     385,   386,    19,   425,    21,   583,   584,   291,    94,    23,
     292,   293,   375,    65,   134,    94,    22,    93,    94,    94,
      25,   274,   275,    27,   442,    28,   254,    94,   276,   255,
     256,   176,   177,    66,    67,    68,   402,   403,   404,   405,
     406,    79,   373,    94,    69,    29,   374,    30,   526,    32,
      70,   294,    34,   277,   277,   277,   277,    35,   597,   598,
      71,    72,   601,   346,   347,   348,   349,    73,   414,    36,
      74,    37,    75,   346,   347,   348,   349,    76,   180,   181,
     182,   183,   184,   185,   249,   250,   251,   407,    38,    94,
      40,   104,   105,    43,   503,   504,   352,   353,   506,   354,
      49,   509,    45,   511,    50,    51,    52,   187,   188,   395,
     396,   283,    46,   284,   285,   445,   447,   449,   335,    94,
      53,    54,    47,    55,    56,    81,    57,    84,    58,    85,
     456,   456,   536,   537,    59,   539,    60,   371,   372,   507,
     508,   249,   250,   251,    61,   444,    94,    62,   446,    94,
      63,    90,    64,   253,   187,   188,   448,    94,    91,   555,
     348,   349,   529,   530,   480,   480,   589,   590,    92,    65,
      94,   124,   126,   128,   129,   130,   139,   140,   144,   141,
     142,   145,   147,   151,   148,   152,   153,   154,   155,    66,
      67,    68,   160,   165,   159,   166,   167,   168,   169,   170,
      69,   586,   171,   172,   193,   194,    70,   198,   173,   174,
     199,   195,   175,   201,   200,    49,    71,    72,   203,    50,
      51,    52,   204,    73,   397,   398,    74,   218,    75,   211,
     217,   221,   205,    76,   229,    53,    54,   226,    55,    56,
     208,    57,   220,    58,   222,   230,   216,   232,   235,    59,
     236,    60,   264,   265,   267,   269,   279,   270,   281,    61,
     298,   308,    62,   309,   313,    63,    49,    64,   314,   315,
      50,    51,    52,   280,   316,   400,   318,   319,   580,   581,
     324,   326,   327,   328,    65,   329,    53,    54,   330,    55,
      56,   331,    57,   334,    58,   332,   351,   333,   187,   343,
      59,   381,    60,   344,    66,    67,    68,   367,   382,   356,
      61,   387,   390,    62,   399,    69,    63,   409,    64,   410,
     412,    70,   422,   413,   426,   435,   423,   424,   429,   430,
     431,    71,    72,   438,   432,    65,   436,   437,    73,   439,
     440,    74,   466,    75,   469,   450,   451,   464,    76,   441,
     460,   443,   474,   467,   468,    66,    67,    68,   401,   452,
     475,   489,   505,   500,   534,   547,    69,   502,   455,   470,
     490,   473,    70,   476,   553,   477,   499,   560,   478,   501,
     550,    49,    71,    72,   510,    50,    51,    52,   516,    73,
     419,   527,    74,   513,    75,   531,   528,   552,   515,    76,
     565,    53,    54,   566,    55,    56,   559,    57,   569,    58,
     570,   577,   574,   576,   579,    59,   588,    60,   518,   551,
     554,   593,   585,   519,   602,    61,   599,   600,    62,   603,
     463,    63,    49,    64,   163,   231,    50,    51,    52,   380,
     297,   453,   312,   482,   290,   213,   458,   215,     0,   376,
      65,     0,    53,    54,     0,    55,    56,   408,    57,     0,
      58,     0,     0,     0,     0,     0,    59,     0,    60,     0,
      66,    67,    68,     0,   420,     0,    61,     0,     0,    62,
       0,    69,    63,     0,    64,     0,     0,    70,     0,     0,
       0,     0,     0,     0,     0,     0,     0,    71,    72,     0,
       0,    65,     0,     0,    73,     0,     0,    74,     0,    75,
       0,     0,     0,     0,    76,     0,     0,     0,     0,     0,
       0,    66,    67,    68,     0,     0,   454,     0,     0,     0,
       0,     0,    69,     0,     0,     0,     0,     0,    70,     0,
       0,     0,     0,     0,     0,     0,     0,    49,    71,    72,
       0,    50,    51,    52,     0,    73,   471,   472,    74,     0,
      75,     0,     0,     0,     0,    76,     0,    53,    54,     0,
      55,    56,     0,    57,     0,    58,     0,     0,     0,     0,
       0,    59,     0,    60,     0,     0,     0,     0,     0,     0,
       0,    61,     0,     0,    62,     0,     0,    63,    49,    64,
       0,     0,    50,    51,    52,     0,     0,   540,     0,     0,
       0,     0,     0,     0,     0,     0,    65,     0,    53,    54,
       0,    55,    56,     0,    57,     0,    58,     0,     0,     0,
       0,     0,    59,     0,    60,     0,    66,    67,    68,     0,
       0,     0,    61,     0,     0,    62,     0,    69,    63,     0,
      64,     0,     0,    70,     0,     0,     0,     0,     0,     0,
       0,     0,     0,    71,    72,     0,     0,    65,     0,     0,
      73,     0,     0,    74,     0,    75,     0,     0,     0,     0,
      76,     0,     0,     0,     0,     0,     0,    66,    67,    68,
       0,     0,     0,   541,     0,     0,     0,     0,    69,     0,
       0,     0,     0,     0,    70,     0,     0,     0,     0,     0,
       0,     0,    49,     0,    71,    72,    50,    51,    52,     0,
       0,    73,     0,     0,    74,     0,    75,     0,     0,     0,
       0,    76,    53,    54,     0,    55,    56,     0,    57,     0,
      58,     0,     0,     0,     0,     0,    59,     0,    60,     0,
       0,     0,     0,     0,     0,     0,    61,     0,     0,    62,
       0,   338,    63,     0,    64,     0,     0,     0,     0,     0,
      49,     0,     0,     0,    50,    51,    52,     0,     0,     0,
       0,    65,     0,     0,     0,     0,     0,     0,     0,     0,
      53,    54,     0,    55,    56,     0,    57,     0,    58,     0,
       0,    66,    67,    68,    59,     0,    60,     0,     0,     0,
       0,     0,    69,     0,    61,     0,     0,    62,    70,   339,
      63,     0,    64,     0,     0,     0,     0,     0,    71,    72,
       0,     0,     0,     0,     0,    73,     0,     0,    74,    65,
      75,     0,     0,     0,     0,    76,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,    66,
      67,    68,     0,     0,     0,     0,     0,     0,     0,     0,
      69,     0,     0,     0,     0,     0,    70,     0,     0,     0,
       0,     0,     0,     0,    49,     0,    71,    72,    50,    51,
      52,     0,     0,    73,     0,     0,    74,     0,    75,     0,
       0,     0,     0,    76,    53,    54,     0,    55,    56,     0,
      57,     0,    58,     0,     0,     0,     0,     0,    59,     0,
      60,     0,     0,     0,     0,     0,     0,     0,    61,     0,
       0,    62,     0,   342,    63,    49,    64,     0,     0,    50,
      51,    52,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,    65,     0,    53,    54,     0,    55,    56,
       0,    57,     0,    58,     0,     0,     0,     0,     0,    59,
       0,    60,     0,    66,    67,    68,     0,     0,     0,    61,
       0,   411,    62,     0,    69,    63,     0,    64,     0,     0,
      70,     0,     0,     0,     0,     0,     0,     0,     0,     0,
      71,    72,     0,     0,    65,     0,     0,    73,     0,     0,
      74,     0,    75,     0,     0,     0,     0,    76,     0,     0,
       0,     0,     0,     0,    66,    67,    68,     0,     0,     0,
       0,     0,     0,     0,     0,    69,     0,     0,     0,     0,
       0,    70,     0,     0,     0,     0,     0,     0,     0,    49,
       0,    71,    72,    50,    51,    52,     0,     0,    73,   532,
       0,    74,     0,    75,     0,     0,     0,     0,    76,    53,
      54,     0,    55,    56,     0,    57,     0,    58,     0,     0,
       0,     0,     0,    59,     0,    60,     0,     0,     0,     0,
       0,     0,     0,    61,     0,     0,    62,     0,     0,    63,
      49,    64,     0,     0,    50,    51,    52,     0,     0,     0,
     533,     0,     0,     0,     0,     0,     0,     0,    65,     0,
      53,    54,     0,    55,    56,     0,    57,     0,    58,     0,
       0,     0,     0,     0,    59,     0,    60,     0,    66,    67,
      68,     0,     0,     0,    61,     0,     0,    62,     0,    69,
      63,     0,    64,     0,     0,    70,     0,     0,     0,     0,
       0,     0,     0,     0,     0,    71,    72,     0,     0,    65,
       0,     0,    73,     0,     0,    74,     0,    75,     0,     0,
       0,     0,    76,     0,     0,     0,     0,     0,     0,    66,
      67,    68,     0,     0,     0,     0,     0,     0,     0,     0,
      69,     0,     0,     0,     0,     0,    70,     0,     0,     0,
       0,     0,     0,     0,    49,     0,    71,    72,    50,    51,
      52,     0,     0,    73,     0,     0,    74,     0,    75,     0,
       0,     0,     0,    76,    53,    54,     0,    55,    56,     0,
      57,     0,    58,     0,     0,     0,     0,     0,    59,     0,
      60,     0,     0,     0,     0,     0,     0,     0,    61,     0,
       0,    62,     0,     0,    63,    49,    64,     0,     0,    50,
      51,    52,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,    65,     0,    53,    54,     0,    55,    56,
       0,    57,     0,    58,     0,     0,     0,     0,     0,    59,
       0,    60,     0,    66,    67,    68,   535,     0,     0,    61,
       0,     0,    62,     0,    69,    63,     0,    64,     0,     0,
      70,     0,     0,     0,     0,     0,     0,     0,     0,     0,
      71,    72,     0,     0,    65,     0,     0,    73,     0,     0,
      74,     0,    75,     0,     0,     0,     0,    76,     0,     0,
       0,     0,     0,     0,    66,    67,    68,     0,   538,     0,
       0,     0,     0,     0,     0,    69,     0,     0,     0,     0,
       0,    70,     0,     0,     0,     0,     0,     0,     0,    49,
       0,    71,    72,    50,    51,    52,     0,     0,    73,     0,
       0,    74,     0,    75,     0,     0,     0,     0,    76,    53,
      54,     0,    55,    56,     0,    57,     0,    58,     0,     0,
       0,     0,     0,    59,     0,    60,     0,     0,     0,     0,
       0,     0,     0,    61,     0,     0,    62,     0,   556,    63,
       0,    64,     0,     0,     0,     0,     0,    49,     0,     0,
       0,    50,    51,    52,     0,     0,     0,     0,    65,     0,
       0,     0,     0,     0,     0,     0,     0,    53,    54,     0,
      55,    56,     0,    57,     0,    58,     0,     0,    66,    67,
      68,    59,     0,    60,     0,     0,     0,     0,     0,    69,
       0,    61,     0,     0,    62,    70,   557,    63,     0,    64,
       0,     0,     0,     0,     0,    71,    72,     0,     0,     0,
       0,     0,    73,     0,     0,    74,    65,    75,     0,     0,
       0,     0,    76,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,    66,    67,    68,     0,
       0,     0,     0,     0,     0,     0,     0,    69,     0,     0,
       0,     0,     0,    70,     0,     0,     0,     0,     0,     0,
       0,    49,     0,    71,    72,    50,    51,    52,     0,     0,
      73,     0,     0,    74,     0,    75,     0,     0,     0,     0,
      76,    53,    54,     0,    55,    56,     0,    57,     0,    58,
       0,     0,     0,     0,     0,    59,     0,    60,     0,     0,
       0,     0,     0,     0,     0,    61,     0,     0,    62,     0,
       0,    63,    49,    64,     0,     0,    50,    51,    52,     0,
       0,     0,   575,     0,     0,     0,     0,     0,     0,     0,
      65,     0,    53,    54,     0,    55,    56,     0,    57,     0,
      58,     0,     0,     0,     0,     0,    59,     0,    60,     0,
      66,    67,    68,     0,     0,   558,    61,     0,     0,    62,
       0,    69,    63,     0,    64,     0,     0,    70,     0,     0,
       0,     0,     0,     0,     0,     0,     0,    71,    72,     0,
       0,    65,     0,     0,    73,     0,     0,    74,     0,    75,
       0,     0,     0,     0,    76,     0,     0,     0,     0,     0,
       0,    66,    67,    68,     0,     0,     0,     0,     0,     0,
       0,     0,    69,     0,     0,     0,     0,     0,    70,     0,
       0,     0,     0,     0,     0,     0,    49,     0,    71,    72,
      50,    51,    52,     0,     0,    73,     0,     0,    74,     0,
      75,     0,     0,     0,     0,    76,    53,    54,     0,    55,
      56,     0,    57,     0,    58,     0,     0,     0,     0,     0,
      59,     0,    60,     0,     0,     0,     0,     0,     0,     0,
      61,     0,     0,    62,     0,     0,    63,     0,    64,     0,
       0,     0,     0,     0,    49,     0,     0,     0,    50,    51,
      52,     0,     0,     0,     0,    65,     0,     0,     0,     0,
       0,     0,     0,     0,    53,    54,     0,    55,    56,     0,
      57,     0,    58,     0,     0,    66,    67,    68,    59,     0,
      60,   594,     0,     0,     0,     0,    69,     0,    61,     0,
       0,    62,    70,     0,    63,     0,    64,     0,     0,     0,
       0,     0,    71,    72,     0,     0,     0,     0,     0,    73,
       0,     0,    74,    65,    75,     0,     0,     0,     0,    76,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,    66,    67,    68,     0,     0,     0,     0,
       0,     0,     0,     0,    69,     0,     0,     0,     0,     0,
      70,     0,     0,     0,     0,     0,     0,     0,     0,     0,
      71,    72,     0,     0,     0,     0,     0,    73,     0,     0,
      74,     0,    75,     0,     0,     0,     0,    76
};

static const yytype_int16 yycheck[] =
{
      53,    54,    55,    56,    57,    58,    59,    60,   216,    62,
      63,    42,    65,    56,    11,    58,    69,    70,    71,    72,
     115,    10,    79,    23,   119,    23,    39,    10,    78,    41,
      79,    55,    78,    79,    62,    31,    31,    79,   483,    41,
      82,   121,   121,    96,    49,   124,    32,    80,    32,    82,
     495,    79,    76,    25,    82,   190,    79,    49,   193,    82,
     195,   114,    15,    16,    17,    88,   123,   120,   148,   514,
     515,   516,    68,    68,    79,   125,    78,    79,   276,    79,
      82,    79,    68,   136,    68,    21,   135,    79,    88,    75,
      88,    75,   187,   188,   229,   230,    79,   232,    95,    96,
     113,   129,    80,    92,    82,   128,    92,     8,    92,    88,
     205,    12,   165,   166,   167,   168,   169,   170,   171,   172,
     173,   174,   175,   176,   122,   260,   138,   139,   111,    26,
     173,   174,   577,   186,   117,     0,   138,   139,   583,   584,
      78,   127,    55,   127,   279,   198,   199,   100,   346,   347,
     348,   349,   287,   288,    68,   208,   291,   292,   293,   294,
     295,   214,     3,    76,    26,   101,   102,    68,    68,    79,
     149,   150,    82,   308,    78,    79,    28,    81,    82,    78,
      78,    79,    81,    82,    14,    68,    68,   125,    18,    19,
      20,    68,    93,    78,    27,   133,    97,    82,    68,   252,
     121,   115,   116,   124,    34,    35,    79,    37,    38,    82,
      40,    26,    42,   123,   309,    33,   351,    68,    48,    43,
      50,   125,   126,   276,    45,    46,   125,   126,    58,    59,
      60,    61,   115,   116,    64,     4,    66,    26,   115,   116,
     125,   126,    68,   378,    79,   115,   116,    78,    79,    12,
      81,    82,   305,    83,    78,    79,    30,    78,    79,    79,
     113,    81,    82,    68,   399,    68,    78,    79,    88,    81,
      82,    51,    52,   103,   104,   105,   329,   330,   331,   332,
     333,   312,    78,    79,   114,    30,    82,    29,   496,    79,
     120,   122,    68,   346,   347,   348,   349,     5,   589,   590,
     130,   131,   593,    84,    85,    86,    87,   137,    89,    68,
     140,    30,   142,    84,    85,    86,    87,   147,    69,    70,
      71,    72,    73,    74,    54,    55,    56,    57,   136,    79,
      79,    81,    82,    68,   469,   470,    69,    70,   473,    72,
      14,   476,    68,   478,    18,    19,    20,    90,    91,    23,
      24,   143,    30,   145,   146,   408,   409,   410,    78,    79,
      34,    35,   110,    37,    38,    13,    40,    68,    42,    30,
     423,   424,   507,   508,    48,   510,    50,   138,   139,   474,
     475,    54,    55,    56,    58,    78,    79,    61,    78,    79,
      64,    79,    66,    89,    90,    91,    78,    79,    79,   534,
      86,    87,    31,    32,   457,   458,   580,   581,    79,    83,
      79,    79,    67,    79,    79,    79,    78,   141,    68,    79,
      79,     6,    79,    68,    82,    79,    79,    79,    79,   103,
     104,   105,    88,    36,   101,    36,    36,    36,    36,    36,
     114,   576,    36,    39,   128,    79,   120,    36,    41,    41,
      69,   128,    43,    97,   101,    14,   130,   131,    98,    18,
      19,    20,    39,   137,    23,    24,   140,    21,   142,   132,
     113,    79,   121,   147,    22,    34,    35,    82,    37,    38,
     121,    40,    68,    42,    68,    98,   132,    98,    46,    48,
      47,    50,   128,   128,    39,    41,    98,    41,     9,    58,
      41,    22,    61,   121,     7,    64,    14,    66,    82,    32,
      18,    19,    20,   101,    65,    23,    79,    82,   571,   572,
      21,    89,    89,    47,    83,    44,    34,    35,    44,    37,
      38,    44,    40,    53,    42,    44,    98,    44,    90,    82,
      48,    36,    50,    82,   103,   104,   105,   134,    79,   144,
      58,    79,    31,    61,    22,   114,    64,    41,    66,    41,
      41,   120,    79,    41,    78,    80,    43,    43,    68,    68,
      68,   130,   131,   110,    68,    83,    82,    68,   137,    10,
      21,   140,   112,   142,    22,    82,    82,   127,   147,   101,
      80,   101,    62,    68,    82,   103,   104,   105,   106,   101,
      62,    68,    21,    68,    22,    31,   114,   112,   101,    98,
      82,    98,   120,    98,    78,   101,    82,    11,    98,    82,
      79,    14,   130,   131,    98,    18,    19,    20,    99,   137,
      23,    82,   140,    94,   142,    82,   128,    80,    98,   147,
      79,    34,    35,    79,    37,    38,   101,    40,    77,    42,
      77,    75,    82,    98,    68,    48,    68,    50,   490,   128,
     118,    82,   119,   491,    77,    58,    82,    82,    61,    77,
     434,    64,    14,    66,    96,   158,    18,    19,    20,   310,
     209,    23,   220,   458,   206,   135,   424,   136,    -1,   306,
      83,    -1,    34,    35,    -1,    37,    38,   334,    40,    -1,
      42,    -1,    -1,    -1,    -1,    -1,    48,    -1,    50,    -1,
     103,   104,   105,    -1,   107,    -1,    58,    -1,    -1,    61,
      -1,   114,    64,    -1,    66,    -1,    -1,   120,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   130,   131,    -1,
      -1,    83,    -1,    -1,   137,    -1,    -1,   140,    -1,   142,
      -1,    -1,    -1,    -1,   147,    -1,    -1,    -1,    -1,    -1,
      -1,   103,   104,   105,    -1,    -1,   108,    -1,    -1,    -1,
      -1,    -1,   114,    -1,    -1,    -1,    -1,    -1,   120,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    14,   130,   131,
      -1,    18,    19,    20,    -1,   137,    23,    24,   140,    -1,
     142,    -1,    -1,    -1,    -1,   147,    -1,    34,    35,    -1,
      37,    38,    -1,    40,    -1,    42,    -1,    -1,    -1,    -1,
      -1,    48,    -1,    50,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    58,    -1,    -1,    61,    -1,    -1,    64,    14,    66,
      -1,    -1,    18,    19,    20,    -1,    -1,    23,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    83,    -1,    34,    35,
      -1,    37,    38,    -1,    40,    -1,    42,    -1,    -1,    -1,
      -1,    -1,    48,    -1,    50,    -1,   103,   104,   105,    -1,
      -1,    -1,    58,    -1,    -1,    61,    -1,   114,    64,    -1,
      66,    -1,    -1,   120,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   130,   131,    -1,    -1,    83,    -1,    -1,
     137,    -1,    -1,   140,    -1,   142,    -1,    -1,    -1,    -1,
     147,    -1,    -1,    -1,    -1,    -1,    -1,   103,   104,   105,
      -1,    -1,    -1,   109,    -1,    -1,    -1,    -1,   114,    -1,
      -1,    -1,    -1,    -1,   120,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    14,    -1,   130,   131,    18,    19,    20,    -1,
      -1,   137,    -1,    -1,   140,    -1,   142,    -1,    -1,    -1,
      -1,   147,    34,    35,    -1,    37,    38,    -1,    40,    -1,
      42,    -1,    -1,    -1,    -1,    -1,    48,    -1,    50,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    58,    -1,    -1,    61,
      -1,    63,    64,    -1,    66,    -1,    -1,    -1,    -1,    -1,
      14,    -1,    -1,    -1,    18,    19,    20,    -1,    -1,    -1,
      -1,    83,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      34,    35,    -1,    37,    38,    -1,    40,    -1,    42,    -1,
      -1,   103,   104,   105,    48,    -1,    50,    -1,    -1,    -1,
      -1,    -1,   114,    -1,    58,    -1,    -1,    61,   120,    63,
      64,    -1,    66,    -1,    -1,    -1,    -1,    -1,   130,   131,
      -1,    -1,    -1,    -1,    -1,   137,    -1,    -1,   140,    83,
     142,    -1,    -1,    -1,    -1,   147,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   103,
     104,   105,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     114,    -1,    -1,    -1,    -1,    -1,   120,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    14,    -1,   130,   131,    18,    19,
      20,    -1,    -1,   137,    -1,    -1,   140,    -1,   142,    -1,
      -1,    -1,    -1,   147,    34,    35,    -1,    37,    38,    -1,
      40,    -1,    42,    -1,    -1,    -1,    -1,    -1,    48,    -1,
      50,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    58,    -1,
      -1,    61,    -1,    63,    64,    14,    66,    -1,    -1,    18,
      19,    20,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    83,    -1,    34,    35,    -1,    37,    38,
      -1,    40,    -1,    42,    -1,    -1,    -1,    -1,    -1,    48,
      -1,    50,    -1,   103,   104,   105,    -1,    -1,    -1,    58,
      -1,    60,    61,    -1,   114,    64,    -1,    66,    -1,    -1,
     120,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     130,   131,    -1,    -1,    83,    -1,    -1,   137,    -1,    -1,
     140,    -1,   142,    -1,    -1,    -1,    -1,   147,    -1,    -1,
      -1,    -1,    -1,    -1,   103,   104,   105,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   114,    -1,    -1,    -1,    -1,
      -1,   120,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    14,
      -1,   130,   131,    18,    19,    20,    -1,    -1,   137,    24,
      -1,   140,    -1,   142,    -1,    -1,    -1,    -1,   147,    34,
      35,    -1,    37,    38,    -1,    40,    -1,    42,    -1,    -1,
      -1,    -1,    -1,    48,    -1,    50,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    58,    -1,    -1,    61,    -1,    -1,    64,
      14,    66,    -1,    -1,    18,    19,    20,    -1,    -1,    -1,
      24,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    83,    -1,
      34,    35,    -1,    37,    38,    -1,    40,    -1,    42,    -1,
      -1,    -1,    -1,    -1,    48,    -1,    50,    -1,   103,   104,
     105,    -1,    -1,    -1,    58,    -1,    -1,    61,    -1,   114,
      64,    -1,    66,    -1,    -1,   120,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   130,   131,    -1,    -1,    83,
      -1,    -1,   137,    -1,    -1,   140,    -1,   142,    -1,    -1,
      -1,    -1,   147,    -1,    -1,    -1,    -1,    -1,    -1,   103,
     104,   105,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     114,    -1,    -1,    -1,    -1,    -1,   120,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    14,    -1,   130,   131,    18,    19,
      20,    -1,    -1,   137,    -1,    -1,   140,    -1,   142,    -1,
      -1,    -1,    -1,   147,    34,    35,    -1,    37,    38,    -1,
      40,    -1,    42,    -1,    -1,    -1,    -1,    -1,    48,    -1,
      50,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    58,    -1,
      -1,    61,    -1,    -1,    64,    14,    66,    -1,    -1,    18,
      19,    20,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    83,    -1,    34,    35,    -1,    37,    38,
      -1,    40,    -1,    42,    -1,    -1,    -1,    -1,    -1,    48,
      -1,    50,    -1,   103,   104,   105,   106,    -1,    -1,    58,
      -1,    -1,    61,    -1,   114,    64,    -1,    66,    -1,    -1,
     120,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     130,   131,    -1,    -1,    83,    -1,    -1,   137,    -1,    -1,
     140,    -1,   142,    -1,    -1,    -1,    -1,   147,    -1,    -1,
      -1,    -1,    -1,    -1,   103,   104,   105,    -1,   107,    -1,
      -1,    -1,    -1,    -1,    -1,   114,    -1,    -1,    -1,    -1,
      -1,   120,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    14,
      -1,   130,   131,    18,    19,    20,    -1,    -1,   137,    -1,
      -1,   140,    -1,   142,    -1,    -1,    -1,    -1,   147,    34,
      35,    -1,    37,    38,    -1,    40,    -1,    42,    -1,    -1,
      -1,    -1,    -1,    48,    -1,    50,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    58,    -1,    -1,    61,    -1,    63,    64,
      -1,    66,    -1,    -1,    -1,    -1,    -1,    14,    -1,    -1,
      -1,    18,    19,    20,    -1,    -1,    -1,    -1,    83,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    34,    35,    -1,
      37,    38,    -1,    40,    -1,    42,    -1,    -1,   103,   104,
     105,    48,    -1,    50,    -1,    -1,    -1,    -1,    -1,   114,
      -1,    58,    -1,    -1,    61,   120,    63,    64,    -1,    66,
      -1,    -1,    -1,    -1,    -1,   130,   131,    -1,    -1,    -1,
      -1,    -1,   137,    -1,    -1,   140,    83,   142,    -1,    -1,
      -1,    -1,   147,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   103,   104,   105,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   114,    -1,    -1,
      -1,    -1,    -1,   120,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    14,    -1,   130,   131,    18,    19,    20,    -1,    -1,
     137,    -1,    -1,   140,    -1,   142,    -1,    -1,    -1,    -1,
     147,    34,    35,    -1,    37,    38,    -1,    40,    -1,    42,
      -1,    -1,    -1,    -1,    -1,    48,    -1,    50,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    58,    -1,    -1,    61,    -1,
      -1,    64,    14,    66,    -1,    -1,    18,    19,    20,    -1,
      -1,    -1,    24,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      83,    -1,    34,    35,    -1,    37,    38,    -1,    40,    -1,
      42,    -1,    -1,    -1,    -1,    -1,    48,    -1,    50,    -1,
     103,   104,   105,    -1,    -1,   108,    58,    -1,    -1,    61,
      -1,   114,    64,    -1,    66,    -1,    -1,   120,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   130,   131,    -1,
      -1,    83,    -1,    -1,   137,    -1,    -1,   140,    -1,   142,
      -1,    -1,    -1,    -1,   147,    -1,    -1,    -1,    -1,    -1,
      -1,   103,   104,   105,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   114,    -1,    -1,    -1,    -1,    -1,   120,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    14,    -1,   130,   131,
      18,    19,    20,    -1,    -1,   137,    -1,    -1,   140,    -1,
     142,    -1,    -1,    -1,    -1,   147,    34,    35,    -1,    37,
      38,    -1,    40,    -1,    42,    -1,    -1,    -1,    -1,    -1,
      48,    -1,    50,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      58,    -1,    -1,    61,    -1,    -1,    64,    -1,    66,    -1,
      -1,    -1,    -1,    -1,    14,    -1,    -1,    -1,    18,    19,
      20,    -1,    -1,    -1,    -1,    83,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    34,    35,    -1,    37,    38,    -1,
      40,    -1,    42,    -1,    -1,   103,   104,   105,    48,    -1,
      50,   109,    -1,    -1,    -1,    -1,   114,    -1,    58,    -1,
      -1,    61,   120,    -1,    64,    -1,    66,    -1,    -1,    -1,
      -1,    -1,   130,   131,    -1,    -1,    -1,    -1,    -1,   137,
      -1,    -1,   140,    83,   142,    -1,    -1,    -1,    -1,   147,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   103,   104,   105,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   114,    -1,    -1,    -1,    -1,    -1,
     120,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     130,   131,    -1,    -1,    -1,    -1,    -1,   137,    -1,    -1,
     140,    -1,   142,    -1,    -1,    -1,    -1,   147
};

/* YYSTOS[STATE-NUM] -- The symbol kind of the accessing symbol of
   state STATE-NUM.  */
static const yytype_uint8 yystos[] =
{
       0,    25,   152,   153,    26,     0,     3,   154,    68,    26,
      28,   162,    27,    68,    26,    33,   186,    68,     4,    68,
      26,    79,    30,    12,   171,   113,   187,    68,    68,    30,
      29,   179,    79,   188,    68,     5,    68,    30,   136,   163,
      79,   189,   190,    68,   172,    68,    30,   110,   166,    14,
      18,    19,    20,    34,    35,    37,    38,    40,    42,    48,
      50,    58,    61,    64,    66,    83,   103,   104,   105,   114,
     120,   130,   131,   137,   140,   142,   147,   191,   192,   198,
     155,    13,   173,   180,    68,    30,    15,    16,    17,   100,
      79,    79,    79,    78,    79,   185,   200,   201,    78,    81,
      82,   125,   126,   185,    81,    82,   185,   199,   199,   185,
     185,   199,   185,   185,    23,    88,   185,   196,   197,    62,
      79,    82,   129,   185,    79,   185,    67,   185,    79,    79,
      79,   185,   123,   185,    78,   185,   219,   220,   185,    78,
     141,    79,    79,   193,    68,     6,   156,    79,    82,   184,
     164,    68,    79,    79,    79,    79,    21,   101,   102,   101,
      88,    45,    46,   201,   204,    36,    36,    36,    36,    36,
      36,    36,    39,    41,    41,    43,    51,    52,   185,   197,
      69,    70,    71,    72,    73,    74,   195,    90,    91,   194,
     197,    82,   185,   128,    79,   128,   149,   150,    36,    69,
     101,    97,   208,    98,    39,   121,   213,   214,   121,   211,
     212,   132,   218,   218,    43,   220,   132,   113,    21,   205,
      68,    79,    68,    49,    79,   175,    82,   165,   167,    22,
      98,   208,    98,    79,    82,    46,    47,   185,   185,   185,
     185,   185,   185,   185,   185,   199,   199,   185,   185,    54,
      55,    56,   202,    89,    78,    81,    82,   185,   197,   197,
      59,    60,   198,   194,   128,   128,   194,    39,   194,    41,
      41,    82,   123,   185,    81,    82,    88,   185,   210,    98,
     101,     9,   158,   143,   145,   146,   203,   122,   197,   124,
     214,    78,    81,    82,   122,   185,   124,   212,    41,   215,
     185,   215,    41,   138,   139,   222,   223,   224,    22,   121,
     206,   207,   190,     7,    82,    32,    65,   182,    79,    82,
     168,   170,   194,   194,    21,   194,    89,    89,    47,    44,
      44,    44,    44,    44,    53,    78,   185,   194,    63,    63,
      79,    82,    63,    82,    82,   210,    84,    85,    86,    87,
     194,    98,    69,    70,    72,   209,   144,   194,   194,   194,
     194,   194,   194,   194,    78,   125,   133,   134,   216,    78,
     125,   138,   139,    78,    82,   185,   224,   194,   197,   148,
     207,    36,    79,    78,    82,   125,   126,    79,    31,    68,
      31,    10,    79,   111,   117,    23,    24,    23,    24,    22,
      23,   106,   185,   185,   185,   185,   185,    57,   202,    41,
      41,    60,    41,    41,    89,   210,   210,   210,   210,    23,
     107,   194,    79,    43,    43,   194,    78,    31,    68,    68,
      68,    68,    68,    80,    82,    80,    82,    68,   110,    10,
      21,   101,   194,   101,    78,   185,    78,   185,    78,   185,
      82,    82,   101,    23,   108,   101,   185,   221,   221,   157,
      80,   174,   183,   183,   127,   181,   112,    68,    82,    22,
      98,    23,    24,    98,    62,    62,    98,   101,    98,   135,
     185,   217,   217,     8,    12,    68,    93,    97,   160,    68,
      82,   177,   178,    32,    68,    75,    92,   127,    68,    82,
      68,    82,   112,   194,   194,    21,   194,   197,   197,   194,
      98,   194,   158,    94,   159,    98,    99,    79,   175,   178,
      78,    81,    82,   125,   126,   158,   215,    82,   128,    31,
      32,    82,    24,    24,    22,   106,   194,   194,   107,   194,
      23,   109,    10,    92,   158,   158,   158,    31,    55,    76,
      79,   128,    80,    78,   118,   194,    63,    63,   108,   101,
      11,    11,    95,    96,   161,    79,    79,    80,    82,    77,
      77,    39,   113,   169,    82,    24,    98,    75,   176,    68,
     185,   185,    68,   115,   116,   119,   194,   158,    68,   181,
     181,   158,   158,    82,   109,    55,    76,   169,   169,    82,
      82,   169,    77,    77,    68,    68,    68
};

/* YYR1[RULE-NUM] -- Symbol kind of the left-hand side of rule RULE-NUM.  */
static const yytype_uint8 yyr1[] =
{
       0,   151,   152,   153,   154,   154,   155,   155,   156,   157,
     157,   157,   157,   157,   157,   158,   158,   159,   159,   160,
     160,   161,   161,   161,   162,   162,   163,   163,   164,   164,
     165,   166,   166,   167,   167,   167,   168,   169,   169,   169,
     170,   170,   170,   170,   170,   171,   171,   172,   172,   173,
     174,   173,   175,   175,   176,   176,   176,   177,   177,   178,
     178,   179,   179,   180,   180,   181,   181,   181,   182,   182,
     183,   183,   183,   183,   183,   183,   183,   183,   183,   183,
     183,   184,   184,   184,   184,   184,   184,   184,   185,   185,
     185,   186,   187,   187,   188,   188,   189,   190,   190,   191,
     192,   192,   193,   194,   194,   195,   195,   195,   195,   195,
     195,   196,   196,   196,   196,   196,   196,   197,   197,   197,
     197,   198,   198,   198,   198,   198,   198,   198,   198,   198,
     198,   198,   198,   198,   198,   198,   198,   198,   198,   198,
     198,   198,   198,   198,   198,   198,   198,   198,   198,   198,
     198,   198,   198,   198,   198,   198,   198,   198,   198,   198,
     198,   198,   198,   198,   198,   198,   198,   198,   198,   198,
     198,   198,   198,   198,   198,   198,   198,   198,   198,   198,
     198,   198,   198,   198,   198,   198,   198,   198,   198,   198,
     198,   198,   198,   198,   198,   198,   198,   198,   199,   199,
     199,   200,   200,   201,   201,   202,   202,   202,   203,   203,
     203,   203,   204,   204,   204,   205,   205,   206,   206,   207,
     208,   208,   209,   209,   209,   210,   210,   210,   210,   210,
     210,   210,   210,   211,   211,   212,   212,   212,   212,   212,
     213,   213,   214,   214,   215,   215,   216,   216,   217,   217,
     218,   218,   218,   218,   219,   219,   220,   220,   221,   221,
     222,   222,   222,   222,   222,   223,   223,   224,   224,   224
};

/* YYR2[RULE-NUM] -- Number of symbols on the right-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr2[] =
{
       0,     2,     4,     7,     0,     9,     0,     2,     7,     0,
       5,     4,     5,     5,     5,     0,     1,     0,     1,     0,
       1,     1,     1,     1,     0,     7,     0,     4,     0,     2,
       6,     0,     4,     0,     2,     2,     3,     0,     4,     4,
       4,    12,     9,    12,    12,     0,     4,     0,     2,     8,
       0,     8,     1,     1,     0,     4,     4,     1,     2,     6,
       5,     0,     4,     0,     2,     0,     3,     2,     0,     2,
       0,     5,     5,     4,     3,     4,     3,     3,     3,     3,
       3,     4,     7,     7,     5,     5,     5,     5,     1,     4,
       4,     5,     0,     2,     1,     2,     2,     0,     2,     2,
       0,     2,     3,     0,     2,     1,     1,     1,     1,     1,
       1,     3,     3,     3,     3,     1,     2,     1,     3,     3,
       3,     3,     4,     2,     4,     2,     6,     7,     7,     7,
       7,     7,     7,     4,     4,     4,     4,     4,     4,     4,
       6,     4,     6,     4,     6,     4,     6,     6,     4,     6,
       2,     5,    11,     5,     5,     4,     4,     2,     4,     2,
       1,    11,     4,     4,     4,     3,     3,     3,     3,     2,
       6,    10,     2,     6,    10,     3,     7,    11,     2,     6,
      10,     6,    10,     4,     8,    12,    10,    14,     2,     2,
       5,     8,     8,     4,     4,     5,     5,     5,     1,     1,
       1,     1,     2,     1,     1,     1,     1,     1,     1,     2,
       1,     1,     0,     2,     3,     0,     3,     1,     2,     3,
       0,     1,     1,     1,     1,     1,     1,     1,     3,     3,
       3,     3,     3,     1,     2,     3,     3,     3,     3,     3,
       1,     2,     3,     3,     0,     1,     0,     1,     0,     1,
       0,     3,     3,     3,     1,     2,     2,     2,     1,     2,
       0,     2,     1,     2,     1,     1,     2,     2,     2,     2
};


enum { YYENOMEM = -2 };

#define yyerrok         (yyerrstatus = 0)
#define yyclearin       (yychar = YYEMPTY)

#define YYACCEPT        goto yyacceptlab
#define YYABORT         goto yyabortlab
#define YYERROR         goto yyerrorlab
#define YYNOMEM         goto yyexhaustedlab


#define YYRECOVERING()  (!!yyerrstatus)

#define YYBACKUP(Token, Value)                                    \
  do                                                              \
    if (yychar == YYEMPTY)                                        \
      {                                                           \
        yychar = (Token);                                         \
        yylval = (Value);                                         \
        YYPOPSTACK (yylen);                                       \
        yystate = *yyssp;                                         \
        goto yybackup;                                            \
      }                                                           \
    else                                                          \
      {                                                           \
        yyerror (YY_("syntax error: cannot back up")); \
        YYERROR;                                                  \
      }                                                           \
  while (0)

/* Backward compatibility with an undocumented macro.
   Use YYerror or YYUNDEF. */
#define YYERRCODE YYUNDEF


/* Enable debugging if requested.  */
#if YYDEBUG

# ifndef YYFPRINTF
#  include <stdio.h> /* INFRINGES ON USER NAME SPACE */
#  define YYFPRINTF fprintf
# endif

# define YYDPRINTF(Args)                        \
do {                                            \
  if (yydebug)                                  \
    YYFPRINTF Args;                             \
} while (0)




# define YY_SYMBOL_PRINT(Title, Kind, Value, Location)                    \
do {                                                                      \
  if (yydebug)                                                            \
    {                                                                     \
      YYFPRINTF (stderr, "%s ", Title);                                   \
      yy_symbol_print (stderr,                                            \
                  Kind, Value); \
      YYFPRINTF (stderr, "\n");                                           \
    }                                                                     \
} while (0)


/*-----------------------------------.
| Print this symbol's value on YYO.  |
`-----------------------------------*/

static void
yy_symbol_value_print (FILE *yyo,
                       yysymbol_kind_t yykind, YYSTYPE const * const yyvaluep)
{
  FILE *yyoutput = yyo;
  YY_USE (yyoutput);
  if (!yyvaluep)
    return;
  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  YY_USE (yykind);
  YY_IGNORE_MAYBE_UNINITIALIZED_END
}


/*---------------------------.
| Print this symbol on YYO.  |
`---------------------------*/

static void
yy_symbol_print (FILE *yyo,
                 yysymbol_kind_t yykind, YYSTYPE const * const yyvaluep)
{
  YYFPRINTF (yyo, "%s %s (",
             yykind < YYNTOKENS ? "token" : "nterm", yysymbol_name (yykind));

  yy_symbol_value_print (yyo, yykind, yyvaluep);
  YYFPRINTF (yyo, ")");
}

/*------------------------------------------------------------------.
| yy_stack_print -- Print the state stack from its BOTTOM up to its |
| TOP (included).                                                   |
`------------------------------------------------------------------*/

static void
yy_stack_print (yy_state_t *yybottom, yy_state_t *yytop)
{
  YYFPRINTF (stderr, "Stack now");
  for (; yybottom <= yytop; yybottom++)
    {
      int yybot = *yybottom;
      YYFPRINTF (stderr, " %d", yybot);
    }
  YYFPRINTF (stderr, "\n");
}

# define YY_STACK_PRINT(Bottom, Top)                            \
do {                                                            \
  if (yydebug)                                                  \
    yy_stack_print ((Bottom), (Top));                           \
} while (0)


/*------------------------------------------------.
| Report that the YYRULE is going to be reduced.  |
`------------------------------------------------*/

static void
yy_reduce_print (yy_state_t *yyssp, YYSTYPE *yyvsp,
                 int yyrule)
{
  int yylno = yyrline[yyrule];
  int yynrhs = yyr2[yyrule];
  int yyi;
  YYFPRINTF (stderr, "Reducing stack by rule %d (line %d):\n",
             yyrule - 1, yylno);
  /* The symbols being reduced.  */
  for (yyi = 0; yyi < yynrhs; yyi++)
    {
      YYFPRINTF (stderr, "   $%d = ", yyi + 1);
      yy_symbol_print (stderr,
                       YY_ACCESSING_SYMBOL (+yyssp[yyi + 1 - yynrhs]),
                       &yyvsp[(yyi + 1) - (yynrhs)]);
      YYFPRINTF (stderr, "\n");
    }
}

# define YY_REDUCE_PRINT(Rule)          \
do {                                    \
  if (yydebug)                          \
    yy_reduce_print (yyssp, yyvsp, Rule); \
} while (0)

/* Nonzero means print parse trace.  It is left uninitialized so that
   multiple parsers can coexist.  */
int yydebug;
#else /* !YYDEBUG */
# define YYDPRINTF(Args) ((void) 0)
# define YY_SYMBOL_PRINT(Title, Kind, Value, Location)
# define YY_STACK_PRINT(Bottom, Top)
# define YY_REDUCE_PRINT(Rule)
#endif /* !YYDEBUG */


/* YYINITDEPTH -- initial size of the parser's stacks.  */
#ifndef YYINITDEPTH
# define YYINITDEPTH 200
#endif

/* YYMAXDEPTH -- maximum size the stacks can grow to (effective only
   if the built-in stack extension method is used).

   Do not make this value too large; the results are undefined if
   YYSTACK_ALLOC_MAXIMUM < YYSTACK_BYTES (YYMAXDEPTH)
   evaluated with infinite-precision integer arithmetic.  */

#ifndef YYMAXDEPTH
# define YYMAXDEPTH 10000
#endif


/* Context of a parse error.  */
typedef struct
{
  yy_state_t *yyssp;
  yysymbol_kind_t yytoken;
} yypcontext_t;

/* Put in YYARG at most YYARGN of the expected tokens given the
   current YYCTX, and return the number of tokens stored in YYARG.  If
   YYARG is null, return the number of expected tokens (guaranteed to
   be less than YYNTOKENS).  Return YYENOMEM on memory exhaustion.
   Return 0 if there are more than YYARGN expected tokens, yet fill
   YYARG up to YYARGN. */
static int
yypcontext_expected_tokens (const yypcontext_t *yyctx,
                            yysymbol_kind_t yyarg[], int yyargn)
{
  /* Actual size of YYARG. */
  int yycount = 0;
  int yyn = yypact[+*yyctx->yyssp];
  if (!yypact_value_is_default (yyn))
    {
      /* Start YYX at -YYN if negative to avoid negative indexes in
         YYCHECK.  In other words, skip the first -YYN actions for
         this state because they are default actions.  */
      int yyxbegin = yyn < 0 ? -yyn : 0;
      /* Stay within bounds of both yycheck and yytname.  */
      int yychecklim = YYLAST - yyn + 1;
      int yyxend = yychecklim < YYNTOKENS ? yychecklim : YYNTOKENS;
      int yyx;
      for (yyx = yyxbegin; yyx < yyxend; ++yyx)
        if (yycheck[yyx + yyn] == yyx && yyx != YYSYMBOL_YYerror
            && !yytable_value_is_error (yytable[yyx + yyn]))
          {
            if (!yyarg)
              ++yycount;
            else if (yycount == yyargn)
              return 0;
            else
              yyarg[yycount++] = YY_CAST (yysymbol_kind_t, yyx);
          }
    }
  if (yyarg && yycount == 0 && 0 < yyargn)
    yyarg[0] = YYSYMBOL_YYEMPTY;
  return yycount;
}




#ifndef yystrlen
# if defined __GLIBC__ && defined _STRING_H
#  define yystrlen(S) (YY_CAST (YYPTRDIFF_T, strlen (S)))
# else
/* Return the length of YYSTR.  */
static YYPTRDIFF_T
yystrlen (const char *yystr)
{
  YYPTRDIFF_T yylen;
  for (yylen = 0; yystr[yylen]; yylen++)
    continue;
  return yylen;
}
# endif
#endif

#ifndef yystpcpy
# if defined __GLIBC__ && defined _STRING_H && defined _GNU_SOURCE
#  define yystpcpy stpcpy
# else
/* Copy YYSRC to YYDEST, returning the address of the terminating '\0' in
   YYDEST.  */
static char *
yystpcpy (char *yydest, const char *yysrc)
{
  char *yyd = yydest;
  const char *yys = yysrc;

  while ((*yyd++ = *yys++) != '\0')
    continue;

  return yyd - 1;
}
# endif
#endif

#ifndef yytnamerr
/* Copy to YYRES the contents of YYSTR after stripping away unnecessary
   quotes and backslashes, so that it's suitable for yyerror.  The
   heuristic is that double-quoting is unnecessary unless the string
   contains an apostrophe, a comma, or backslash (other than
   backslash-backslash).  YYSTR is taken from yytname.  If YYRES is
   null, do not copy; instead, return the length of what the result
   would have been.  */
static YYPTRDIFF_T
yytnamerr (char *yyres, const char *yystr)
{
  if (*yystr == '"')
    {
      YYPTRDIFF_T yyn = 0;
      char const *yyp = yystr;
      for (;;)
        switch (*++yyp)
          {
          case '\'':
          case ',':
            goto do_not_strip_quotes;

          case '\\':
            if (*++yyp != '\\')
              goto do_not_strip_quotes;
            else
              goto append;

          append:
          default:
            if (yyres)
              yyres[yyn] = *yyp;
            yyn++;
            break;

          case '"':
            if (yyres)
              yyres[yyn] = '\0';
            return yyn;
          }
    do_not_strip_quotes: ;
    }

  if (yyres)
    return yystpcpy (yyres, yystr) - yyres;
  else
    return yystrlen (yystr);
}
#endif


static int
yy_syntax_error_arguments (const yypcontext_t *yyctx,
                           yysymbol_kind_t yyarg[], int yyargn)
{
  /* Actual size of YYARG. */
  int yycount = 0;
  /* There are many possibilities here to consider:
     - If this state is a consistent state with a default action, then
       the only way this function was invoked is if the default action
       is an error action.  In that case, don't check for expected
       tokens because there are none.
     - The only way there can be no lookahead present (in yychar) is if
       this state is a consistent state with a default action.  Thus,
       detecting the absence of a lookahead is sufficient to determine
       that there is no unexpected or expected token to report.  In that
       case, just report a simple "syntax error".
     - Don't assume there isn't a lookahead just because this state is a
       consistent state with a default action.  There might have been a
       previous inconsistent state, consistent state with a non-default
       action, or user semantic action that manipulated yychar.
     - Of course, the expected token list depends on states to have
       correct lookahead information, and it depends on the parser not
       to perform extra reductions after fetching a lookahead from the
       scanner and before detecting a syntax error.  Thus, state merging
       (from LALR or IELR) and default reductions corrupt the expected
       token list.  However, the list is correct for canonical LR with
       one exception: it will still contain any token that will not be
       accepted due to an error action in a later state.
  */
  if (yyctx->yytoken != YYSYMBOL_YYEMPTY)
    {
      int yyn;
      if (yyarg)
        yyarg[yycount] = yyctx->yytoken;
      ++yycount;
      yyn = yypcontext_expected_tokens (yyctx,
                                        yyarg ? yyarg + 1 : yyarg, yyargn - 1);
      if (yyn == YYENOMEM)
        return YYENOMEM;
      else
        yycount += yyn;
    }
  return yycount;
}

/* Copy into *YYMSG, which is of size *YYMSG_ALLOC, an error message
   about the unexpected token YYTOKEN for the state stack whose top is
   YYSSP.

   Return 0 if *YYMSG was successfully written.  Return -1 if *YYMSG is
   not large enough to hold the message.  In that case, also set
   *YYMSG_ALLOC to the required number of bytes.  Return YYENOMEM if the
   required number of bytes is too large to store.  */
static int
yysyntax_error (YYPTRDIFF_T *yymsg_alloc, char **yymsg,
                const yypcontext_t *yyctx)
{
  enum { YYARGS_MAX = 5 };
  /* Internationalized format string. */
  const char *yyformat = YY_NULLPTR;
  /* Arguments of yyformat: reported tokens (one for the "unexpected",
     one per "expected"). */
  yysymbol_kind_t yyarg[YYARGS_MAX];
  /* Cumulated lengths of YYARG.  */
  YYPTRDIFF_T yysize = 0;

  /* Actual size of YYARG. */
  int yycount = yy_syntax_error_arguments (yyctx, yyarg, YYARGS_MAX);
  if (yycount == YYENOMEM)
    return YYENOMEM;

  switch (yycount)
    {
#define YYCASE_(N, S)                       \
      case N:                               \
        yyformat = S;                       \
        break
    default: /* Avoid compiler warnings. */
      YYCASE_(0, YY_("syntax error"));
      YYCASE_(1, YY_("syntax error, unexpected %s"));
      YYCASE_(2, YY_("syntax error, unexpected %s, expecting %s"));
      YYCASE_(3, YY_("syntax error, unexpected %s, expecting %s or %s"));
      YYCASE_(4, YY_("syntax error, unexpected %s, expecting %s or %s or %s"));
      YYCASE_(5, YY_("syntax error, unexpected %s, expecting %s or %s or %s or %s"));
#undef YYCASE_
    }

  /* Compute error message size.  Don't count the "%s"s, but reserve
     room for the terminator.  */
  yysize = yystrlen (yyformat) - 2 * yycount + 1;
  {
    int yyi;
    for (yyi = 0; yyi < yycount; ++yyi)
      {
        YYPTRDIFF_T yysize1
          = yysize + yytnamerr (YY_NULLPTR, yytname[yyarg[yyi]]);
        if (yysize <= yysize1 && yysize1 <= YYSTACK_ALLOC_MAXIMUM)
          yysize = yysize1;
        else
          return YYENOMEM;
      }
  }

  if (*yymsg_alloc < yysize)
    {
      *yymsg_alloc = 2 * yysize;
      if (! (yysize <= *yymsg_alloc
             && *yymsg_alloc <= YYSTACK_ALLOC_MAXIMUM))
        *yymsg_alloc = YYSTACK_ALLOC_MAXIMUM;
      return -1;
    }

  /* Avoid sprintf, as that infringes on the user's name space.
     Don't have undefined behavior even if the translation
     produced a string with the wrong number of "%s"s.  */
  {
    char *yyp = *yymsg;
    int yyi = 0;
    while ((*yyp = *yyformat) != '\0')
      if (*yyp == '%' && yyformat[1] == 's' && yyi < yycount)
        {
          yyp += yytnamerr (yyp, yytname[yyarg[yyi++]]);
          yyformat += 2;
        }
      else
        {
          ++yyp;
          ++yyformat;
        }
  }
  return 0;
}


/*-----------------------------------------------.
| Release the memory associated to this symbol.  |
`-----------------------------------------------*/

static void
yydestruct (const char *yymsg,
            yysymbol_kind_t yykind, YYSTYPE *yyvaluep)
{
  YY_USE (yyvaluep);
  if (!yymsg)
    yymsg = "Deleting";
  YY_SYMBOL_PRINT (yymsg, yykind, yyvaluep, yylocationp);

  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  YY_USE (yykind);
  YY_IGNORE_MAYBE_UNINITIALIZED_END
}


/* Lookahead token kind.  */
int yychar;

/* The semantic value of the lookahead symbol.  */
YYSTYPE yylval;
/* Number of syntax errors so far.  */
int yynerrs;




/*----------.
| yyparse.  |
`----------*/

int
yyparse (void)
{
    yy_state_fast_t yystate = 0;
    /* Number of tokens to shift before error messages enabled.  */
    int yyerrstatus = 0;

    /* Refer to the stacks through separate pointers, to allow yyoverflow
       to reallocate them elsewhere.  */

    /* Their size.  */
    YYPTRDIFF_T yystacksize = YYINITDEPTH;

    /* The state stack: array, bottom, top.  */
    yy_state_t yyssa[YYINITDEPTH];
    yy_state_t *yyss = yyssa;
    yy_state_t *yyssp = yyss;

    /* The semantic value stack: array, bottom, top.  */
    YYSTYPE yyvsa[YYINITDEPTH];
    YYSTYPE *yyvs = yyvsa;
    YYSTYPE *yyvsp = yyvs;

  int yyn;
  /* The return value of yyparse.  */
  int yyresult;
  /* Lookahead symbol kind.  */
  yysymbol_kind_t yytoken = YYSYMBOL_YYEMPTY;
  /* The variables used to return semantic value and location from the
     action routines.  */
  YYSTYPE yyval;

  /* Buffer for error messages, and its allocated size.  */
  char yymsgbuf[128];
  char *yymsg = yymsgbuf;
  YYPTRDIFF_T yymsg_alloc = sizeof yymsgbuf;

#define YYPOPSTACK(N)   (yyvsp -= (N), yyssp -= (N))

  /* The number of symbols on the RHS of the reduced rule.
     Keep to zero when no symbol should be popped.  */
  int yylen = 0;

  YYDPRINTF ((stderr, "Starting parse\n"));

  yychar = YYEMPTY; /* Cause a token to be read.  */

  goto yysetstate;


/*------------------------------------------------------------.
| yynewstate -- push a new state, which is found in yystate.  |
`------------------------------------------------------------*/
yynewstate:
  /* In all cases, when you get here, the value and location stacks
     have just been pushed.  So pushing a state here evens the stacks.  */
  yyssp++;


/*--------------------------------------------------------------------.
| yysetstate -- set current state (the top of the stack) to yystate.  |
`--------------------------------------------------------------------*/
yysetstate:
  YYDPRINTF ((stderr, "Entering state %d\n", yystate));
  YY_ASSERT (0 <= yystate && yystate < YYNSTATES);
  YY_IGNORE_USELESS_CAST_BEGIN
  *yyssp = YY_CAST (yy_state_t, yystate);
  YY_IGNORE_USELESS_CAST_END
  YY_STACK_PRINT (yyss, yyssp);

  if (yyss + yystacksize - 1 <= yyssp)
#if !defined yyoverflow && !defined YYSTACK_RELOCATE
    YYNOMEM;
#else
    {
      /* Get the current used size of the three stacks, in elements.  */
      YYPTRDIFF_T yysize = yyssp - yyss + 1;

# if defined yyoverflow
      {
        /* Give user a chance to reallocate the stack.  Use copies of
           these so that the &'s don't force the real ones into
           memory.  */
        yy_state_t *yyss1 = yyss;
        YYSTYPE *yyvs1 = yyvs;

        /* Each stack pointer address is followed by the size of the
           data in use in that stack, in bytes.  This used to be a
           conditional around just the two extra args, but that might
           be undefined if yyoverflow is a macro.  */
        yyoverflow (YY_("memory exhausted"),
                    &yyss1, yysize * YYSIZEOF (*yyssp),
                    &yyvs1, yysize * YYSIZEOF (*yyvsp),
                    &yystacksize);
        yyss = yyss1;
        yyvs = yyvs1;
      }
# else /* defined YYSTACK_RELOCATE */
      /* Extend the stack our own way.  */
      if (YYMAXDEPTH <= yystacksize)
        YYNOMEM;
      yystacksize *= 2;
      if (YYMAXDEPTH < yystacksize)
        yystacksize = YYMAXDEPTH;

      {
        yy_state_t *yyss1 = yyss;
        union yyalloc *yyptr =
          YY_CAST (union yyalloc *,
                   YYSTACK_ALLOC (YY_CAST (YYSIZE_T, YYSTACK_BYTES (yystacksize))));
        if (! yyptr)
          YYNOMEM;
        YYSTACK_RELOCATE (yyss_alloc, yyss);
        YYSTACK_RELOCATE (yyvs_alloc, yyvs);
#  undef YYSTACK_RELOCATE
        if (yyss1 != yyssa)
          YYSTACK_FREE (yyss1);
      }
# endif

      yyssp = yyss + yysize - 1;
      yyvsp = yyvs + yysize - 1;

      YY_IGNORE_USELESS_CAST_BEGIN
      YYDPRINTF ((stderr, "Stack size increased to %ld\n",
                  YY_CAST (long, yystacksize)));
      YY_IGNORE_USELESS_CAST_END

      if (yyss + yystacksize - 1 <= yyssp)
        YYABORT;
    }
#endif /* !defined yyoverflow && !defined YYSTACK_RELOCATE */


  if (yystate == YYFINAL)
    YYACCEPT;

  goto yybackup;


/*-----------.
| yybackup.  |
`-----------*/
yybackup:
  /* Do appropriate processing given the current state.  Read a
     lookahead token if we need one and don't already have one.  */

  /* First try to decide what to do without reference to lookahead token.  */
  yyn = yypact[yystate];
  if (yypact_value_is_default (yyn))
    goto yydefault;

  /* Not known => get a lookahead token if don't already have one.  */

  /* YYCHAR is either empty, or end-of-input, or a valid lookahead.  */
  if (yychar == YYEMPTY)
    {
      YYDPRINTF ((stderr, "Reading a token\n"));
      yychar = yylex ();
    }

  if (yychar <= YYEOF)
    {
      yychar = YYEOF;
      yytoken = YYSYMBOL_YYEOF;
      YYDPRINTF ((stderr, "Now at end of input.\n"));
    }
  else if (yychar == YYerror)
    {
      /* The scanner already issued an error message, process directly
         to error recovery.  But do not keep the error token as
         lookahead, it is too special and may lead us to an endless
         loop in error recovery. */
      yychar = YYUNDEF;
      yytoken = YYSYMBOL_YYerror;
      goto yyerrlab1;
    }
  else
    {
      yytoken = YYTRANSLATE (yychar);
      YY_SYMBOL_PRINT ("Next token is", yytoken, &yylval, &yylloc);
    }

  /* If the proper action on seeing token YYTOKEN is to reduce or to
     detect an error, take that action.  */
  yyn += yytoken;
  if (yyn < 0 || YYLAST < yyn || yycheck[yyn] != yytoken)
    goto yydefault;
  yyn = yytable[yyn];
  if (yyn <= 0)
    {
      if (yytable_value_is_error (yyn))
        goto yyerrlab;
      yyn = -yyn;
      goto yyreduce;
    }

  /* Count tokens shifted since error; after three, turn off error
     status.  */
  if (yyerrstatus)
    yyerrstatus--;

  /* Shift the lookahead token.  */
  YY_SYMBOL_PRINT ("Shifting", yytoken, &yylval, &yylloc);
  yystate = yyn;
  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  *++yyvsp = yylval;
  YY_IGNORE_MAYBE_UNINITIALIZED_END

  /* Discard the shifted token.  */
  yychar = YYEMPTY;
  goto yynewstate;


/*-----------------------------------------------------------.
| yydefault -- do the default action for the current state.  |
`-----------------------------------------------------------*/
yydefault:
  yyn = yydefact[yystate];
  if (yyn == 0)
    goto yyerrlab;
  goto yyreduce;


/*-----------------------------.
| yyreduce -- do a reduction.  |
`-----------------------------*/
yyreduce:
  /* yyn is the number of a rule to reduce with.  */
  yylen = yyr2[yyn];

  /* If YYLEN is nonzero, implement the default value of the action:
     '$$ = $1'.

     Otherwise, the following line sets YYVAL to garbage.
     This behavior is undocumented and Bison
     users should not rely upon it.  Assigning to YYVAL
     unconditionally makes the parser a bit smaller, and it avoids a
     GCC warning that YYVAL may be used uninitialized.  */
  yyval = yyvsp[1-yylen];


  YY_REDUCE_PRINT (yyn);
  switch (yyn)
    {
  case 3: /* id_division: IDENTIFICATION DIVISION DOT PROGRAM_ID DOT IDENTIFIER DOT  */
#line 164 "cobol.y"
                                  {
        set_program_name((yyvsp[-1].str));
        fprintf(out, "/* Gegenereerd uit COBOL programma: %s */\n", (yyvsp[-1].str));
        fprintf(out, "#include <stdio.h>\n#include <string.h>\n#include <stdlib.h>\n#include <stddef.h>\n#include <time.h>\n#include <sys/time.h>\n#include \"cobol_btree.h\"\n#include \"cobol_screen.h\"\n#include \"cobol_string.h\"\n\n");
        add_symbol("WS-CRT-STATUS", TYPE_NUM, 4, 0, 0, 0, 0, "9(4)");
        free((yyvsp[-1].str));
    }
#line 2358 "cobol.tab.c"
    break;

  case 8: /* file_control: SELECT IDENTIFIER ASSIGN TO STRING_LITERAL file_clauses DOT  */
#line 184 "cobol.y"
                                                                {
        add_file((yyvsp[-5].str), (yyvsp[-2].str));
        char c_name[64];
        to_c_name((yyvsp[-5].str), c_name);
        if ((yyvsp[-1].file_opts).is_indexed) {
            set_file_indexed((yyvsp[-5].str), (yyvsp[-1].file_opts).access_mode, (yyvsp[-1].file_opts).key_name, (yyvsp[-1].file_opts).status_name);
            fprintf(out, "CobolBTreeFile bt_%s;\n", c_name);
            if ((yyvsp[-1].file_opts).status_name[0] == '\0') {
                fprintf(out, "char _dummy_status_%s[2] = \"00\";\n", c_name);
            }
        } else {
            FileEntry *f = find_file((yyvsp[-5].str));
            if (f && (yyvsp[-1].file_opts).status_name[0] != '\0') {
                strncpy(f->status_name, (yyvsp[-1].file_opts).status_name, 63);
                f->status_name[63] = '\0';
            }
            fprintf(out, "FILE *fp_%s = NULL;\n", c_name);
        }
        free((yyvsp[-5].str));
        free((yyvsp[-2].str));
    }
#line 2384 "cobol.tab.c"
    break;

  case 9: /* file_clauses: %empty  */
#line 208 "cobol.y"
               {
        memset(&(yyval.file_opts), 0, sizeof((yyval.file_opts)));
    }
#line 2392 "cobol.tab.c"
    break;

  case 10: /* file_clauses: file_clauses ORGANIZATION opt_is LINE SEQUENTIAL  */
#line 211 "cobol.y"
                                                       {
        (yyval.file_opts) = (yyvsp[-4].file_opts); (yyval.file_opts).is_indexed = 0;
    }
#line 2400 "cobol.tab.c"
    break;

  case 11: /* file_clauses: file_clauses ORGANIZATION opt_is INDEXED  */
#line 214 "cobol.y"
                                               {
        (yyval.file_opts) = (yyvsp[-3].file_opts); (yyval.file_opts).is_indexed = 1;
    }
#line 2408 "cobol.tab.c"
    break;

  case 12: /* file_clauses: file_clauses ACCESS opt_mode opt_is opt_access_mode  */
#line 217 "cobol.y"
                                                          {
        (yyval.file_opts) = (yyvsp[-4].file_opts); (yyval.file_opts).access_mode = (yyvsp[0].num);
    }
#line 2416 "cobol.tab.c"
    break;

  case 13: /* file_clauses: file_clauses RECORD KEY opt_is IDENTIFIER  */
#line 220 "cobol.y"
                                                {
        (yyval.file_opts) = (yyvsp[-4].file_opts);
        strncpy((yyval.file_opts).key_name, (yyvsp[0].str), 63); (yyval.file_opts).key_name[63] = '\0';
        free((yyvsp[0].str));
    }
#line 2426 "cobol.tab.c"
    break;

  case 14: /* file_clauses: file_clauses opt_file STATUS opt_is IDENTIFIER  */
#line 225 "cobol.y"
                                                     {
        (yyval.file_opts) = (yyvsp[-4].file_opts);
        strncpy((yyval.file_opts).status_name, (yyvsp[0].str), 63); (yyval.file_opts).status_name[63] = '\0';
        free((yyvsp[0].str));
    }
#line 2436 "cobol.tab.c"
    break;

  case 21: /* opt_access_mode: SEQUENTIAL  */
#line 237 "cobol.y"
               { (yyval.num) = 0; }
#line 2442 "cobol.tab.c"
    break;

  case 22: /* opt_access_mode: RANDOM  */
#line 238 "cobol.y"
               { (yyval.num) = 1; }
#line 2448 "cobol.tab.c"
    break;

  case 23: /* opt_access_mode: DYNAMIC  */
#line 239 "cobol.y"
               { (yyval.num) = 2; }
#line 2454 "cobol.tab.c"
    break;

  case 30: /* linkage_decl: NUMBER IDENTIFIER PIC PIC_PATTERN opt_occurs DOT  */
#line 257 "cobol.y"
                                                     {
        int is_signed = (toupper((unsigned char)(yyvsp[-2].str)[0]) == 'S');
        const char *pat = is_signed ? (yyvsp[-2].str) + 1 : (yyvsp[-2].str);
        char pic_type = toupper((unsigned char)pat[0]);

        if (pic_type == '9' || pic_type == 'Z') {
            int is_edited = (strchr(pat, 'Z') != NULL || strchr(pat, 'z') != NULL || strchr(pat, '.') != NULL);
            int has_dot = (strchr(pat, '.') != NULL);
            int int_digits = 0, scale = 0, after_sep = 0;
            for (int i = 0; pat[i] != '\0'; i++) {
                char c = toupper((unsigned char)pat[i]);
                if (c == 'V' || c == '.') after_sep = 1;
                else if (c == '9' || c == 'Z') {
                    int count = 1;
                    if (pat[i + 1] == '(') {
                        count = atoi(pat + i + 2);
                        while (pat[i] != ')' && pat[i] != '\0') i++;
                    }
                    if (after_sep) scale += count;
                    else int_digits += count;
                }
            }
            add_symbol((yyvsp[-4].str), TYPE_NUM, int_digits + scale, scale, is_edited, has_dot, is_signed, (yyvsp[-2].str));
        } else {
            int len = (pat[1] == '(') ? atoi(pat + 2) : (int)strlen(pat);
            add_symbol((yyvsp[-4].str), TYPE_STR, len, 0, 0, 0, 0, (yyvsp[-2].str));
        }
        if ((yyvsp[-1].occurs_cnt) > 0) set_symbol_occurs((yyvsp[-4].str), (yyvsp[-1].occurs_cnt));
        set_symbol_linkage((yyvsp[-4].str));
        free((yyvsp[-4].str));
        free((yyvsp[-2].str));
    }
#line 2491 "cobol.tab.c"
    break;

  case 32: /* screen_section: SCREEN SECTION DOT screen_entries  */
#line 293 "cobol.y"
                                        {
        if (current_screen != NULL) {
            fprintf(out, "};\n\n");
            current_screen = NULL;
        }
    }
#line 2502 "cobol.tab.c"
    break;

  case 36: /* screen_header: NUMBER IDENTIFIER DOT  */
#line 308 "cobol.y"
                          {
        if (current_screen != NULL) {
            fprintf(out, "};\n\n");
        }
        add_screen((yyvsp[-1].str));
        current_screen = find_screen((yyvsp[-1].str));
        fprintf(out, "ScreenField %s[] = {\n", current_screen->c_name);
        free((yyvsp[-1].str));
    }
#line 2516 "cobol.tab.c"
    break;

  case 37: /* opt_colors: %empty  */
#line 320 "cobol.y"
               { (yyval.scr_colors).fg = -1; (yyval.scr_colors).bg = -1; }
#line 2522 "cobol.tab.c"
    break;

  case 38: /* opt_colors: opt_colors FOREGROUND_COLOR opt_is NUMBER  */
#line 321 "cobol.y"
                                                { (yyval.scr_colors) = (yyvsp[-3].scr_colors); (yyval.scr_colors).fg = (yyvsp[0].num); }
#line 2528 "cobol.tab.c"
    break;

  case 39: /* opt_colors: opt_colors BACKGROUND_COLOR opt_is NUMBER  */
#line 322 "cobol.y"
                                                { (yyval.scr_colors) = (yyvsp[-3].scr_colors); (yyval.scr_colors).bg = (yyvsp[0].num); }
#line 2534 "cobol.tab.c"
    break;

  case 40: /* screen_item: NUMBER BLANK SCREEN DOT  */
#line 326 "cobol.y"
                            {
        if (current_screen) current_screen->blank_screen = 1;
    }
#line 2542 "cobol.tab.c"
    break;

  case 41: /* screen_item: NUMBER BOX LINE NUMBER COLUMN NUMBER WIDTH NUMBER HEIGHT NUMBER opt_colors DOT  */
#line 329 "cobol.y"
                                                                                     {
        if (current_screen) {
            fprintf(out, "    { SCR_BOX, %d, %d, %d, %d, 0, %d, %d, NULL, NULL, NULL },\n",
                    (yyvsp[-8].num), (yyvsp[-6].num), (yyvsp[-4].num), (yyvsp[-2].num), (yyvsp[-1].scr_colors).fg, (yyvsp[-1].scr_colors).bg);
            current_screen->item_count++;
        }
    }
#line 2554 "cobol.tab.c"
    break;

  case 42: /* screen_item: NUMBER LINE NUMBER COLUMN NUMBER VALUE STRING_LITERAL opt_colors DOT  */
#line 336 "cobol.y"
                                                                           {
        if (current_screen) {
            fprintf(out, "    { SCR_LABEL, %d, %d, 0, 0, 0, %d, %d, %s, NULL, NULL },\n",
                    (yyvsp[-6].num), (yyvsp[-4].num), (yyvsp[-1].scr_colors).fg, (yyvsp[-1].scr_colors).bg, (yyvsp[-2].str));
            current_screen->item_count++;
        }
        free((yyvsp[-2].str));
    }
#line 2567 "cobol.tab.c"
    break;

  case 43: /* screen_item: NUMBER LINE NUMBER COLUMN NUMBER PIC PIC_PATTERN USING var_ref opt_occurs opt_colors DOT  */
#line 344 "cobol.y"
                                                                                               {
        Symbol *s = find_symbol((yyvsp[-3].var_ref).name);
        if (!s) {
            fprintf(stderr, "Fout op regel %d: Onbekende variabele '%s' in SCREEN SECTION\n", yylineno, (yyvsp[-3].var_ref).name);
            exit(1);
        }
        if (current_screen) {
            if ((yyvsp[-2].occurs_cnt) > 0) {
                /* Genereer automatisch $10 regels onder elkaar (LINE + i) voor array-elementen */
                for (int i = 0; i < (yyvsp[-2].occurs_cnt); i++) {
                    if (s->type == TYPE_STR) {
                        fprintf(out, "    { SCR_INPUT_STR, %d, %d, %d, 0, 0, %d, %d, NULL, %s[%d], NULL },\n",
                                (yyvsp[-9].num) + i, (yyvsp[-7].num), s->length, (yyvsp[-1].scr_colors).fg, (yyvsp[-1].scr_colors).bg, s->c_name, i);
                    } else {
                        fprintf(out, "    { SCR_INPUT_NUM, %d, %d, %d, 0, %d, %d, %d, NULL, NULL, &%s[%d] },\n",
                                (yyvsp[-9].num) + i, (yyvsp[-7].num), s->length, s->scale, (yyvsp[-1].scr_colors).fg, (yyvsp[-1].scr_colors).bg, s->c_name, i);
                    }
                    current_screen->item_count++;
                }
            } else {
                char ref[128];
                format_var_ref((yyvsp[-3].var_ref).name, (yyvsp[-3].var_ref).idx_var, (yyvsp[-3].var_ref).idx_num, ref);
                if (s->type == TYPE_STR) {
                    fprintf(out, "    { SCR_INPUT_STR, %d, %d, %d, 0, 0, %d, %d, NULL, %s, NULL },\n",
                            (yyvsp[-9].num), (yyvsp[-7].num), s->length, (yyvsp[-1].scr_colors).fg, (yyvsp[-1].scr_colors).bg, ref);
                } else {
                    fprintf(out, "    { SCR_INPUT_NUM, %d, %d, %d, 0, %d, %d, %d, NULL, NULL, &%s },\n",
                            (yyvsp[-9].num), (yyvsp[-7].num), s->length, s->scale, (yyvsp[-1].scr_colors).fg, (yyvsp[-1].scr_colors).bg, ref);
                }
                current_screen->item_count++;
            }
        }
        free((yyvsp[-5].str));
    }
#line 2606 "cobol.tab.c"
    break;

  case 44: /* screen_item: NUMBER LINE NUMBER COLUMN NUMBER PIC PIC_PATTERN FROM var_ref opt_occurs opt_colors DOT  */
#line 378 "cobol.y"
                                                                                              {
        Symbol *s = find_symbol((yyvsp[-3].var_ref).name);
        if (!s) {
            fprintf(stderr, "Fout op regel %d: Onbekende variabele '%s' in SCREEN SECTION\n", yylineno, (yyvsp[-3].var_ref).name);
            exit(1);
        }
        if (current_screen) {
            if ((yyvsp[-2].occurs_cnt) > 0) {
                /* Genereer automatisch $10 alleen-lezen regels onder elkaar */
                for (int i = 0; i < (yyvsp[-2].occurs_cnt); i++) {
                    if (s->type == TYPE_STR) {
                        fprintf(out, "    { SCR_OUTPUT_STR, %d, %d, %d, 0, 0, %d, %d, NULL, %s[%d], NULL },\n",
                                (yyvsp[-9].num) + i, (yyvsp[-7].num), s->length, (yyvsp[-1].scr_colors).fg, (yyvsp[-1].scr_colors).bg, s->c_name, i);
                    } else {
                        fprintf(out, "    { SCR_OUTPUT_NUM, %d, %d, %d, 0, %d, %d, %d, NULL, NULL, &%s[%d] },\n",
                                (yyvsp[-9].num) + i, (yyvsp[-7].num), s->length, s->scale, (yyvsp[-1].scr_colors).fg, (yyvsp[-1].scr_colors).bg, s->c_name, i);
                    }
                    current_screen->item_count++;
                }
            } else {
                char ref[128];
                format_var_ref((yyvsp[-3].var_ref).name, (yyvsp[-3].var_ref).idx_var, (yyvsp[-3].var_ref).idx_num, ref);
                if (s->type == TYPE_STR) {
                    fprintf(out, "    { SCR_OUTPUT_STR, %d, %d, %d, 0, 0, %d, %d, NULL, %s, NULL },\n",
                            (yyvsp[-9].num), (yyvsp[-7].num), s->length, (yyvsp[-1].scr_colors).fg, (yyvsp[-1].scr_colors).bg, ref);
                } else {
                    fprintf(out, "    { SCR_OUTPUT_NUM, %d, %d, %d, 0, %d, %d, %d, NULL, NULL, &%s },\n",
                            (yyvsp[-9].num), (yyvsp[-7].num), s->length, s->scale, (yyvsp[-1].scr_colors).fg, (yyvsp[-1].scr_colors).bg, ref);
                }
                current_screen->item_count++;
            }
        }
        free((yyvsp[-5].str));
    }
#line 2645 "cobol.tab.c"
    break;

  case 49: /* fd_entry: FD IDENTIFIER DOT NUMBER IDENTIFIER PIC PIC_PATTERN DOT  */
#line 425 "cobol.y"
                                                            {
        set_file_record((yyvsp[-6].str), (yyvsp[-3].str));
        char c_name[64];
        to_c_name((yyvsp[-3].str), c_name);
        int len = ((yyvsp[-1].str)[1] == '(') ? atoi((yyvsp[-1].str) + 2) : (int)strlen((yyvsp[-1].str));
        add_symbol((yyvsp[-3].str), TYPE_STR, len, 0, 0, 0, 0, (yyvsp[-1].str));
        fprintf(out, "char %s[%d] = \"\";\n", c_name, len + 1);
        current_01_record[0] = '\0';
        free((yyvsp[-6].str)); free((yyvsp[-3].str)); free((yyvsp[-1].str));
    }
#line 2660 "cobol.tab.c"
    break;

  case 50: /* $@1: %empty  */
#line 435 "cobol.y"
                                              {
        set_file_record((yyvsp[-4].str), (yyvsp[-1].str));
        add_symbol((yyvsp[-1].str), TYPE_STR, 0, 0, 0, 0, 0, "");
        strncpy(current_01_record, (yyvsp[-1].str), 63);
        current_01_record[63] = '\0';
        fprintf(out, "struct {\n");
        free((yyvsp[-4].str)); free((yyvsp[-1].str));
    }
#line 2673 "cobol.tab.c"
    break;

  case 51: /* fd_entry: FD IDENTIFIER DOT NUMBER IDENTIFIER DOT $@1 sub_fields  */
#line 442 "cobol.y"
                 {
        char c_name[64];
        to_c_name(current_01_record, c_name);
        fprintf(out, "} %s;\n", c_name);
        current_01_record[0] = '\0';
    }
#line 2684 "cobol.tab.c"
    break;

  case 52: /* field_name: IDENTIFIER  */
#line 451 "cobol.y"
                { (yyval.str) = (yyvsp[0].str); }
#line 2690 "cobol.tab.c"
    break;

  case 53: /* field_name: FILLER  */
#line 452 "cobol.y"
                { (yyval.str) = next_filler_name(); }
#line 2696 "cobol.tab.c"
    break;

  case 54: /* opt_sign: %empty  */
#line 456 "cobol.y"
                                        { (yyval.num) = 0; }
#line 2702 "cobol.tab.c"
    break;

  case 55: /* opt_sign: SIGN opt_is LEADING SEPARATE  */
#line 457 "cobol.y"
                                        { (yyval.num) = 1; }
#line 2708 "cobol.tab.c"
    break;

  case 56: /* opt_sign: SIGN opt_is TRAILING SEPARATE  */
#line 458 "cobol.y"
                                        { (yyval.num) = 2; }
#line 2714 "cobol.tab.c"
    break;

  case 59: /* sub_field: NUMBER field_name PIC PIC_PATTERN opt_sign DOT  */
#line 467 "cobol.y"
                                                   {
        int is_signed = (toupper((unsigned char)(yyvsp[-2].str)[0]) == 'S');
        const char *pat = is_signed ? (yyvsp[-2].str) + 1 : (yyvsp[-2].str);
        char pic_type = toupper((unsigned char)pat[0]);
        char c_name[64];
        to_c_name((yyvsp[-4].str), c_name);

        if (pic_type == '9' || pic_type == 'Z') {
            int int_digits = 0, scale = 0, after_sep = 0;
            for (int i = 0; pat[i] != '\0'; i++) {
                char c = toupper((unsigned char)pat[i]);
                if (c == 'V' || c == '.') after_sep = 1;
                else if (c == '9' || c == 'Z') {
                    int count = 1;
                    if (pat[i + 1] == '(') {
                        count = atoi(pat + i + 2);
                        while (pat[i] != ')' && pat[i] != '\0') i++;
                    }
                    if (after_sep) scale += count;
                    else int_digits += count;
                }
            }
            add_symbol((yyvsp[-4].str), TYPE_NUM, int_digits + scale, scale, 0, 0, is_signed, (yyvsp[-2].str));
            if ((yyvsp[-1].num) > 0) {
                Symbol *sym = find_symbol((yyvsp[-4].str));
                if (sym) sym->sign_separate = (yyvsp[-1].num);
            }
            fprintf(out, "    long long %s;\n", c_name);
        } else {
            int len = (pat[1] == '(') ? atoi(pat + 2) : (int)strlen(pat);
            add_symbol((yyvsp[-4].str), TYPE_STR, len, 0, 0, 0, 0, (yyvsp[-2].str));
            fprintf(out, "    char %s[%d];\n", c_name, len + 1);
        }
        set_symbol_parent((yyvsp[-4].str), current_01_record);
        strncpy(last_declared_var, (yyvsp[-4].str), 63);
        last_declared_var[63] = '\0';
        free((yyvsp[-4].str)); free((yyvsp[-2].str));
    }
#line 2757 "cobol.tab.c"
    break;

  case 60: /* sub_field: NUMBER field_name PIC NUMBER DOT  */
#line 505 "cobol.y"
                                       {
        char pic_buf[32];
        snprintf(pic_buf, sizeof(pic_buf), "%d", (yyvsp[-1].num));
        int len = (int)strlen(pic_buf);
        char c_name[64];
        to_c_name((yyvsp[-3].str), c_name);
        add_symbol((yyvsp[-3].str), TYPE_NUM, len, 0, 0, 0, 0, pic_buf);
        fprintf(out, "    long long %s;\n", c_name);
        set_symbol_parent((yyvsp[-3].str), current_01_record);
        strncpy(last_declared_var, (yyvsp[-3].str), 63);
        last_declared_var[63] = '\0';
        free((yyvsp[-3].str));
    }
#line 2775 "cobol.tab.c"
    break;

  case 62: /* working_storage: WORKING_STORAGE SECTION DOT var_declarations  */
#line 522 "cobol.y"
                                                   {
        flush_current_01_record();
    }
#line 2783 "cobol.tab.c"
    break;

  case 65: /* opt_occurs: %empty  */
#line 533 "cobol.y"
               { (yyval.occurs_cnt) = 0; }
#line 2789 "cobol.tab.c"
    break;

  case 66: /* opt_occurs: OCCURS NUMBER TIMES  */
#line 534 "cobol.y"
                          { (yyval.occurs_cnt) = (yyvsp[-1].num); }
#line 2795 "cobol.tab.c"
    break;

  case 67: /* opt_occurs: OCCURS NUMBER  */
#line 535 "cobol.y"
                    { (yyval.occurs_cnt) = (yyvsp[0].num); }
#line 2801 "cobol.tab.c"
    break;

  case 68: /* opt_redefines: %empty  */
#line 539 "cobol.y"
                              { (yyval.str) = NULL; }
#line 2807 "cobol.tab.c"
    break;

  case 69: /* opt_redefines: REDEFINES IDENTIFIER  */
#line 540 "cobol.y"
                              { (yyval.str) = (yyvsp[0].str); }
#line 2813 "cobol.tab.c"
    break;

  case 70: /* var_clauses: %empty  */
#line 544 "cobol.y"
               {
        memset(&(yyval.var_attrs), 0, sizeof((yyval.var_attrs)));
    }
#line 2821 "cobol.tab.c"
    break;

  case 71: /* var_clauses: var_clauses SIGN opt_is LEADING SEPARATE  */
#line 547 "cobol.y"
                                               {
        (yyval.var_attrs) = (yyvsp[-4].var_attrs);
        (yyval.var_attrs).sign_separate = 1;
    }
#line 2830 "cobol.tab.c"
    break;

  case 72: /* var_clauses: var_clauses SIGN opt_is TRAILING SEPARATE  */
#line 551 "cobol.y"
                                                {
        (yyval.var_attrs) = (yyvsp[-4].var_attrs);
        (yyval.var_attrs).sign_separate = 2;
    }
#line 2839 "cobol.tab.c"
    break;

  case 73: /* var_clauses: var_clauses OCCURS NUMBER TIMES  */
#line 555 "cobol.y"
                                      {
        (yyval.var_attrs) = (yyvsp[-3].var_attrs);
        (yyval.var_attrs).occurs_cnt = (yyvsp[-1].num);
    }
#line 2848 "cobol.tab.c"
    break;

  case 74: /* var_clauses: var_clauses OCCURS NUMBER  */
#line 559 "cobol.y"
                                {
        (yyval.var_attrs) = (yyvsp[-2].var_attrs);
        (yyval.var_attrs).occurs_cnt = (yyvsp[0].num);
    }
#line 2857 "cobol.tab.c"
    break;

  case 75: /* var_clauses: var_clauses INDEXED opt_by IDENTIFIER  */
#line 563 "cobol.y"
                                            {
        (yyval.var_attrs) = (yyvsp[-3].var_attrs);
        (yyval.var_attrs).idx_var = (yyvsp[0].str);
    }
#line 2866 "cobol.tab.c"
    break;

  case 76: /* var_clauses: var_clauses VALUE NUMBER  */
#line 567 "cobol.y"
                               {
        (yyval.var_attrs) = (yyvsp[-2].var_attrs);
        (yyval.var_attrs).has_val = 1; (yyval.var_attrs).is_dec = 0; (yyval.var_attrs).num_val = (yyvsp[0].num); (yyval.var_attrs).str_val = NULL;
    }
#line 2875 "cobol.tab.c"
    break;

  case 77: /* var_clauses: var_clauses VALUE DEC_LITERAL  */
#line 571 "cobol.y"
                                    {
        (yyval.var_attrs) = (yyvsp[-2].var_attrs);
        (yyval.var_attrs).has_val = 1; (yyval.var_attrs).is_dec = 1; (yyval.var_attrs).num_val = 0; (yyval.var_attrs).str_val = (yyvsp[0].str);
    }
#line 2884 "cobol.tab.c"
    break;

  case 78: /* var_clauses: var_clauses VALUE STRING_LITERAL  */
#line 575 "cobol.y"
                                       {
        (yyval.var_attrs) = (yyvsp[-2].var_attrs);
        (yyval.var_attrs).has_val = 1; (yyval.var_attrs).is_dec = 0; (yyval.var_attrs).num_val = 0; (yyval.var_attrs).str_val = (yyvsp[0].str);
    }
#line 2893 "cobol.tab.c"
    break;

  case 79: /* var_clauses: var_clauses VALUE SPACES_KW  */
#line 579 "cobol.y"
                                  {
        (yyval.var_attrs) = (yyvsp[-2].var_attrs);
        (yyval.var_attrs).has_val = 1; (yyval.var_attrs).is_dec = 0; (yyval.var_attrs).num_val = 0; (yyval.var_attrs).str_val = strdup("\"\"");
    }
#line 2902 "cobol.tab.c"
    break;

  case 80: /* var_clauses: var_clauses VALUE ZEROS_KW  */
#line 583 "cobol.y"
                                 {
        (yyval.var_attrs) = (yyvsp[-2].var_attrs);
        (yyval.var_attrs).has_val = 1; (yyval.var_attrs).is_dec = 0; (yyval.var_attrs).num_val = 0; (yyval.var_attrs).str_val = NULL;
    }
#line 2911 "cobol.tab.c"
    break;

  case 81: /* var_decl: NUMBER field_name opt_redefines DOT  */
#line 590 "cobol.y"
                                        {
        flush_current_01_record();
        add_symbol((yyvsp[-2].str), TYPE_STR, 0, 0, 0, 0, 0, "");
        if ((yyvsp[-1].str)) {
            set_symbol_redefines((yyvsp[-2].str), (yyvsp[-1].str));
            free((yyvsp[-1].str));
        }
        strncpy(current_01_record, (yyvsp[-2].str), 63);
        current_01_record[63] = '\0';
        fprintf(out, "struct {\n");
        free((yyvsp[-2].str));
    }
#line 2928 "cobol.tab.c"
    break;

  case 82: /* var_decl: NUMBER field_name opt_redefines PIC PIC_PATTERN var_clauses DOT  */
#line 602 "cobol.y"
                                                                      {
        if ((yyvsp[-6].num) == 1) flush_current_01_record();

        int in_group = (current_01_record[0] != '\0');
        int is_signed = (toupper((unsigned char)(yyvsp[-2].str)[0]) == 'S');
        const char *pat = is_signed ? (yyvsp[-2].str) + 1 : (yyvsp[-2].str);
        char pic_type = toupper((unsigned char)pat[0]);
        char c_name[64];
        to_c_name((yyvsp[-5].str), c_name);

        if (pic_type == '9' || pic_type == 'Z') {
            int is_edited = (strchr(pat, 'Z') != NULL || strchr(pat, 'z') != NULL || strchr(pat, '.') != NULL);
            int has_dot = (strchr(pat, '.') != NULL);
            int int_digits = 0, scale = 0, after_sep = 0;

            for (int i = 0; pat[i] != '\0'; i++) {
                char c = toupper((unsigned char)pat[i]);
                if (c == 'V' || c == '.') {
                    after_sep = 1;
                } else if (c == '9' || c == 'Z') {
                    int count = 1;
                    if (pat[i + 1] == '(') {
                        count = atoi(pat + i + 2);
                        while (pat[i] != ')' && pat[i] != '\0') i++;
                    }
                    if (after_sep) scale += count;
                    else int_digits += count;
                }
            }

            add_symbol((yyvsp[-5].str), TYPE_NUM, int_digits + scale, scale, is_edited, has_dot, is_signed, (yyvsp[-2].str));
            if ((yyvsp[-1].var_attrs).sign_separate > 0) {
                Symbol *sym = find_symbol((yyvsp[-5].str));
                if (sym) sym->sign_separate = (yyvsp[-1].var_attrs).sign_separate;
            }

            long long init_v = 0;
            if ((yyvsp[-1].var_attrs).has_val) {
                if ((yyvsp[-1].var_attrs).is_dec) {
                    init_v = parse_scaled_decimal((yyvsp[-1].var_attrs).str_val, scale);
                    free((yyvsp[-1].var_attrs).str_val);
                } else {
                    init_v = (long long)(yyvsp[-1].var_attrs).num_val * pow10_int(scale);
                }
            }

            if ((yyvsp[-1].var_attrs).occurs_cnt > 0) {
                set_symbol_occurs((yyvsp[-5].str), (yyvsp[-1].var_attrs).occurs_cnt);
                if (in_group) {
                    append_struct_init("{0}");
                    fprintf(out, "    long long %s[%d];\n", c_name, (yyvsp[-1].var_attrs).occurs_cnt);
                } else {
                    fprintf(out, "long long %s[%d] = {0};\n", c_name, (yyvsp[-1].var_attrs).occurs_cnt);
                }
            } else if (in_group) {
                char vbuf[64];
                snprintf(vbuf, sizeof(vbuf), "%lldLL", init_v);
                append_struct_init(vbuf);
                fprintf(out, "    long long %s;\n", c_name);
            } else {
                fprintf(out, "long long %s = %lldLL;\n", c_name, init_v);
            }
        } else {
            int len = (pat[1] == '(') ? atoi(pat + 2) : (int)strlen(pat);
            add_symbol((yyvsp[-5].str), TYPE_STR, len, 0, 0, 0, 0, (yyvsp[-2].str));
            if ((yyvsp[-1].var_attrs).occurs_cnt > 0) {
                set_symbol_occurs((yyvsp[-5].str), (yyvsp[-1].var_attrs).occurs_cnt);
                if ((yyvsp[-1].var_attrs).has_val && (yyvsp[-1].var_attrs).str_val) free((yyvsp[-1].var_attrs).str_val);
                if (in_group) {
                    append_struct_init("{{0}}");
                    fprintf(out, "    char %s[%d][%d];\n", c_name, (yyvsp[-1].var_attrs).occurs_cnt, len + 1);
                } else {
                    fprintf(out, "char %s[%d][%d] = {{0}};\n", c_name, (yyvsp[-1].var_attrs).occurs_cnt, len + 1);
                }
            } else if (in_group) {
                if ((yyvsp[-1].var_attrs).has_val && (yyvsp[-1].var_attrs).str_val) {
                    append_struct_init((yyvsp[-1].var_attrs).str_val);
                    free((yyvsp[-1].var_attrs).str_val);
                } else {
                    append_struct_init("\"\"");
                }
                fprintf(out, "    char %s[%d];\n", c_name, len + 1);
            } else {
                if ((yyvsp[-1].var_attrs).has_val && (yyvsp[-1].var_attrs).str_val) {
                    fprintf(out, "char %s[%d] = %s;\n", c_name, len + 1, (yyvsp[-1].var_attrs).str_val);
                    free((yyvsp[-1].var_attrs).str_val);
                } else {
                    fprintf(out, "char %s[%d] = \"\";\n", c_name, len + 1);
                }
            }
        }

        if ((yyvsp[-1].var_attrs).idx_var) {
            char idx_c[64];
            to_c_name((yyvsp[-1].var_attrs).idx_var, idx_c);
            add_symbol((yyvsp[-1].var_attrs).idx_var, TYPE_NUM, 4, 0, 0, 0, 1, "S9(4)");
            if (in_group) {
                append_struct_init("1LL");
                fprintf(out, "    long long %s;\n", idx_c);
                set_symbol_parent((yyvsp[-1].var_attrs).idx_var, current_01_record);
            } else {
                fprintf(out, "long long %s = 1LL;\n", idx_c);
            }
            set_symbol_index_var((yyvsp[-5].str), (yyvsp[-1].var_attrs).idx_var);
            free((yyvsp[-1].var_attrs).idx_var);
        }

        if ((yyvsp[-4].str)) {
            set_symbol_redefines((yyvsp[-5].str), (yyvsp[-4].str));
            free((yyvsp[-4].str));
        }
        if (in_group) {
            set_symbol_parent((yyvsp[-5].str), current_01_record);
        }
        strncpy(last_declared_var, (yyvsp[-5].str), 63);
        last_declared_var[63] = '\0';
        free((yyvsp[-5].str));
        free((yyvsp[-2].str));
    }
#line 3052 "cobol.tab.c"
    break;

  case 83: /* var_decl: NUMBER field_name opt_redefines PIC NUMBER var_clauses DOT  */
#line 721 "cobol.y"
                                                                 {
        if ((yyvsp[-6].num) == 1) flush_current_01_record();

        int in_group = (current_01_record[0] != '\0');
        char pic_buf[32];
        snprintf(pic_buf, sizeof(pic_buf), "%d", (yyvsp[-2].num));
        int len = (int)strlen(pic_buf);
        char c_name[64];
        to_c_name((yyvsp[-5].str), c_name);
        add_symbol((yyvsp[-5].str), TYPE_NUM, len, 0, 0, 0, 0, pic_buf);
        long long init_v = ((yyvsp[-1].var_attrs).has_val && !(yyvsp[-1].var_attrs).is_dec) ? (long long)(yyvsp[-1].var_attrs).num_val : 0;
        if ((yyvsp[-1].var_attrs).has_val && (yyvsp[-1].var_attrs).is_dec && (yyvsp[-1].var_attrs).str_val) free((yyvsp[-1].var_attrs).str_val);

        if ((yyvsp[-4].str)) {
            set_symbol_redefines((yyvsp[-5].str), (yyvsp[-4].str));
            free((yyvsp[-4].str));
        }
        if (in_group) {
            char vbuf[64];
            snprintf(vbuf, sizeof(vbuf), "%lldLL", init_v);
            append_struct_init(vbuf);
            fprintf(out, "    long long %s;\n", c_name);
            set_symbol_parent((yyvsp[-5].str), current_01_record);
        } else {
            fprintf(out, "long long %s = %lldLL;\n", c_name, init_v);
        }
        strncpy(last_declared_var, (yyvsp[-5].str), 63);
        last_declared_var[63] = '\0';
        free((yyvsp[-5].str));
    }
#line 3087 "cobol.tab.c"
    break;

  case 84: /* var_decl: NUMBER IDENTIFIER VALUE NUMBER DOT  */
#line 751 "cobol.y"
                                         {
        if ((yyvsp[-4].num) != 88 || last_declared_var[0] == '\0') {
            fprintf(stderr, "Fout op regel %d: Ongeldige 88-level declaratie '%s'\n", yylineno, (yyvsp[-3].str));
            exit(1);
        }
        add_cond88((yyvsp[-3].str), last_declared_var, 1, (yyvsp[-1].num), NULL);
        free((yyvsp[-3].str));
    }
#line 3100 "cobol.tab.c"
    break;

  case 85: /* var_decl: NUMBER IDENTIFIER VALUE STRING_LITERAL DOT  */
#line 759 "cobol.y"
                                                 {
        if ((yyvsp[-4].num) != 88 || last_declared_var[0] == '\0') {
            fprintf(stderr, "Fout op regel %d: Ongeldige 88-level declaratie '%s'\n", yylineno, (yyvsp[-3].str));
            exit(1);
        }
        add_cond88((yyvsp[-3].str), last_declared_var, 0, 0, (yyvsp[-1].str));
        free((yyvsp[-3].str)); free((yyvsp[-1].str));
    }
#line 3113 "cobol.tab.c"
    break;

  case 86: /* var_decl: NUMBER IDENTIFIER VALUE SPACES_KW DOT  */
#line 767 "cobol.y"
                                            {
        if ((yyvsp[-4].num) != 88 || last_declared_var[0] == '\0') {
            fprintf(stderr, "Fout op regel %d: Ongeldige 88-level declaratie '%s'\n", yylineno, (yyvsp[-3].str));
            exit(1);
        }
        add_cond88((yyvsp[-3].str), last_declared_var, 0, 0, "\"\"");
        free((yyvsp[-3].str));
    }
#line 3126 "cobol.tab.c"
    break;

  case 87: /* var_decl: NUMBER IDENTIFIER VALUE ZEROS_KW DOT  */
#line 775 "cobol.y"
                                           {
        if ((yyvsp[-4].num) != 88 || last_declared_var[0] == '\0') {
            fprintf(stderr, "Fout op regel %d: Ongeldige 88-level declaratie '%s'\n", yylineno, (yyvsp[-3].str));
            exit(1);
        }
        add_cond88((yyvsp[-3].str), last_declared_var, 1, 0, NULL);
        free((yyvsp[-3].str));
    }
#line 3139 "cobol.tab.c"
    break;

  case 88: /* var_ref: IDENTIFIER  */
#line 786 "cobol.y"
               {
        (yyval.var_ref) = make_var_ref((yyvsp[0].str), NULL, 0);
        free((yyvsp[0].str));
    }
#line 3148 "cobol.tab.c"
    break;

  case 89: /* var_ref: IDENTIFIER LPAREN NUMBER RPAREN  */
#line 790 "cobol.y"
                                      {
        (yyval.var_ref) = make_var_ref((yyvsp[-3].str), NULL, (yyvsp[-1].num));
        free((yyvsp[-3].str));
    }
#line 3157 "cobol.tab.c"
    break;

  case 90: /* var_ref: IDENTIFIER LPAREN IDENTIFIER RPAREN  */
#line 794 "cobol.y"
                                          {
        (yyval.var_ref) = make_var_ref((yyvsp[-3].str), (yyvsp[-1].str), 0);
        free((yyvsp[-3].str)); free((yyvsp[-1].str));
    }
#line 3166 "cobol.tab.c"
    break;

  case 91: /* proc_division: PROCEDURE DIVISION opt_proc_using DOT top_statements  */
#line 801 "cobol.y"
                                                         {
        generate_c_code((yyvsp[0].node), out);
    }
#line 3174 "cobol.tab.c"
    break;

  case 94: /* proc_using_list: IDENTIFIER  */
#line 812 "cobol.y"
               {
        Symbol *s = find_symbol((yyvsp[0].str));
        if (!s || !s->is_linkage) {
            fprintf(stderr, "Fout op regel %d: USING parameter '%s' moet in LINKAGE SECTION staan\n", yylineno, (yyvsp[0].str));
            exit(1);
        }
        add_proc_using((yyvsp[0].str));
        free((yyvsp[0].str));
    }
#line 3188 "cobol.tab.c"
    break;

  case 95: /* proc_using_list: proc_using_list IDENTIFIER  */
#line 821 "cobol.y"
                                 {
        Symbol *s = find_symbol((yyvsp[0].str));
        if (!s || !s->is_linkage) {
            fprintf(stderr, "Fout op regel %d: USING parameter '%s' moet in LINKAGE SECTION staan\n", yylineno, (yyvsp[0].str));
            exit(1);
        }
        add_proc_using((yyvsp[0].str));
        free((yyvsp[0].str));
    }
#line 3202 "cobol.tab.c"
    break;

  case 96: /* top_statements: plain_statements paragraphs  */
#line 833 "cobol.y"
                                {
        (yyval.node) = append_node((yyvsp[-1].node), (yyvsp[0].node));
    }
#line 3210 "cobol.tab.c"
    break;

  case 97: /* plain_statements: %empty  */
#line 839 "cobol.y"
               { (yyval.node) = NULL; }
#line 3216 "cobol.tab.c"
    break;

  case 98: /* plain_statements: plain_statements plain_statement  */
#line 840 "cobol.y"
                                       { (yyval.node) = append_node((yyvsp[-1].node), (yyvsp[0].node)); }
#line 3222 "cobol.tab.c"
    break;

  case 99: /* plain_statement: stmt_core DOT  */
#line 844 "cobol.y"
                  { (yyval.node) = (yyvsp[-1].node); }
#line 3228 "cobol.tab.c"
    break;

  case 100: /* paragraphs: %empty  */
#line 848 "cobol.y"
               { (yyval.node) = NULL; }
#line 3234 "cobol.tab.c"
    break;

  case 101: /* paragraphs: paragraphs paragraph  */
#line 849 "cobol.y"
                           { (yyval.node) = append_node((yyvsp[-1].node), (yyvsp[0].node)); }
#line 3240 "cobol.tab.c"
    break;

  case 102: /* paragraph: IDENTIFIER DOT plain_statements  */
#line 853 "cobol.y"
                                    {
        (yyval.node) = new_paragraph((yyvsp[-2].str), (yyvsp[0].node));
        free((yyvsp[-2].str));
    }
#line 3249 "cobol.tab.c"
    break;

  case 103: /* inner_statements: %empty  */
#line 860 "cobol.y"
               { (yyval.node) = NULL; }
#line 3255 "cobol.tab.c"
    break;

  case 104: /* inner_statements: inner_statements stmt_core  */
#line 861 "cobol.y"
                                 { (yyval.node) = append_node((yyvsp[-1].node), (yyvsp[0].node)); }
#line 3261 "cobol.tab.c"
    break;

  case 105: /* rel_op: EQ  */
#line 865 "cobol.y"
         { (yyval.str) = "=="; }
#line 3267 "cobol.tab.c"
    break;

  case 106: /* rel_op: GT  */
#line 866 "cobol.y"
         { (yyval.str) = ">"; }
#line 3273 "cobol.tab.c"
    break;

  case 107: /* rel_op: LT  */
#line 867 "cobol.y"
         { (yyval.str) = "<"; }
#line 3279 "cobol.tab.c"
    break;

  case 108: /* rel_op: GE  */
#line 868 "cobol.y"
         { (yyval.str) = ">="; }
#line 3285 "cobol.tab.c"
    break;

  case 109: /* rel_op: LE  */
#line 869 "cobol.y"
         { (yyval.str) = "<="; }
#line 3291 "cobol.tab.c"
    break;

  case 110: /* rel_op: NE  */
#line 870 "cobol.y"
         { (yyval.str) = "!="; }
#line 3297 "cobol.tab.c"
    break;

  case 111: /* simple_condition: var_ref rel_op NUMBER  */
#line 874 "cobol.y"
                          {
        memset(&(yyval.simple_cond), 0, sizeof((yyval.simple_cond)));
        (yyval.simple_cond).left_ref = (yyvsp[-2].var_ref);
        strncpy((yyval.simple_cond).op, (yyvsp[-1].str), 3); (yyval.simple_cond).op[3] = '\0';
        (yyval.simple_cond).right_type = OP_NUM;
        (yyval.simple_cond).right_num = (yyvsp[0].num);
    }
#line 3309 "cobol.tab.c"
    break;

  case 112: /* simple_condition: var_ref rel_op DEC_LITERAL  */
#line 881 "cobol.y"
                                 {
        memset(&(yyval.simple_cond), 0, sizeof((yyval.simple_cond)));
        (yyval.simple_cond).left_ref = (yyvsp[-2].var_ref);
        strncpy((yyval.simple_cond).op, (yyvsp[-1].str), 3); (yyval.simple_cond).op[3] = '\0';
        (yyval.simple_cond).right_type = OP_DEC;
        (yyval.simple_cond).right_dec = (yyvsp[0].str);
    }
#line 3321 "cobol.tab.c"
    break;

  case 113: /* simple_condition: var_ref rel_op STRING_LITERAL  */
#line 888 "cobol.y"
                                    {
        memset(&(yyval.simple_cond), 0, sizeof((yyval.simple_cond)));
        (yyval.simple_cond).left_ref = (yyvsp[-2].var_ref);
        strncpy((yyval.simple_cond).op, (yyvsp[-1].str), 3); (yyval.simple_cond).op[3] = '\0';
        (yyval.simple_cond).right_type = OP_STR;
        (yyval.simple_cond).right_str = (yyvsp[0].str);
    }
#line 3333 "cobol.tab.c"
    break;

  case 114: /* simple_condition: var_ref rel_op var_ref  */
#line 895 "cobol.y"
                             {
        memset(&(yyval.simple_cond), 0, sizeof((yyval.simple_cond)));
        (yyval.simple_cond).left_ref = (yyvsp[-2].var_ref);
        strncpy((yyval.simple_cond).op, (yyvsp[-1].str), 3); (yyval.simple_cond).op[3] = '\0';
        (yyval.simple_cond).right_type = OP_VAR;
        (yyval.simple_cond).right_ref = (yyvsp[0].var_ref);
    }
#line 3345 "cobol.tab.c"
    break;

  case 115: /* simple_condition: var_ref  */
#line 902 "cobol.y"
              {
        Cond88Entry *c88 = find_cond88((yyvsp[0].var_ref).name);
        if (!c88) {
            fprintf(stderr, "Fout op regel %d: '%s' is geen geldige 88-level conditienaam\n", yylineno, (yyvsp[0].var_ref).name);
            exit(1);
        }
        memset(&(yyval.simple_cond), 0, sizeof((yyval.simple_cond)));
        (yyval.simple_cond).left_ref = make_var_ref(c88->parent_var, (yyvsp[0].var_ref).idx_var, (yyvsp[0].var_ref).idx_num);
        strcpy((yyval.simple_cond).op, "==");
        if (c88->is_num) {
            (yyval.simple_cond).right_type = OP_NUM;
            (yyval.simple_cond).right_num = c88->num_val;
        } else {
            (yyval.simple_cond).right_type = OP_STR;
            (yyval.simple_cond).right_str = strdup(c88->str_val);
        }
    }
#line 3367 "cobol.tab.c"
    break;

  case 116: /* simple_condition: NOT var_ref  */
#line 919 "cobol.y"
                  {
        Cond88Entry *c88 = find_cond88((yyvsp[0].var_ref).name);
        if (!c88) {
            fprintf(stderr, "Fout op regel %d: '%s' is geen geldige 88-level conditienaam\n", yylineno, (yyvsp[0].var_ref).name);
            exit(1);
        }
        memset(&(yyval.simple_cond), 0, sizeof((yyval.simple_cond)));
        (yyval.simple_cond).left_ref = make_var_ref(c88->parent_var, (yyvsp[0].var_ref).idx_var, (yyvsp[0].var_ref).idx_num);
        strcpy((yyval.simple_cond).op, "!=");
        if (c88->is_num) {
            (yyval.simple_cond).right_type = OP_NUM;
            (yyval.simple_cond).right_num = c88->num_val;
        } else {
            (yyval.simple_cond).right_type = OP_STR;
            (yyval.simple_cond).right_str = strdup(c88->str_val);
        }
    }
#line 3389 "cobol.tab.c"
    break;

  case 117: /* condition: simple_condition  */
#line 939 "cobol.y"
                     {
        (yyval.cond) = new_cond_simple((yyvsp[0].simple_cond));
    }
#line 3397 "cobol.tab.c"
    break;

  case 118: /* condition: condition AND condition  */
#line 942 "cobol.y"
                              {
        (yyval.cond) = new_cond_logic(COND_AND, (yyvsp[-2].cond), (yyvsp[0].cond));
    }
#line 3405 "cobol.tab.c"
    break;

  case 119: /* condition: condition OR condition  */
#line 945 "cobol.y"
                             {
        (yyval.cond) = new_cond_logic(COND_OR, (yyvsp[-2].cond), (yyvsp[0].cond));
    }
#line 3413 "cobol.tab.c"
    break;

  case 120: /* condition: LPAREN condition RPAREN  */
#line 948 "cobol.y"
                              {
        (yyval.cond) = (yyvsp[-1].cond);
    }
#line 3421 "cobol.tab.c"
    break;

  case 121: /* stmt_core: DISPLAY display_items opt_no_advancing  */
#line 954 "cobol.y"
                                           {
        if ((yyvsp[-1].disp_item) && (yyvsp[-1].disp_item)->next == NULL && !(yyvsp[-1].disp_item)->is_literal &&
            (yyvsp[-1].disp_item)->var_ref.idx_num == 0 && (yyvsp[-1].disp_item)->var_ref.idx_var[0] == '\0' &&
            find_screen((yyvsp[-1].disp_item)->var_ref.name) != NULL) {
            (yyval.node) = new_display_screen((yyvsp[-1].disp_item)->var_ref.name);
        } else {
            (yyval.node) = new_display_list((yyvsp[-1].disp_item), (yyvsp[0].num));
        }
    }
#line 3435 "cobol.tab.c"
    break;

  case 122: /* stmt_core: SET var_ref TO TRUE_KW  */
#line 963 "cobol.y"
                             {
        Cond88Entry *c88 = find_cond88((yyvsp[-2].var_ref).name);
        if (!c88) {
            fprintf(stderr, "Fout op regel %d: Onbekende 88-level conditienaam '%s' bij SET\n", yylineno, (yyvsp[-2].var_ref).name);
            exit(1);
        }
        VarRef target = make_var_ref(c88->parent_var, (yyvsp[-2].var_ref).idx_var, (yyvsp[-2].var_ref).idx_num);
        if (c88->is_num) {
            (yyval.node) = new_move_num(target, c88->num_val);
        } else {
            (yyval.node) = new_move_str(target, strdup(c88->str_val));
        }
    }
#line 3453 "cobol.tab.c"
    break;

  case 123: /* stmt_core: INITIALIZE var_ref  */
#line 976 "cobol.y"
                         {
        if (!find_symbol((yyvsp[0].var_ref).name)) {
            fprintf(stderr, "Fout op regel %d: Onbekende variabele '%s' in INITIALIZE\n", yylineno, (yyvsp[0].var_ref).name);
            exit(1);
        }
        (yyval.node) = new_initialize((yyvsp[0].var_ref));
    }
#line 3465 "cobol.tab.c"
    break;

  case 124: /* stmt_core: ACCEPT var_ref FROM accept_dt_source  */
#line 983 "cobol.y"
                                           {
        if (!find_symbol((yyvsp[-2].var_ref).name)) {
            fprintf(stderr, "Fout op regel %d: Onbekende variabele '%s' bij ACCEPT\n", yylineno, (yyvsp[-2].var_ref).name);
            exit(1);
        }
        (yyval.node) = new_accept_datetime((yyvsp[-2].var_ref), (yyvsp[0].num));
    }
#line 3477 "cobol.tab.c"
    break;

  case 125: /* stmt_core: ACCEPT var_ref  */
#line 990 "cobol.y"
                     {
        if ((yyvsp[0].var_ref).idx_num == 0 && (yyvsp[0].var_ref).idx_var[0] == '\0' && find_screen((yyvsp[0].var_ref).name) != NULL) {
            (yyval.node) = new_accept_screen((yyvsp[0].var_ref).name);
        } else if (find_symbol((yyvsp[0].var_ref).name) != NULL) {
            (yyval.node) = new_accept_var((yyvsp[0].var_ref));
        } else {
            fprintf(stderr, "Fout op regel %d: Onbekend scherm of variabele '%s' bij ACCEPT\n", yylineno, (yyvsp[0].var_ref).name);
            exit(1);
        }
    }
#line 3492 "cobol.tab.c"
    break;

  case 126: /* stmt_core: INSPECT var_ref TALLYING var_ref FOR CHARACTERS  */
#line 1000 "cobol.y"
                                                      {
        VarRef empty = {0};
        (yyval.node) = new_inspect_tally((yyvsp[-4].var_ref), (yyvsp[-2].var_ref), 3, 1, NULL, empty);
    }
#line 3501 "cobol.tab.c"
    break;

  case 127: /* stmt_core: INSPECT var_ref TALLYING var_ref FOR inspect_mode STRING_LITERAL  */
#line 1004 "cobol.y"
                                                                       {
        VarRef empty = {0};
        (yyval.node) = new_inspect_tally((yyvsp[-5].var_ref), (yyvsp[-3].var_ref), (yyvsp[-1].num), 1, (yyvsp[0].str), empty);
    }
#line 3510 "cobol.tab.c"
    break;

  case 128: /* stmt_core: INSPECT var_ref TALLYING var_ref FOR inspect_mode var_ref  */
#line 1008 "cobol.y"
                                                                {
        (yyval.node) = new_inspect_tally((yyvsp[-5].var_ref), (yyvsp[-3].var_ref), (yyvsp[-1].num), 0, NULL, (yyvsp[0].var_ref));
    }
#line 3518 "cobol.tab.c"
    break;

  case 129: /* stmt_core: INSPECT var_ref REPLACING inspect_mode STRING_LITERAL BY STRING_LITERAL  */
#line 1011 "cobol.y"
                                                                              {
        VarRef empty = {0};
        (yyval.node) = new_inspect_replace((yyvsp[-5].var_ref), (yyvsp[-3].num), 1, (yyvsp[-2].str), empty, 1, (yyvsp[0].str), empty);
    }
#line 3527 "cobol.tab.c"
    break;

  case 130: /* stmt_core: INSPECT var_ref REPLACING inspect_mode var_ref BY STRING_LITERAL  */
#line 1015 "cobol.y"
                                                                       {
        VarRef empty = {0};
        (yyval.node) = new_inspect_replace((yyvsp[-5].var_ref), (yyvsp[-3].num), 0, NULL, (yyvsp[-2].var_ref), 1, (yyvsp[0].str), empty);
    }
#line 3536 "cobol.tab.c"
    break;

  case 131: /* stmt_core: INSPECT var_ref REPLACING inspect_mode STRING_LITERAL BY var_ref  */
#line 1019 "cobol.y"
                                                                       {
        VarRef empty = {0};
        (yyval.node) = new_inspect_replace((yyvsp[-5].var_ref), (yyvsp[-3].num), 1, (yyvsp[-2].str), empty, 0, NULL, (yyvsp[0].var_ref));
    }
#line 3545 "cobol.tab.c"
    break;

  case 132: /* stmt_core: INSPECT var_ref REPLACING inspect_mode var_ref BY var_ref  */
#line 1023 "cobol.y"
                                                                {
        (yyval.node) = new_inspect_replace((yyvsp[-5].var_ref), (yyvsp[-3].num), 0, NULL, (yyvsp[-2].var_ref), 0, NULL, (yyvsp[0].var_ref));
    }
#line 3553 "cobol.tab.c"
    break;

  case 133: /* stmt_core: MOVE NUMBER TO var_ref  */
#line 1026 "cobol.y"
                             {
        Symbol *s = find_symbol((yyvsp[0].var_ref).name);
        if (!s || s->type != TYPE_NUM) {
            fprintf(stderr, "Fout op regel %d: Kan getal niet plaatsen in '%s'\n", yylineno, (yyvsp[0].var_ref).name);
            exit(1);
        }
        (yyval.node) = new_move_num((yyvsp[0].var_ref), (yyvsp[-2].num));
    }
#line 3566 "cobol.tab.c"
    break;

  case 134: /* stmt_core: MOVE DEC_LITERAL TO var_ref  */
#line 1034 "cobol.y"
                                  {
        Symbol *s = find_symbol((yyvsp[0].var_ref).name);
        if (!s || s->type != TYPE_NUM) {
            fprintf(stderr, "Fout op regel %d: Kan bedrag niet plaatsen in '%s'\n", yylineno, (yyvsp[0].var_ref).name);
            exit(1);
        }
        (yyval.node) = new_move_dec((yyvsp[0].var_ref), (yyvsp[-2].str));
    }
#line 3579 "cobol.tab.c"
    break;

  case 135: /* stmt_core: MOVE var_ref TO var_ref  */
#line 1042 "cobol.y"
                              {
        Symbol *src = find_symbol((yyvsp[-2].var_ref).name);
        Symbol *dest = find_symbol((yyvsp[0].var_ref).name);
        if (!src || !dest) {
            fprintf(stderr, "Fout op regel %d: Onbekende variabele in MOVE\n", yylineno);
            exit(1);
        }
        if (src->type != dest->type) {
            fprintf(stderr, "Fout op regel %d: Kan '%s' niet kopiëren naar '%s' (ongelijk type)\n", yylineno, (yyvsp[-2].var_ref).name, (yyvsp[0].var_ref).name);
            exit(1);
        }
        (yyval.node) = new_move_var((yyvsp[-2].var_ref), (yyvsp[0].var_ref));
    }
#line 3597 "cobol.tab.c"
    break;

  case 136: /* stmt_core: MOVE STRING_LITERAL TO var_ref  */
#line 1055 "cobol.y"
                                     {
        Symbol *s = find_symbol((yyvsp[0].var_ref).name);
        if (!s || s->type != TYPE_STR) {
            fprintf(stderr, "Fout op regel %d: Kan tekst niet plaatsen in '%s'\n", yylineno, (yyvsp[0].var_ref).name);
            exit(1);
        }
        (yyval.node) = new_move_str((yyvsp[0].var_ref), (yyvsp[-2].str));
    }
#line 3610 "cobol.tab.c"
    break;

  case 137: /* stmt_core: MOVE SPACES_KW TO var_ref  */
#line 1063 "cobol.y"
                                {
        Symbol *s = find_symbol((yyvsp[0].var_ref).name);
        if (!s || s->type != TYPE_STR) {
            fprintf(stderr, "Fout op regel %d: Kan SPACES niet plaatsen in '%s'\n", yylineno, (yyvsp[0].var_ref).name);
            exit(1);
        }
        (yyval.node) = new_move_str((yyvsp[0].var_ref), strdup("\"\""));
    }
#line 3623 "cobol.tab.c"
    break;

  case 138: /* stmt_core: MOVE ZEROS_KW TO var_ref  */
#line 1071 "cobol.y"
                               {
        Symbol *s = find_symbol((yyvsp[0].var_ref).name);
        if (!s || s->type != TYPE_NUM) {
            fprintf(stderr, "Fout op regel %d: Kan ZEROS niet plaatsen in '%s'\n", yylineno, (yyvsp[0].var_ref).name);
            exit(1);
        }
        (yyval.node) = new_move_num((yyvsp[0].var_ref), 0);
    }
#line 3636 "cobol.tab.c"
    break;

  case 139: /* stmt_core: ADD arith_operand TO var_ref  */
#line 1079 "cobol.y"
                                   {
        Symbol *s = find_symbol((yyvsp[0].var_ref).name);
        if (!s || s->type != TYPE_NUM) {
            fprintf(stderr, "Fout op regel %d: Kan niet optellen bij '%s'\n", yylineno, (yyvsp[0].var_ref).name);
            exit(1);
        }
        VarRef empty = {0};
        (yyval.node) = new_add_stmt((yyvsp[-2].expr), (yyvsp[0].var_ref), 0, empty);
    }
#line 3650 "cobol.tab.c"
    break;

  case 140: /* stmt_core: ADD arith_operand TO var_ref GIVING var_ref  */
#line 1088 "cobol.y"
                                                  {
        Symbol *s1 = find_symbol((yyvsp[-2].var_ref).name);
        Symbol *s2 = find_symbol((yyvsp[0].var_ref).name);
        if (!s1 || s1->type != TYPE_NUM || !s2 || s2->type != TYPE_NUM) {
            fprintf(stderr, "Fout op regel %d: Ongeldige numerieke variabele in ADD ... GIVING\n", yylineno);
            exit(1);
        }
        (yyval.node) = new_add_stmt((yyvsp[-4].expr), (yyvsp[-2].var_ref), 1, (yyvsp[0].var_ref));
    }
#line 3664 "cobol.tab.c"
    break;

  case 141: /* stmt_core: SUBTRACT arith_operand FROM var_ref  */
#line 1097 "cobol.y"
                                          {
        Symbol *s = find_symbol((yyvsp[0].var_ref).name);
        if (!s || s->type != TYPE_NUM) {
            fprintf(stderr, "Fout op regel %d: Kan niet aftrekken van '%s'\n", yylineno, (yyvsp[0].var_ref).name);
            exit(1);
        }
        VarRef empty = {0};
        (yyval.node) = new_sub_stmt((yyvsp[-2].expr), (yyvsp[0].var_ref), 0, empty);
    }
#line 3678 "cobol.tab.c"
    break;

  case 142: /* stmt_core: SUBTRACT arith_operand FROM var_ref GIVING var_ref  */
#line 1106 "cobol.y"
                                                         {
        Symbol *s1 = find_symbol((yyvsp[-2].var_ref).name);
        Symbol *s2 = find_symbol((yyvsp[0].var_ref).name);
        if (!s1 || s1->type != TYPE_NUM || !s2 || s2->type != TYPE_NUM) {
            fprintf(stderr, "Fout op regel %d: Ongeldige numerieke variabele in SUBTRACT ... GIVING\n", yylineno);
            exit(1);
        }
        (yyval.node) = new_sub_stmt((yyvsp[-4].expr), (yyvsp[-2].var_ref), 1, (yyvsp[0].var_ref));
    }
#line 3692 "cobol.tab.c"
    break;

  case 143: /* stmt_core: MULTIPLY var_ref BY arith_operand  */
#line 1115 "cobol.y"
                                        {
        Symbol *s = find_symbol((yyvsp[-2].var_ref).name);
        if (!s || s->type != TYPE_NUM) {
            fprintf(stderr, "Fout op regel %d: Kan '%s' niet vermenigvuldigen\n", yylineno, (yyvsp[-2].var_ref).name);
            exit(1);
        }
        VarRef empty = {0};
        (yyval.node) = new_mul_stmt((yyvsp[0].expr), (yyvsp[-2].var_ref), 0, empty);
    }
#line 3706 "cobol.tab.c"
    break;

  case 144: /* stmt_core: MULTIPLY var_ref BY arith_operand GIVING var_ref  */
#line 1124 "cobol.y"
                                                       {
        Symbol *s1 = find_symbol((yyvsp[-4].var_ref).name);
        Symbol *s2 = find_symbol((yyvsp[0].var_ref).name);
        if (!s1 || s1->type != TYPE_NUM || !s2 || s2->type != TYPE_NUM) {
            fprintf(stderr, "Fout op regel %d: Ongeldige numerieke variabele in MULTIPLY ... GIVING\n", yylineno);
            exit(1);
        }
        (yyval.node) = new_mul_stmt((yyvsp[-2].expr), (yyvsp[-4].var_ref), 1, (yyvsp[0].var_ref));
    }
#line 3720 "cobol.tab.c"
    break;

  case 145: /* stmt_core: DIVIDE arith_operand INTO var_ref  */
#line 1133 "cobol.y"
                                        {
        Symbol *s = find_symbol((yyvsp[0].var_ref).name);
        if (!s || s->type != TYPE_NUM) {
            fprintf(stderr, "Fout op regel %d: Kan '%s' niet delen\n", yylineno, (yyvsp[0].var_ref).name);
            exit(1);
        }
        VarRef empty = {0};
        (yyval.node) = new_div_stmt((yyvsp[-2].expr), (yyvsp[0].var_ref), 0, empty);
    }
#line 3734 "cobol.tab.c"
    break;

  case 146: /* stmt_core: DIVIDE arith_operand INTO var_ref GIVING var_ref  */
#line 1142 "cobol.y"
                                                       {
        Symbol *s1 = find_symbol((yyvsp[-2].var_ref).name);
        Symbol *s2 = find_symbol((yyvsp[0].var_ref).name);
        if (!s1 || s1->type != TYPE_NUM || !s2 || s2->type != TYPE_NUM) {
            fprintf(stderr, "Fout op regel %d: Ongeldige numerieke variabele in DIVIDE ... GIVING\n", yylineno);
            exit(1);
        }
        (yyval.node) = new_div_stmt((yyvsp[-4].expr), (yyvsp[-2].var_ref), 1, (yyvsp[0].var_ref));
    }
#line 3748 "cobol.tab.c"
    break;

  case 147: /* stmt_core: DIVIDE var_ref BY arith_operand GIVING var_ref  */
#line 1151 "cobol.y"
                                                     {
        Symbol *s1 = find_symbol((yyvsp[-4].var_ref).name);
        Symbol *s2 = find_symbol((yyvsp[0].var_ref).name);
        if (!s1 || s1->type != TYPE_NUM || !s2 || s2->type != TYPE_NUM) {
            fprintf(stderr, "Fout op regel %d: Ongeldige numerieke variabele in DIVIDE ... BY ... GIVING\n", yylineno);
            exit(1);
        }
        (yyval.node) = new_div_stmt((yyvsp[-2].expr), (yyvsp[-4].var_ref), 1, (yyvsp[0].var_ref));
    }
#line 3762 "cobol.tab.c"
    break;

  case 148: /* stmt_core: IF condition inner_statements END_IF  */
#line 1160 "cobol.y"
                                           {
        (yyval.node) = new_if((yyvsp[-2].cond), (yyvsp[-1].node), NULL);
    }
#line 3770 "cobol.tab.c"
    break;

  case 149: /* stmt_core: IF condition inner_statements ELSE inner_statements END_IF  */
#line 1163 "cobol.y"
                                                                 {
        (yyval.node) = new_if((yyvsp[-4].cond), (yyvsp[-3].node), (yyvsp[-1].node));
    }
#line 3778 "cobol.tab.c"
    break;

  case 150: /* stmt_core: PERFORM IDENTIFIER  */
#line 1166 "cobol.y"
                         {
        (yyval.node) = new_perform_para((yyvsp[0].str));
        free((yyvsp[0].str));
    }
#line 3787 "cobol.tab.c"
    break;

  case 151: /* stmt_core: PERFORM UNTIL condition inner_statements END_PERFORM  */
#line 1170 "cobol.y"
                                                           {
        (yyval.node) = new_perform_until((yyvsp[-2].cond), (yyvsp[-1].node));
    }
#line 3795 "cobol.tab.c"
    break;

  case 152: /* stmt_core: PERFORM VARYING IDENTIFIER FROM NUMBER BY NUMBER UNTIL condition inner_statements END_PERFORM  */
#line 1173 "cobol.y"
                                                                                                    {
        (yyval.node) = new_perform_varying((yyvsp[-8].str), (yyvsp[-6].num), NULL, (yyvsp[-4].num), (yyvsp[-2].cond), (yyvsp[-1].node));
        free((yyvsp[-8].str));
    }
#line 3804 "cobol.tab.c"
    break;

  case 153: /* stmt_core: PERFORM NUMBER TIMES inner_statements END_PERFORM  */
#line 1177 "cobol.y"
                                                        {
        VarRef empty = {0};
        (yyval.node) = new_perform_times_inline(0, (yyvsp[-3].num), empty, (yyvsp[-1].node));
    }
#line 3813 "cobol.tab.c"
    break;

  case 154: /* stmt_core: PERFORM var_ref TIMES inner_statements END_PERFORM  */
#line 1181 "cobol.y"
                                                         {
        (yyval.node) = new_perform_times_inline(1, 0, (yyvsp[-3].var_ref), (yyvsp[-1].node));
    }
#line 3821 "cobol.tab.c"
    break;

  case 155: /* stmt_core: PERFORM IDENTIFIER NUMBER TIMES  */
#line 1184 "cobol.y"
                                      {
        VarRef empty = {0};
        (yyval.node) = new_perform_times_para((yyvsp[-2].str), 0, (yyvsp[-1].num), empty);
        free((yyvsp[-2].str));
    }
#line 3831 "cobol.tab.c"
    break;

  case 156: /* stmt_core: PERFORM IDENTIFIER var_ref TIMES  */
#line 1189 "cobol.y"
                                       {
        (yyval.node) = new_perform_times_para((yyvsp[-2].str), 1, 0, (yyvsp[-1].var_ref));
        free((yyvsp[-2].str));
    }
#line 3840 "cobol.tab.c"
    break;

  case 157: /* stmt_core: CALL STRING_LITERAL  */
#line 1193 "cobol.y"
                              {
        (yyval.node) = new_call_stmt((yyvsp[0].str), NULL);
        free((yyvsp[0].str));
    }
#line 3849 "cobol.tab.c"
    break;

  case 158: /* stmt_core: CALL STRING_LITERAL USING call_args  */
#line 1197 "cobol.y"
                                          {
        (yyval.node) = new_call_stmt((yyvsp[-2].str), (yyvsp[0].call_arg));
        free((yyvsp[-2].str));
    }
#line 3858 "cobol.tab.c"
    break;

  case 159: /* stmt_core: EXIT_KW PROGRAM_KW  */
#line 1201 "cobol.y"
                         {
        (yyval.node) = new_exit_program();
    }
#line 3866 "cobol.tab.c"
    break;

  case 160: /* stmt_core: GOBACK  */
#line 1204 "cobol.y"
             {
        (yyval.node) = new_exit_program();
    }
#line 3874 "cobol.tab.c"
    break;

  case 161: /* stmt_core: PERFORM VARYING IDENTIFIER FROM IDENTIFIER BY NUMBER UNTIL condition inner_statements END_PERFORM  */
#line 1207 "cobol.y"
                                                                                                        {
        (yyval.node) = new_perform_varying((yyvsp[-8].str), 0, (yyvsp[-6].str), (yyvsp[-4].num), (yyvsp[-2].cond), (yyvsp[-1].node));
        free((yyvsp[-8].str)); free((yyvsp[-6].str));
    }
#line 3883 "cobol.tab.c"
    break;

  case 162: /* stmt_core: EVALUATE var_ref when_clauses END_EVALUATE  */
#line 1211 "cobol.y"
                                                 {
        if (!find_symbol((yyvsp[-2].var_ref).name)) {
            fprintf(stderr, "Fout op regel %d: Onbekende variabele '%s' in EVALUATE\n", yylineno, (yyvsp[-2].var_ref).name);
            exit(1);
        }
        (yyval.node) = new_evaluate(0, (yyvsp[-2].var_ref), (yyvsp[-1].when_branch));
    }
#line 3895 "cobol.tab.c"
    break;

  case 163: /* stmt_core: EVALUATE TRUE_KW when_true_clauses END_EVALUATE  */
#line 1218 "cobol.y"
                                                      {
        VarRef empty_ref = {0};
        (yyval.node) = new_evaluate(1, empty_ref, (yyvsp[-1].when_branch));
    }
#line 3904 "cobol.tab.c"
    break;

  case 164: /* stmt_core: COMPUTE var_ref EQ expr  */
#line 1222 "cobol.y"
                              {
        Symbol *s = find_symbol((yyvsp[-2].var_ref).name);
        if (!s || s->type != TYPE_NUM) {
            fprintf(stderr, "Fout op regel %d: Doelvariabele '%s' in COMPUTE is geen getal\n", yylineno, (yyvsp[-2].var_ref).name);
            exit(1);
        }
        (yyval.node) = new_compute((yyvsp[-2].var_ref), (yyvsp[0].expr));
    }
#line 3917 "cobol.tab.c"
    break;

  case 165: /* stmt_core: OPEN OUTPUT IDENTIFIER  */
#line 1230 "cobol.y"
                             {
        (yyval.node) = new_open_file((yyvsp[0].str), "w");
        free((yyvsp[0].str));
    }
#line 3926 "cobol.tab.c"
    break;

  case 166: /* stmt_core: OPEN EXTEND IDENTIFIER  */
#line 1234 "cobol.y"
                             {
        (yyval.node) = new_open_file((yyvsp[0].str), "a");
        free((yyvsp[0].str));
    }
#line 3935 "cobol.tab.c"
    break;

  case 167: /* stmt_core: OPEN INPUT IDENTIFIER  */
#line 1238 "cobol.y"
                            {
        (yyval.node) = new_open_file((yyvsp[0].str), "r");
        free((yyvsp[0].str));
    }
#line 3944 "cobol.tab.c"
    break;

  case 168: /* stmt_core: OPEN I_O IDENTIFIER  */
#line 1242 "cobol.y"
                          {
        (yyval.node) = new_open_file((yyvsp[0].str), "r+");
        free((yyvsp[0].str));
    }
#line 3953 "cobol.tab.c"
    break;

  case 169: /* stmt_core: WRITE IDENTIFIER  */
#line 1246 "cobol.y"
                       {
        (yyval.node) = new_write_record((yyvsp[0].str));
        free((yyvsp[0].str));
    }
#line 3962 "cobol.tab.c"
    break;

  case 170: /* stmt_core: WRITE IDENTIFIER INVALID KEY inner_statements END_WRITE  */
#line 1250 "cobol.y"
                                                              {
        (yyval.node) = new_write_indexed((yyvsp[-4].str), (yyvsp[-1].node), NULL);
        free((yyvsp[-4].str));
    }
#line 3971 "cobol.tab.c"
    break;

  case 171: /* stmt_core: WRITE IDENTIFIER INVALID KEY inner_statements NOT INVALID KEY inner_statements END_WRITE  */
#line 1254 "cobol.y"
                                                                                               {
        (yyval.node) = new_write_indexed((yyvsp[-8].str), (yyvsp[-5].node), (yyvsp[-1].node));
        free((yyvsp[-8].str));
    }
#line 3980 "cobol.tab.c"
    break;

  case 172: /* stmt_core: REWRITE IDENTIFIER  */
#line 1258 "cobol.y"
                         {
        (yyval.node) = new_rewrite_indexed((yyvsp[0].str), NULL, NULL);
        free((yyvsp[0].str));
    }
#line 3989 "cobol.tab.c"
    break;

  case 173: /* stmt_core: REWRITE IDENTIFIER INVALID KEY inner_statements END_REWRITE  */
#line 1262 "cobol.y"
                                                                  {
        (yyval.node) = new_rewrite_indexed((yyvsp[-4].str), (yyvsp[-1].node), NULL);
        free((yyvsp[-4].str));
    }
#line 3998 "cobol.tab.c"
    break;

  case 174: /* stmt_core: REWRITE IDENTIFIER INVALID KEY inner_statements NOT INVALID KEY inner_statements END_REWRITE  */
#line 1266 "cobol.y"
                                                                                                   {
        (yyval.node) = new_rewrite_indexed((yyvsp[-8].str), (yyvsp[-5].node), (yyvsp[-1].node));
        free((yyvsp[-8].str));
    }
#line 4007 "cobol.tab.c"
    break;

  case 175: /* stmt_core: DELETE IDENTIFIER opt_record_kw  */
#line 1270 "cobol.y"
                                      {
        (yyval.node) = new_delete_indexed((yyvsp[-1].str), NULL, NULL);
        free((yyvsp[-1].str));
    }
#line 4016 "cobol.tab.c"
    break;

  case 176: /* stmt_core: DELETE IDENTIFIER opt_record_kw INVALID KEY inner_statements END_DELETE  */
#line 1274 "cobol.y"
                                                                              {
        (yyval.node) = new_delete_indexed((yyvsp[-5].str), (yyvsp[-1].node), NULL);
        free((yyvsp[-5].str));
    }
#line 4025 "cobol.tab.c"
    break;

  case 177: /* stmt_core: DELETE IDENTIFIER opt_record_kw INVALID KEY inner_statements NOT INVALID KEY inner_statements END_DELETE  */
#line 1278 "cobol.y"
                                                                                                               {
        (yyval.node) = new_delete_indexed((yyvsp[-9].str), (yyvsp[-5].node), (yyvsp[-1].node));
        free((yyvsp[-9].str));
    }
#line 4034 "cobol.tab.c"
    break;

  case 178: /* stmt_core: READ IDENTIFIER  */
#line 1282 "cobol.y"
                      {
        (yyval.node) = new_read_file((yyvsp[0].str), NULL, NULL);
        free((yyvsp[0].str));
    }
#line 4043 "cobol.tab.c"
    break;

  case 179: /* stmt_core: READ IDENTIFIER AT END_KW inner_statements END_READ  */
#line 1286 "cobol.y"
                                                          {
        (yyval.node) = new_read_file((yyvsp[-4].str), (yyvsp[-1].node), NULL);
        free((yyvsp[-4].str));
    }
#line 4052 "cobol.tab.c"
    break;

  case 180: /* stmt_core: READ IDENTIFIER AT END_KW inner_statements NOT AT END_KW inner_statements END_READ  */
#line 1290 "cobol.y"
                                                                                         {
        (yyval.node) = new_read_file((yyvsp[-8].str), (yyvsp[-5].node), (yyvsp[-1].node));
        free((yyvsp[-8].str));
    }
#line 4061 "cobol.tab.c"
    break;

  case 181: /* stmt_core: READ IDENTIFIER INVALID KEY inner_statements END_READ  */
#line 1294 "cobol.y"
                                                            {
        (yyval.node) = new_read_random((yyvsp[-4].str), (yyvsp[-1].node), NULL);
        free((yyvsp[-4].str));
    }
#line 4070 "cobol.tab.c"
    break;

  case 182: /* stmt_core: READ IDENTIFIER INVALID KEY inner_statements NOT INVALID KEY inner_statements END_READ  */
#line 1298 "cobol.y"
                                                                                             {
        (yyval.node) = new_read_random((yyvsp[-8].str), (yyvsp[-5].node), (yyvsp[-1].node));
        free((yyvsp[-8].str));
    }
#line 4079 "cobol.tab.c"
    break;

  case 183: /* stmt_core: READ IDENTIFIER NEXT opt_record_kw  */
#line 1302 "cobol.y"
                                         {
        (yyval.node) = new_read_next((yyvsp[-2].str), NULL, NULL);
        free((yyvsp[-2].str));
    }
#line 4088 "cobol.tab.c"
    break;

  case 184: /* stmt_core: READ IDENTIFIER NEXT opt_record_kw AT END_KW inner_statements END_READ  */
#line 1306 "cobol.y"
                                                                             {
        (yyval.node) = new_read_next((yyvsp[-6].str), (yyvsp[-1].node), NULL);
        free((yyvsp[-6].str));
    }
#line 4097 "cobol.tab.c"
    break;

  case 185: /* stmt_core: READ IDENTIFIER NEXT opt_record_kw AT END_KW inner_statements NOT AT END_KW inner_statements END_READ  */
#line 1310 "cobol.y"
                                                                                                            {
        (yyval.node) = new_read_next((yyvsp[-10].str), (yyvsp[-5].node), (yyvsp[-1].node));
        free((yyvsp[-10].str));
    }
#line 4106 "cobol.tab.c"
    break;

  case 186: /* stmt_core: START IDENTIFIER KEY opt_is start_op IDENTIFIER INVALID KEY inner_statements END_START  */
#line 1314 "cobol.y"
                                                                                             {
        (yyval.node) = new_start_indexed((yyvsp[-8].str), (yyvsp[-5].num), (yyvsp[-4].str), (yyvsp[-1].node), NULL);
        free((yyvsp[-8].str)); free((yyvsp[-4].str));
    }
#line 4115 "cobol.tab.c"
    break;

  case 187: /* stmt_core: START IDENTIFIER KEY opt_is start_op IDENTIFIER INVALID KEY inner_statements NOT INVALID KEY inner_statements END_START  */
#line 1318 "cobol.y"
                                                                                                                              {
        (yyval.node) = new_start_indexed((yyvsp[-12].str), (yyvsp[-9].num), (yyvsp[-8].str), (yyvsp[-5].node), (yyvsp[-1].node));
        free((yyvsp[-12].str)); free((yyvsp[-8].str));
    }
#line 4124 "cobol.tab.c"
    break;

  case 188: /* stmt_core: CLOSE IDENTIFIER  */
#line 1322 "cobol.y"
                       {
        (yyval.node) = new_close_file((yyvsp[0].str));
        free((yyvsp[0].str));
    }
#line 4133 "cobol.tab.c"
    break;

  case 189: /* stmt_core: STOP RUN  */
#line 1326 "cobol.y"
               {
        (yyval.node) = new_stop_run();
    }
#line 4141 "cobol.tab.c"
    break;

  case 190: /* stmt_core: STRING_KW string_parts INTO var_ref opt_end_string  */
#line 1329 "cobol.y"
                                                         {
        (yyval.node) = new_string_stmt((yyvsp[-3].str_part), (yyvsp[-1].var_ref));
    }
#line 4149 "cobol.tab.c"
    break;

  case 191: /* stmt_core: UNSTRING_KW var_ref DELIMITED opt_by SPACES_KW INTO unstring_targets opt_end_unstring  */
#line 1332 "cobol.y"
                                                                                            {
        (yyval.node) = new_unstring_stmt((yyvsp[-6].var_ref), 1, NULL, (yyvsp[-1].unstr_target));
    }
#line 4157 "cobol.tab.c"
    break;

  case 192: /* stmt_core: UNSTRING_KW var_ref DELIMITED opt_by STRING_LITERAL INTO unstring_targets opt_end_unstring  */
#line 1335 "cobol.y"
                                                                                                 {
        (yyval.node) = new_unstring_stmt((yyvsp[-6].var_ref), 0, (yyvsp[-3].str), (yyvsp[-1].unstr_target));
    }
#line 4165 "cobol.tab.c"
    break;

  case 193: /* stmt_core: SET var_ref TO NUMBER  */
#line 1338 "cobol.y"
                            {
        Symbol *s = find_symbol((yyvsp[-2].var_ref).name);
        if (!s || s->type != TYPE_NUM) {
            fprintf(stderr, "Fout op regel %d: Ongeldige index '%s' bij SET\n", yylineno, (yyvsp[-2].var_ref).name);
            exit(1);
        }
        (yyval.node) = new_move_num((yyvsp[-2].var_ref), (yyvsp[0].num));
    }
#line 4178 "cobol.tab.c"
    break;

  case 194: /* stmt_core: SET var_ref TO var_ref  */
#line 1346 "cobol.y"
                             {
        Symbol *s = find_symbol((yyvsp[-2].var_ref).name);
        if (!s || s->type != TYPE_NUM) {
            fprintf(stderr, "Fout op regel %d: Ongeldige index '%s' bij SET\n", yylineno, (yyvsp[-2].var_ref).name);
            exit(1);
        }
        (yyval.node) = new_move_var((yyvsp[0].var_ref), (yyvsp[-2].var_ref));
    }
#line 4191 "cobol.tab.c"
    break;

  case 195: /* stmt_core: SET IDENTIFIER UP BY NUMBER  */
#line 1354 "cobol.y"
                                  {
        (yyval.node) = new_add_num((yyvsp[-3].str), (yyvsp[0].num));
        free((yyvsp[-3].str));
    }
#line 4200 "cobol.tab.c"
    break;

  case 196: /* stmt_core: SET IDENTIFIER DOWN BY NUMBER  */
#line 1358 "cobol.y"
                                    {
        (yyval.node) = new_sub_num((yyvsp[-3].str), (yyvsp[0].num));
        free((yyvsp[-3].str));
    }
#line 4209 "cobol.tab.c"
    break;

  case 197: /* stmt_core: SEARCH IDENTIFIER opt_search_at_end search_whens END_SEARCH  */
#line 1362 "cobol.y"
                                                                  {
        (yyval.node) = new_search((yyvsp[-3].str), (yyvsp[-2].node), (yyvsp[-1].when_branch));
        free((yyvsp[-3].str));
    }
#line 4218 "cobol.tab.c"
    break;

  case 198: /* arith_operand: NUMBER  */
#line 1369 "cobol.y"
           {
        (yyval.expr) = new_expr_num((yyvsp[0].num));
    }
#line 4226 "cobol.tab.c"
    break;

  case 199: /* arith_operand: DEC_LITERAL  */
#line 1372 "cobol.y"
                  {
        (yyval.expr) = new_expr_dec((yyvsp[0].str));
    }
#line 4234 "cobol.tab.c"
    break;

  case 200: /* arith_operand: var_ref  */
#line 1375 "cobol.y"
              {
        Symbol *s = find_symbol((yyvsp[0].var_ref).name);
        if (!s || s->type != TYPE_NUM) {
            fprintf(stderr, "Fout op regel %d: Variabele '%s' is niet gedeclareerd of geen getal\n", yylineno, (yyvsp[0].var_ref).name);
            exit(1);
        }
        (yyval.expr) = new_expr_var((yyvsp[0].var_ref));
    }
#line 4247 "cobol.tab.c"
    break;

  case 201: /* display_items: display_item  */
#line 1386 "cobol.y"
                 { (yyval.disp_item) = (yyvsp[0].disp_item); }
#line 4253 "cobol.tab.c"
    break;

  case 202: /* display_items: display_items display_item  */
#line 1387 "cobol.y"
                                 { (yyval.disp_item) = append_display_item((yyvsp[-1].disp_item), (yyvsp[0].disp_item)); }
#line 4259 "cobol.tab.c"
    break;

  case 203: /* display_item: STRING_LITERAL  */
#line 1391 "cobol.y"
                   {
        (yyval.disp_item) = new_display_item_str((yyvsp[0].str));
    }
#line 4267 "cobol.tab.c"
    break;

  case 204: /* display_item: var_ref  */
#line 1394 "cobol.y"
              {
        (yyval.disp_item) = new_display_item_var((yyvsp[0].var_ref));
    }
#line 4275 "cobol.tab.c"
    break;

  case 205: /* inspect_mode: ALL  */
#line 1400 "cobol.y"
                { (yyval.num) = 0; }
#line 4281 "cobol.tab.c"
    break;

  case 206: /* inspect_mode: LEADING  */
#line 1401 "cobol.y"
                { (yyval.num) = 1; }
#line 4287 "cobol.tab.c"
    break;

  case 207: /* inspect_mode: FIRST  */
#line 1402 "cobol.y"
                { (yyval.num) = 2; }
#line 4293 "cobol.tab.c"
    break;

  case 208: /* accept_dt_source: DATE_KW  */
#line 1406 "cobol.y"
                            { (yyval.num) = 1; }
#line 4299 "cobol.tab.c"
    break;

  case 209: /* accept_dt_source: DATE_KW YYYYMMDD_KW  */
#line 1407 "cobol.y"
                            { (yyval.num) = 2; }
#line 4305 "cobol.tab.c"
    break;

  case 210: /* accept_dt_source: TIME_KW  */
#line 1408 "cobol.y"
                            { (yyval.num) = 3; }
#line 4311 "cobol.tab.c"
    break;

  case 211: /* accept_dt_source: DAY_OF_WEEK_KW  */
#line 1409 "cobol.y"
                            { (yyval.num) = 4; }
#line 4317 "cobol.tab.c"
    break;

  case 212: /* opt_no_advancing: %empty  */
#line 1413 "cobol.y"
                              { (yyval.num) = 0; }
#line 4323 "cobol.tab.c"
    break;

  case 213: /* opt_no_advancing: NO ADVANCING  */
#line 1414 "cobol.y"
                              { (yyval.num) = 1; }
#line 4329 "cobol.tab.c"
    break;

  case 214: /* opt_no_advancing: WITH NO ADVANCING  */
#line 1415 "cobol.y"
                              { (yyval.num) = 1; }
#line 4335 "cobol.tab.c"
    break;

  case 215: /* opt_search_at_end: %empty  */
#line 1419 "cobol.y"
                                      { (yyval.node) = NULL; }
#line 4341 "cobol.tab.c"
    break;

  case 216: /* opt_search_at_end: AT END_KW inner_statements  */
#line 1420 "cobol.y"
                                      { (yyval.node) = (yyvsp[0].node); }
#line 4347 "cobol.tab.c"
    break;

  case 217: /* search_whens: search_when  */
#line 1424 "cobol.y"
                                      { (yyval.when_branch) = (yyvsp[0].when_branch); }
#line 4353 "cobol.tab.c"
    break;

  case 218: /* search_whens: search_whens search_when  */
#line 1425 "cobol.y"
                                      { (yyval.when_branch) = append_when((yyvsp[-1].when_branch), (yyvsp[0].when_branch)); }
#line 4359 "cobol.tab.c"
    break;

  case 219: /* search_when: WHEN condition inner_statements  */
#line 1429 "cobol.y"
                                      { (yyval.when_branch) = new_when_cond((yyvsp[-1].cond), (yyvsp[0].node)); }
#line 4365 "cobol.tab.c"
    break;

  case 220: /* opt_record_kw: %empty  */
#line 1432 "cobol.y"
                          { (yyval.str) = NULL; }
#line 4371 "cobol.tab.c"
    break;

  case 221: /* opt_record_kw: RECORD  */
#line 1432 "cobol.y"
                                                  { (yyval.str) = NULL; }
#line 4377 "cobol.tab.c"
    break;

  case 222: /* start_op: EQ  */
#line 1435 "cobol.y"
         { (yyval.num) = 1; }
#line 4383 "cobol.tab.c"
    break;

  case 223: /* start_op: GT  */
#line 1436 "cobol.y"
         { (yyval.num) = 2; }
#line 4389 "cobol.tab.c"
    break;

  case 224: /* start_op: GE  */
#line 1437 "cobol.y"
         { (yyval.num) = 3; }
#line 4395 "cobol.tab.c"
    break;

  case 225: /* expr: NUMBER  */
#line 1441 "cobol.y"
           {
        (yyval.expr) = new_expr_num((yyvsp[0].num));
    }
#line 4403 "cobol.tab.c"
    break;

  case 226: /* expr: DEC_LITERAL  */
#line 1444 "cobol.y"
                  {
        (yyval.expr) = new_expr_dec((yyvsp[0].str));
    }
#line 4411 "cobol.tab.c"
    break;

  case 227: /* expr: var_ref  */
#line 1447 "cobol.y"
              {
        Symbol *s = find_symbol((yyvsp[0].var_ref).name);
        if (!s || s->type != TYPE_NUM) {
            fprintf(stderr, "Fout op regel %d: Variabele '%s' is niet gedeclareerd of geen getal\n", yylineno, (yyvsp[0].var_ref).name);
            exit(1);
        }
        (yyval.expr) = new_expr_var((yyvsp[0].var_ref));
    }
#line 4424 "cobol.tab.c"
    break;

  case 228: /* expr: expr PLUS expr  */
#line 1455 "cobol.y"
                     {
        (yyval.expr) = new_expr_binop('+', (yyvsp[-2].expr), (yyvsp[0].expr));
    }
#line 4432 "cobol.tab.c"
    break;

  case 229: /* expr: expr MINUS expr  */
#line 1458 "cobol.y"
                      {
        (yyval.expr) = new_expr_binop('-', (yyvsp[-2].expr), (yyvsp[0].expr));
    }
#line 4440 "cobol.tab.c"
    break;

  case 230: /* expr: expr MUL expr  */
#line 1461 "cobol.y"
                    {
        (yyval.expr) = new_expr_binop('*', (yyvsp[-2].expr), (yyvsp[0].expr));
    }
#line 4448 "cobol.tab.c"
    break;

  case 231: /* expr: expr DIV expr  */
#line 1464 "cobol.y"
                    {
        (yyval.expr) = new_expr_binop('/', (yyvsp[-2].expr), (yyvsp[0].expr));
    }
#line 4456 "cobol.tab.c"
    break;

  case 232: /* expr: LPAREN expr RPAREN  */
#line 1467 "cobol.y"
                         {
        (yyval.expr) = (yyvsp[-1].expr);
    }
#line 4464 "cobol.tab.c"
    break;

  case 233: /* when_clauses: when_clause  */
#line 1473 "cobol.y"
                { (yyval.when_branch) = (yyvsp[0].when_branch); }
#line 4470 "cobol.tab.c"
    break;

  case 234: /* when_clauses: when_clauses when_clause  */
#line 1474 "cobol.y"
                               { (yyval.when_branch) = append_when((yyvsp[-1].when_branch), (yyvsp[0].when_branch)); }
#line 4476 "cobol.tab.c"
    break;

  case 235: /* when_clause: WHEN NUMBER inner_statements  */
#line 1478 "cobol.y"
                                 {
        VarRef empty = {0};
        (yyval.when_branch) = new_when_val(OP_NUM, (yyvsp[-1].num), NULL, NULL, empty, (yyvsp[0].node));
    }
#line 4485 "cobol.tab.c"
    break;

  case 236: /* when_clause: WHEN DEC_LITERAL inner_statements  */
#line 1482 "cobol.y"
                                        {
        VarRef empty = {0};
        (yyval.when_branch) = new_when_val(OP_DEC, 0, (yyvsp[-1].str), NULL, empty, (yyvsp[0].node));
    }
#line 4494 "cobol.tab.c"
    break;

  case 237: /* when_clause: WHEN STRING_LITERAL inner_statements  */
#line 1486 "cobol.y"
                                           {
        VarRef empty = {0};
        (yyval.when_branch) = new_when_val(OP_STR, 0, NULL, (yyvsp[-1].str), empty, (yyvsp[0].node));
    }
#line 4503 "cobol.tab.c"
    break;

  case 238: /* when_clause: WHEN var_ref inner_statements  */
#line 1490 "cobol.y"
                                    {
        (yyval.when_branch) = new_when_val(OP_VAR, 0, NULL, NULL, (yyvsp[-1].var_ref), (yyvsp[0].node));
    }
#line 4511 "cobol.tab.c"
    break;

  case 239: /* when_clause: WHEN OTHER inner_statements  */
#line 1493 "cobol.y"
                                  {
        (yyval.when_branch) = new_when_other((yyvsp[0].node));
    }
#line 4519 "cobol.tab.c"
    break;

  case 240: /* when_true_clauses: when_true_clause  */
#line 1499 "cobol.y"
                     { (yyval.when_branch) = (yyvsp[0].when_branch); }
#line 4525 "cobol.tab.c"
    break;

  case 241: /* when_true_clauses: when_true_clauses when_true_clause  */
#line 1500 "cobol.y"
                                         { (yyval.when_branch) = append_when((yyvsp[-1].when_branch), (yyvsp[0].when_branch)); }
#line 4531 "cobol.tab.c"
    break;

  case 242: /* when_true_clause: WHEN condition inner_statements  */
#line 1504 "cobol.y"
                                    {
        (yyval.when_branch) = new_when_cond((yyvsp[-1].cond), (yyvsp[0].node));
    }
#line 4539 "cobol.tab.c"
    break;

  case 243: /* when_true_clause: WHEN OTHER inner_statements  */
#line 1507 "cobol.y"
                                  {
        (yyval.when_branch) = new_when_other((yyvsp[0].node));
    }
#line 4547 "cobol.tab.c"
    break;

  case 250: /* opt_delimited: %empty  */
#line 1517 "cobol.y"
               { (yyval.str_delim).dtype = 0; (yyval.str_delim).dstr = NULL; }
#line 4553 "cobol.tab.c"
    break;

  case 251: /* opt_delimited: DELIMITED opt_by SIZE_KW  */
#line 1518 "cobol.y"
                               { (yyval.str_delim).dtype = 0; (yyval.str_delim).dstr = NULL; }
#line 4559 "cobol.tab.c"
    break;

  case 252: /* opt_delimited: DELIMITED opt_by SPACES_KW  */
#line 1519 "cobol.y"
                                 { (yyval.str_delim).dtype = 1; (yyval.str_delim).dstr = NULL; }
#line 4565 "cobol.tab.c"
    break;

  case 253: /* opt_delimited: DELIMITED opt_by STRING_LITERAL  */
#line 1520 "cobol.y"
                                      { (yyval.str_delim).dtype = 2; (yyval.str_delim).dstr = (yyvsp[0].str); }
#line 4571 "cobol.tab.c"
    break;

  case 254: /* string_parts: string_part  */
#line 1524 "cobol.y"
                { (yyval.str_part) = (yyvsp[0].str_part); }
#line 4577 "cobol.tab.c"
    break;

  case 255: /* string_parts: string_parts string_part  */
#line 1525 "cobol.y"
                               { (yyval.str_part) = append_string_part((yyvsp[-1].str_part), (yyvsp[0].str_part)); }
#line 4583 "cobol.tab.c"
    break;

  case 256: /* string_part: STRING_LITERAL opt_delimited  */
#line 1529 "cobol.y"
                                 {
        (yyval.str_part) = new_string_part_lit((yyvsp[-1].str), (yyvsp[0].str_delim).dtype, (yyvsp[0].str_delim).dstr);
    }
#line 4591 "cobol.tab.c"
    break;

  case 257: /* string_part: var_ref opt_delimited  */
#line 1532 "cobol.y"
                            {
        (yyval.str_part) = new_string_part_var((yyvsp[-1].var_ref), (yyvsp[0].str_delim).dtype, (yyvsp[0].str_delim).dstr);
    }
#line 4599 "cobol.tab.c"
    break;

  case 258: /* unstring_targets: var_ref  */
#line 1538 "cobol.y"
            { (yyval.unstr_target) = new_unstring_target((yyvsp[0].var_ref)); }
#line 4605 "cobol.tab.c"
    break;

  case 259: /* unstring_targets: unstring_targets var_ref  */
#line 1539 "cobol.y"
                               { (yyval.unstr_target) = append_unstring_target((yyvsp[-1].unstr_target), new_unstring_target((yyvsp[0].var_ref))); }
#line 4611 "cobol.tab.c"
    break;

  case 260: /* opt_by_mode: %empty  */
#line 1543 "cobol.y"
                       { (yyval.num) = 0; }
#line 4617 "cobol.tab.c"
    break;

  case 261: /* opt_by_mode: BY REFERENCE  */
#line 1544 "cobol.y"
                       { (yyval.num) = 0; }
#line 4623 "cobol.tab.c"
    break;

  case 262: /* opt_by_mode: REFERENCE  */
#line 1545 "cobol.y"
                       { (yyval.num) = 0; }
#line 4629 "cobol.tab.c"
    break;

  case 263: /* opt_by_mode: BY CONTENT  */
#line 1546 "cobol.y"
                       { (yyval.num) = 1; }
#line 4635 "cobol.tab.c"
    break;

  case 264: /* opt_by_mode: CONTENT  */
#line 1547 "cobol.y"
                       { (yyval.num) = 1; }
#line 4641 "cobol.tab.c"
    break;

  case 265: /* call_args: call_arg  */
#line 1551 "cobol.y"
             { (yyval.call_arg) = (yyvsp[0].call_arg); }
#line 4647 "cobol.tab.c"
    break;

  case 266: /* call_args: call_args call_arg  */
#line 1552 "cobol.y"
                         { (yyval.call_arg) = append_call_arg((yyvsp[-1].call_arg), (yyvsp[0].call_arg)); }
#line 4653 "cobol.tab.c"
    break;

  case 267: /* call_arg: opt_by_mode var_ref  */
#line 1556 "cobol.y"
                        {
        if (!find_symbol((yyvsp[0].var_ref).name)) {
            fprintf(stderr, "Fout op regel %d: Onbekende variabele '%s' in CALL USING\n", yylineno, (yyvsp[0].var_ref).name);
            exit(1);
        }
        (yyval.call_arg) = new_call_arg_var((yyvsp[0].var_ref), (yyvsp[-1].num));
    }
#line 4665 "cobol.tab.c"
    break;

  case 268: /* call_arg: opt_by_mode NUMBER  */
#line 1563 "cobol.y"
                         {
        (yyval.call_arg) = new_call_arg_lit(1, (yyvsp[0].num), NULL);
    }
#line 4673 "cobol.tab.c"
    break;

  case 269: /* call_arg: opt_by_mode STRING_LITERAL  */
#line 1566 "cobol.y"
                                 {
        (yyval.call_arg) = new_call_arg_lit(0, 0, (yyvsp[0].str));
    }
#line 4681 "cobol.tab.c"
    break;


#line 4685 "cobol.tab.c"

      default: break;
    }
  /* User semantic actions sometimes alter yychar, and that requires
     that yytoken be updated with the new translation.  We take the
     approach of translating immediately before every use of yytoken.
     One alternative is translating here after every semantic action,
     but that translation would be missed if the semantic action invokes
     YYABORT, YYACCEPT, or YYERROR immediately after altering yychar or
     if it invokes YYBACKUP.  In the case of YYABORT or YYACCEPT, an
     incorrect destructor might then be invoked immediately.  In the
     case of YYERROR or YYBACKUP, subsequent parser actions might lead
     to an incorrect destructor call or verbose syntax error message
     before the lookahead is translated.  */
  YY_SYMBOL_PRINT ("-> $$ =", YY_CAST (yysymbol_kind_t, yyr1[yyn]), &yyval, &yyloc);

  YYPOPSTACK (yylen);
  yylen = 0;

  *++yyvsp = yyval;

  /* Now 'shift' the result of the reduction.  Determine what state
     that goes to, based on the state we popped back to and the rule
     number reduced by.  */
  {
    const int yylhs = yyr1[yyn] - YYNTOKENS;
    const int yyi = yypgoto[yylhs] + *yyssp;
    yystate = (0 <= yyi && yyi <= YYLAST && yycheck[yyi] == *yyssp
               ? yytable[yyi]
               : yydefgoto[yylhs]);
  }

  goto yynewstate;


/*--------------------------------------.
| yyerrlab -- here on detecting error.  |
`--------------------------------------*/
yyerrlab:
  /* Make sure we have latest lookahead translation.  See comments at
     user semantic actions for why this is necessary.  */
  yytoken = yychar == YYEMPTY ? YYSYMBOL_YYEMPTY : YYTRANSLATE (yychar);
  /* If not already recovering from an error, report this error.  */
  if (!yyerrstatus)
    {
      ++yynerrs;
      {
        yypcontext_t yyctx
          = {yyssp, yytoken};
        char const *yymsgp = YY_("syntax error");
        int yysyntax_error_status;
        yysyntax_error_status = yysyntax_error (&yymsg_alloc, &yymsg, &yyctx);
        if (yysyntax_error_status == 0)
          yymsgp = yymsg;
        else if (yysyntax_error_status == -1)
          {
            if (yymsg != yymsgbuf)
              YYSTACK_FREE (yymsg);
            yymsg = YY_CAST (char *,
                             YYSTACK_ALLOC (YY_CAST (YYSIZE_T, yymsg_alloc)));
            if (yymsg)
              {
                yysyntax_error_status
                  = yysyntax_error (&yymsg_alloc, &yymsg, &yyctx);
                yymsgp = yymsg;
              }
            else
              {
                yymsg = yymsgbuf;
                yymsg_alloc = sizeof yymsgbuf;
                yysyntax_error_status = YYENOMEM;
              }
          }
        yyerror (yymsgp);
        if (yysyntax_error_status == YYENOMEM)
          YYNOMEM;
      }
    }

  if (yyerrstatus == 3)
    {
      /* If just tried and failed to reuse lookahead token after an
         error, discard it.  */

      if (yychar <= YYEOF)
        {
          /* Return failure if at end of input.  */
          if (yychar == YYEOF)
            YYABORT;
        }
      else
        {
          yydestruct ("Error: discarding",
                      yytoken, &yylval);
          yychar = YYEMPTY;
        }
    }

  /* Else will try to reuse lookahead token after shifting the error
     token.  */
  goto yyerrlab1;


/*---------------------------------------------------.
| yyerrorlab -- error raised explicitly by YYERROR.  |
`---------------------------------------------------*/
yyerrorlab:
  /* Pacify compilers when the user code never invokes YYERROR and the
     label yyerrorlab therefore never appears in user code.  */
  if (0)
    YYERROR;
  ++yynerrs;

  /* Do not reclaim the symbols of the rule whose action triggered
     this YYERROR.  */
  YYPOPSTACK (yylen);
  yylen = 0;
  YY_STACK_PRINT (yyss, yyssp);
  yystate = *yyssp;
  goto yyerrlab1;


/*-------------------------------------------------------------.
| yyerrlab1 -- common code for both syntax error and YYERROR.  |
`-------------------------------------------------------------*/
yyerrlab1:
  yyerrstatus = 3;      /* Each real token shifted decrements this.  */

  /* Pop stack until we find a state that shifts the error token.  */
  for (;;)
    {
      yyn = yypact[yystate];
      if (!yypact_value_is_default (yyn))
        {
          yyn += YYSYMBOL_YYerror;
          if (0 <= yyn && yyn <= YYLAST && yycheck[yyn] == YYSYMBOL_YYerror)
            {
              yyn = yytable[yyn];
              if (0 < yyn)
                break;
            }
        }

      /* Pop the current state because it cannot handle the error token.  */
      if (yyssp == yyss)
        YYABORT;


      yydestruct ("Error: popping",
                  YY_ACCESSING_SYMBOL (yystate), yyvsp);
      YYPOPSTACK (1);
      yystate = *yyssp;
      YY_STACK_PRINT (yyss, yyssp);
    }

  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  *++yyvsp = yylval;
  YY_IGNORE_MAYBE_UNINITIALIZED_END


  /* Shift the error token.  */
  YY_SYMBOL_PRINT ("Shifting", YY_ACCESSING_SYMBOL (yyn), yyvsp, yylsp);

  yystate = yyn;
  goto yynewstate;


/*-------------------------------------.
| yyacceptlab -- YYACCEPT comes here.  |
`-------------------------------------*/
yyacceptlab:
  yyresult = 0;
  goto yyreturnlab;


/*-----------------------------------.
| yyabortlab -- YYABORT comes here.  |
`-----------------------------------*/
yyabortlab:
  yyresult = 1;
  goto yyreturnlab;


/*-----------------------------------------------------------.
| yyexhaustedlab -- YYNOMEM (memory exhaustion) comes here.  |
`-----------------------------------------------------------*/
yyexhaustedlab:
  yyerror (YY_("memory exhausted"));
  yyresult = 2;
  goto yyreturnlab;


/*----------------------------------------------------------.
| yyreturnlab -- parsing is finished, clean up and return.  |
`----------------------------------------------------------*/
yyreturnlab:
  if (yychar != YYEMPTY)
    {
      /* Make sure we have latest lookahead translation.  See comments at
         user semantic actions for why this is necessary.  */
      yytoken = YYTRANSLATE (yychar);
      yydestruct ("Cleanup: discarding lookahead",
                  yytoken, &yylval);
    }
  /* Do not reclaim the symbols of the rule whose action triggered
     this YYABORT or YYACCEPT.  */
  YYPOPSTACK (yylen);
  YY_STACK_PRINT (yyss, yyssp);
  while (yyssp != yyss)
    {
      yydestruct ("Cleanup: popping",
                  YY_ACCESSING_SYMBOL (+*yyssp), yyvsp);
      YYPOPSTACK (1);
    }
#ifndef yyoverflow
  if (yyss != yyssa)
    YYSTACK_FREE (yyss);
#endif
  if (yymsg != yymsgbuf)
    YYSTACK_FREE (yymsg);
  return yyresult;
}

#line 1571 "cobol.y"


void yyerror(const char *s) {
    parse_failed = 1;
    fprintf(stderr, "Fout op regel %d bij '%s': %s\n", yylineno, yytext, s);
}

int main(int argc, char **argv) {
    if (argc < 2) {
        fprintf(stderr, "Gebruik: %s <bestand.cob>\n", argv[0]);
        return 1;
    }

    yyin = preprocess_cobol(argv[1]);
    if (!yyin) return 1;

    out = fopen("output.c", "w");
    if (!out) return 1;

    yyparse();

    fclose(yyin);
    fclose(out);
    return parse_failed;
}
