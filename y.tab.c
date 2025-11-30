/* A Bison parser, made by GNU Bison 2.3.  */

/* Skeleton implementation for Bison's Yacc-like parsers in C

   Copyright (C) 1984, 1989, 1990, 2000, 2001, 2002, 2003, 2004, 2005, 2006
   Free Software Foundation, Inc.

   This program is free software; you can redistribute it and/or modify
   it under the terms of the GNU General Public License as published by
   the Free Software Foundation; either version 2, or (at your option)
   any later version.

   This program is distributed in the hope that it will be useful,
   but WITHOUT ANY WARRANTY; without even the implied warranty of
   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
   GNU General Public License for more details.

   You should have received a copy of the GNU General Public License
   along with this program; if not, write to the Free Software
   Foundation, Inc., 51 Franklin Street, Fifth Floor,
   Boston, MA 02110-1301, USA.  */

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

/* All symbols defined below should begin with yy or YY, to avoid
   infringing on user name space.  This should be done even for local
   variables, as they might otherwise be expanded by user macros.
   There are some unavoidable exceptions within include files to
   define necessary library symbols; they are noted "INFRINGES ON
   USER NAME SPACE" below.  */

/* Identify Bison output.  */
#define YYBISON 1

/* Bison version.  */
#define YYBISON_VERSION "2.3"

/* Skeleton name.  */
#define YYSKELETON_NAME "yacc.c"

/* Pure parsers.  */
#define YYPURE 0

/* Using locations.  */
#define YYLSP_NEEDED 0



/* Tokens.  */
#ifndef YYTOKENTYPE
# define YYTOKENTYPE
   /* Put the tokens into the symbol table, so that GDB and other debuggers
      know about them.  */
   enum yytokentype {
     FNUM = 258,
     NUM = 259,
     ID = 260,
     INT = 261,
     FLOAT = 262,
     CHAR = 263,
     INC = 264,
     DEC = 265,
     RELOP = 266,
     IF = 267,
     WHILE = 268,
     ELSE = 269,
     BOOLTRUE = 270,
     BOOLFALSE = 271,
     OR = 272,
     AND = 273,
     BOOL = 274,
     BREAK = 275,
     CONTINUE = 276,
     UMINUS = 277
   };
#endif
/* Tokens.  */
#define FNUM 258
#define NUM 259
#define ID 260
#define INT 261
#define FLOAT 262
#define CHAR 263
#define INC 264
#define DEC 265
#define RELOP 266
#define IF 267
#define WHILE 268
#define ELSE 269
#define BOOLTRUE 270
#define BOOLFALSE 271
#define OR 272
#define AND 273
#define BOOL 274
#define BREAK 275
#define CONTINUE 276
#define UMINUS 277




/* Copy the first part of user declarations.  */
#line 1 "prob.y"

  #include <stdio.h>
  #include <ctype.h>
  #include <stdlib.h>
  #include <string.h>
  #include <stdbool.h>

    int yylex();
    int yyerror(char *);
    extern FILE *yyin;
///////GLOBAL VARIABLES /////////
    int idx=0;
    int idx1=0;
    int counter=0;
    char str[100];
    char type[100];
    int w;
    bool flag =true;
    bool iflag=false;
    char nxt[100];
    char loop[100];

//////////// STACK //////////////////

struct StackNode {
    int data;
    struct StackNode* next;
    };
  
struct StackNode* newNode(int data)
    {
      struct StackNode* stackNode = 
      (struct StackNode*)
      malloc(sizeof(struct StackNode));
      stackNode->data = data;
      stackNode->next = NULL;
      return stackNode;
}
  
int isEmpty(struct StackNode* root)
{
    return !root;
}
  
void push(struct StackNode** root, int data)
{
    struct StackNode* stackNode = newNode(data);
    stackNode->next = *root;
    *root = stackNode;
  //  printf("%d pushed to stack\n", data);
}
  
int pop(struct StackNode** root)
   {
    if (isEmpty(*root))
        return -1;
    struct StackNode* temp = *root;
    *root = (*root)->next;
    int popped = temp->data;
    free(temp);
  
    return popped;
  }

int peek(struct StackNode* root)
{
    if (isEmpty(root))
        return -1;
    return root->data;
}

//////////// SYMBOL TABLE /////////////

 struct Node{
        char type[20];
        int w;
    };

  struct Row{
        int address;
        char lexeme [20];
        char type [50];
        struct Row* next;
        // struct Row* parent;
        // struct Row* scope;
    };

struct SymbolTable{
    struct Row* head;
    struct Row* tail;
    struct SymbolTable* prev;
};

/////////////

   // struct Row* global = NULL;

////////////
    struct Row* global = NULL;
    struct SymbolTable* symtop=NULL;
    struct SymbolTable* symhead=NULL;
  // struct Row* top = NULL;
    struct Row* head = NULL;
    struct StackNode* st = NULL;
    
    struct s{
        char istrue[20];
        char isfalse[20];
        char code[500];
        char op[20];
        struct s* left;
        struct s* right;
    };
    struct tc{
        char addr[20];
        char type[10];
        bool flag;
        char etype[20];
           };

    ///////
    char* gen_label();
    char* gen_var();
    bool isDeclared(struct SymbolTable* s,char lexeme[]);
    int check(struct SymbolTable* s,char lexeme[],char type[]);
    void insert(struct SymbolTable* s,int addr , char lexeme [ ], char type[]);
    void constructSymTable(struct SymbolTable* s,struct SymbolTable* prev);
    void printSymTable();
    char* typecast(struct tc* $$,struct tc* v1,char* op,struct tc* v2 );
    char* getType(struct SymbolTable* s,char lexeme[]);
    void traversal(struct s* node);
    char* itoa(int num);
    int getSize(struct SymbolTable* s,char var_name[]);



/* Enabling traces.  */
#ifndef YYDEBUG
# define YYDEBUG 1
#endif

/* Enabling verbose error messages.  */
#ifdef YYERROR_VERBOSE
# undef YYERROR_VERBOSE
# define YYERROR_VERBOSE 1
#else
# define YYERROR_VERBOSE 0
#endif

/* Enabling the token table.  */
#ifndef YYTOKEN_TABLE
# define YYTOKEN_TABLE 0
#endif

#if ! defined YYSTYPE && ! defined YYSTYPE_IS_DECLARED
typedef union YYSTYPE
#line 137 "prob.y"
{
    char addr[20];
    struct tc* tc;
    struct Node* Node;
    struct SymbolTable* SymbolTable;
    struct s* s;
}
/* Line 193 of yacc.c.  */
#line 284 "y.tab.c"
	YYSTYPE;
# define yystype YYSTYPE /* obsolescent; will be withdrawn */
# define YYSTYPE_IS_DECLARED 1
# define YYSTYPE_IS_TRIVIAL 1
#endif



/* Copy the second part of user declarations.  */


/* Line 216 of yacc.c.  */
#line 297 "y.tab.c"

#ifdef short
# undef short
#endif

#ifdef YYTYPE_UINT8
typedef YYTYPE_UINT8 yytype_uint8;
#else
typedef unsigned char yytype_uint8;
#endif

#ifdef YYTYPE_INT8
typedef YYTYPE_INT8 yytype_int8;
#elif (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
typedef signed char yytype_int8;
#else
typedef short int yytype_int8;
#endif

#ifdef YYTYPE_UINT16
typedef YYTYPE_UINT16 yytype_uint16;
#else
typedef unsigned short int yytype_uint16;
#endif

#ifdef YYTYPE_INT16
typedef YYTYPE_INT16 yytype_int16;
#else
typedef short int yytype_int16;
#endif

#ifndef YYSIZE_T
# ifdef __SIZE_TYPE__
#  define YYSIZE_T __SIZE_TYPE__
# elif defined size_t
#  define YYSIZE_T size_t
# elif ! defined YYSIZE_T && (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
#  include <stddef.h> /* INFRINGES ON USER NAME SPACE */
#  define YYSIZE_T size_t
# else
#  define YYSIZE_T unsigned int
# endif
#endif

#define YYSIZE_MAXIMUM ((YYSIZE_T) -1)

#ifndef YY_
# if defined YYENABLE_NLS && YYENABLE_NLS
#  if ENABLE_NLS
#   include <libintl.h> /* INFRINGES ON USER NAME SPACE */
#   define YY_(msgid) dgettext ("bison-runtime", msgid)
#  endif
# endif
# ifndef YY_
#  define YY_(msgid) msgid
# endif
#endif

/* Suppress unused-variable warnings by "using" E.  */
#if ! defined lint || defined __GNUC__
# define YYUSE(e) ((void) (e))
#else
# define YYUSE(e) /* empty */
#endif

/* Identity function, used to suppress warnings about constant conditions.  */
#ifndef lint
# define YYID(n) (n)
#else
#if (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
static int
YYID (int i)
#else
static int
YYID (i)
    int i;
#endif
{
  return i;
}
#endif

#if ! defined yyoverflow || YYERROR_VERBOSE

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
#    if ! defined _ALLOCA_H && ! defined _STDLIB_H && (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
#     include <stdlib.h> /* INFRINGES ON USER NAME SPACE */
#     ifndef _STDLIB_H
#      define _STDLIB_H 1
#     endif
#    endif
#   endif
#  endif
# endif

# ifdef YYSTACK_ALLOC
   /* Pacify GCC's `empty if-body' warning.  */
#  define YYSTACK_FREE(Ptr) do { /* empty */; } while (YYID (0))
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
#  if (defined __cplusplus && ! defined _STDLIB_H \
       && ! ((defined YYMALLOC || defined malloc) \
	     && (defined YYFREE || defined free)))
#   include <stdlib.h> /* INFRINGES ON USER NAME SPACE */
#   ifndef _STDLIB_H
#    define _STDLIB_H 1
#   endif
#  endif
#  ifndef YYMALLOC
#   define YYMALLOC malloc
#   if ! defined malloc && ! defined _STDLIB_H && (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
void *malloc (YYSIZE_T); /* INFRINGES ON USER NAME SPACE */
#   endif
#  endif
#  ifndef YYFREE
#   define YYFREE free
#   if ! defined free && ! defined _STDLIB_H && (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
void free (void *); /* INFRINGES ON USER NAME SPACE */
#   endif
#  endif
# endif
#endif /* ! defined yyoverflow || YYERROR_VERBOSE */


#if (! defined yyoverflow \
     && (! defined __cplusplus \
	 || (defined YYSTYPE_IS_TRIVIAL && YYSTYPE_IS_TRIVIAL)))

/* A type that is properly aligned for any stack member.  */
union yyalloc
{
  yytype_int16 yyss;
  YYSTYPE yyvs;
  };

/* The size of the maximum gap between one aligned stack and the next.  */
# define YYSTACK_GAP_MAXIMUM (sizeof (union yyalloc) - 1)

/* The size of an array large to enough to hold all stacks, each with
   N elements.  */
# define YYSTACK_BYTES(N) \
     ((N) * (sizeof (yytype_int16) + sizeof (YYSTYPE)) \
      + YYSTACK_GAP_MAXIMUM)

/* Copy COUNT objects from FROM to TO.  The source and destination do
   not overlap.  */
# ifndef YYCOPY
#  if defined __GNUC__ && 1 < __GNUC__
#   define YYCOPY(To, From, Count) \
      __builtin_memcpy (To, From, (Count) * sizeof (*(From)))
#  else
#   define YYCOPY(To, From, Count)		\
      do					\
	{					\
	  YYSIZE_T yyi;				\
	  for (yyi = 0; yyi < (Count); yyi++)	\
	    (To)[yyi] = (From)[yyi];		\
	}					\
      while (YYID (0))
#  endif
# endif

/* Relocate STACK from its old location to the new one.  The
   local variables YYSIZE and YYSTACKSIZE give the old and new number of
   elements in the stack, and YYPTR gives the new location of the
   stack.  Advance YYPTR to a properly aligned location for the next
   stack.  */
# define YYSTACK_RELOCATE(Stack)					\
    do									\
      {									\
	YYSIZE_T yynewbytes;						\
	YYCOPY (&yyptr->Stack, Stack, yysize);				\
	Stack = &yyptr->Stack;						\
	yynewbytes = yystacksize * sizeof (*Stack) + YYSTACK_GAP_MAXIMUM; \
	yyptr += yynewbytes / sizeof (*yyptr);				\
      }									\
    while (YYID (0))

#endif

/* YYFINAL -- State number of the termination state.  */
#define YYFINAL  4
/* YYLAST -- Last index in YYTABLE.  */
#define YYLAST   173

/* YYNTOKENS -- Number of terminals.  */
#define YYNTOKENS  37
/* YYNNTS -- Number of nonterminals.  */
#define YYNNTS  27
/* YYNRULES -- Number of rules.  */
#define YYNRULES  66
/* YYNRULES -- Number of states.  */
#define YYNSTATES  119

/* YYTRANSLATE(YYLEX) -- Bison symbol number corresponding to YYLEX.  */
#define YYUNDEFTOK  2
#define YYMAXUTOK   277

#define YYTRANSLATE(YYX)						\
  ((unsigned int) (YYX) <= YYMAXUTOK ? yytranslate[YYX] : YYUNDEFTOK)

/* YYTRANSLATE[YYLEX] -- Bison symbol number corresponding to YYLEX.  */
static const yytype_uint8 yytranslate[] =
{
       0,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,    26,     2,     2,     2,     2,     2,     2,
      31,    32,    24,    22,    36,    23,     2,    25,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,    30,
       2,    33,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,    34,     2,    35,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,    28,     2,    29,     2,     2,     2,     2,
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
      15,    16,    17,    18,    19,    20,    21,    27
};

#if YYDEBUG
/* YYPRHS[YYN] -- Index of the first RHS symbol of rule number YYN in
   YYRHS.  */
static const yytype_uint8 yyprhs[] =
{
       0,     0,     3,     4,     5,    11,    12,    17,    20,    22,
      24,    28,    31,    32,    33,    34,    46,    47,    48,    58,
      59,    60,    69,    72,    75,    79,    82,    85,    88,    91,
      95,    99,   103,   107,   111,   114,   116,   118,   120,   123,
     126,   129,   132,   135,   140,   142,   144,   149,   150,   154,
     158,   161,   165,   167,   169,   171,   173,   175,   176,   181,
     183,   184,   192,   193,   200,   204,   209
};

/* YYRHS -- A `-1'-separated list of the rules' RHS.  */
static const yytype_int8 yyrhs[] =
{
      38,     0,    -1,    -1,    -1,    28,    39,    43,    29,    40,
      -1,    -1,    28,    42,    43,    29,    -1,    43,    44,    -1,
      44,    -1,    41,    -1,    58,    59,    30,    -1,    52,    30,
      -1,    -1,    -1,    -1,    55,    31,    57,    32,    28,    45,
      43,    46,    29,    47,    56,    -1,    -1,    -1,    54,    31,
      57,    32,    28,    48,    43,    49,    29,    -1,    -1,    -1,
      54,    31,    57,    32,    28,    50,    51,    29,    -1,    20,
      30,    -1,    21,    30,    -1,     5,    33,    53,    -1,     5,
       9,    -1,     5,    10,    -1,     9,     5,    -1,    10,     5,
      -1,    53,    22,    53,    -1,    53,    23,    53,    -1,    53,
      24,    53,    -1,    53,    25,    53,    -1,    31,    53,    32,
      -1,    23,    53,    -1,     4,    -1,     3,    -1,     5,    -1,
      63,     5,    -1,     9,     5,    -1,     5,     9,    -1,    10,
       5,    -1,     5,    10,    -1,     5,    34,     4,    35,    -1,
      13,    -1,    12,    -1,    14,    28,    43,    29,    -1,    -1,
      57,    17,    57,    -1,    57,    18,    57,    -1,    26,    57,
      -1,     5,    11,     5,    -1,     5,    -1,     6,    -1,     7,
      -1,     8,    -1,    19,    -1,    -1,     5,    60,    36,    59,
      -1,     5,    -1,    -1,     5,    34,     4,    35,    61,    36,
      59,    -1,    -1,     5,    33,    53,    62,    36,    59,    -1,
       5,    33,    53,    -1,     5,    34,     4,    35,    -1,    31,
      58,    32,    -1
};

/* YYRLINE[YYN] -- source line where rule number YYN was defined.  */
static const yytype_uint16 yyrline[] =
{
       0,   161,   161,   161,   161,   163,   163,   165,   165,   167,
     168,   169,   170,   170,   170,   170,   171,   171,   171,   172,
     172,   172,   173,   174,   178,   199,   208,   217,   226,   237,
     242,   246,   251,   255,   259,   271,   279,   288,   295,   302,
     319,   337,   354,   372,   391,   399,   403,   403,   406,   407,
     408,   409,   417,   432,   438,   444,   450,   458,   458,   476,
     494,   494,   513,   513,   531,   549,   569
};
#endif

#if YYDEBUG || YYERROR_VERBOSE || YYTOKEN_TABLE
/* YYTNAME[SYMBOL-NUM] -- String name of the symbol SYMBOL-NUM.
   First, the terminals, then, starting at YYNTOKENS, nonterminals.  */
static const char *const yytname[] =
{
  "$end", "error", "$undefined", "FNUM", "NUM", "ID", "INT", "FLOAT",
  "CHAR", "INC", "DEC", "RELOP", "IF", "WHILE", "ELSE", "BOOLTRUE",
  "BOOLFALSE", "OR", "AND", "BOOL", "BREAK", "CONTINUE", "'+'", "'-'",
  "'*'", "'/'", "'!'", "UMINUS", "'{'", "'}'", "';'", "'('", "')'", "'='",
  "'['", "']'", "','", "$accept", "P", "@1", "@2", "BLOCK", "@3", "Slist",
  "S", "@4", "@5", "@6", "@7", "@8", "@9", "@10", "EXPR", "E", "W", "I",
  "C", "B", "TYPE", "IDList", "@11", "@12", "@13", "T", 0
};
#endif

# ifdef YYPRINT
/* YYTOKNUM[YYLEX-NUM] -- Internal token number corresponding to
   token YYLEX-NUM.  */
static const yytype_uint16 yytoknum[] =
{
       0,   256,   257,   258,   259,   260,   261,   262,   263,   264,
     265,   266,   267,   268,   269,   270,   271,   272,   273,   274,
     275,   276,    43,    45,    42,    47,    33,   277,   123,   125,
      59,    40,    41,    61,    91,    93,    44
};
# endif

/* YYR1[YYN] -- Symbol number of symbol that rule YYN derives.  */
static const yytype_uint8 yyr1[] =
{
       0,    37,    39,    40,    38,    42,    41,    43,    43,    44,
      44,    44,    45,    46,    47,    44,    48,    49,    44,    50,
      51,    44,    44,    44,    52,    52,    52,    52,    52,    53,
      53,    53,    53,    53,    53,    53,    53,    53,    53,    53,
      53,    53,    53,    53,    54,    55,    56,    56,    57,    57,
      57,    57,    57,    58,    58,    58,    58,    60,    59,    59,
      61,    59,    62,    59,    59,    59,    63
};

/* YYR2[YYN] -- Number of symbols composing right hand side of rule YYN.  */
static const yytype_uint8 yyr2[] =
{
       0,     2,     0,     0,     5,     0,     4,     2,     1,     1,
       3,     2,     0,     0,     0,    11,     0,     0,     9,     0,
       0,     8,     2,     2,     3,     2,     2,     2,     2,     3,
       3,     3,     3,     3,     2,     1,     1,     1,     2,     2,
       2,     2,     2,     4,     1,     1,     4,     0,     3,     3,
       2,     3,     1,     1,     1,     1,     1,     0,     4,     1,
       0,     7,     0,     6,     3,     4,     3
};

/* YYDEFACT[STATE-NAME] -- Default rule to reduce with in state
   STATE-NUM when YYTABLE doesn't specify something else to do.  Zero
   means the default is an error.  */
static const yytype_uint8 yydefact[] =
{
       0,     2,     0,     0,     1,     0,    53,    54,    55,     0,
       0,    45,    44,    56,     0,     0,     5,     9,     0,     8,
       0,     0,     0,     0,    25,    26,     0,    27,    28,    22,
      23,     0,     3,     7,    11,     0,     0,    57,     0,    36,
      35,    37,     0,     0,     0,     0,    24,     0,     0,     4,
      52,     0,     0,     0,     0,     0,     0,    10,    40,    42,
       0,    39,    41,    34,     0,     0,     0,     0,     0,     0,
      38,     6,     0,    50,     0,     0,     0,     0,    62,     0,
       0,     0,    33,    66,    29,    30,    31,    32,    51,    48,
      49,    16,    12,     0,    60,    58,    43,     0,    20,     0,
       0,     0,    17,     0,    13,    63,     0,     0,    21,     0,
      61,    18,    14,    47,     0,    15,     0,     0,    46
};

/* YYDEFGOTO[NTERM-NUM].  */
static const yytype_int8 yydefgoto[] =
{
      -1,     2,     3,    49,    17,    31,    18,    19,    99,   109,
     113,    97,   107,    98,   103,    20,    46,    21,    22,   115,
      52,    23,    38,    56,   101,    93,    47
};

/* YYPACT[STATE-NUM] -- Index in YYTABLE of the portion describing
   STATE-NUM.  */
#define YYPACT_NINF -66
static const yytype_int16 yypact[] =
{
      -6,   -66,    24,   145,   -66,    11,   -66,   -66,   -66,    20,
      40,   -66,   -66,   -66,    -1,    26,   -66,   -66,    69,   -66,
      39,    49,    52,    50,   -66,   -66,    23,   -66,   -66,   -66,
     -66,   145,   -66,   -66,   -66,     8,     8,   -16,    43,   -66,
     -66,     2,    80,    86,    23,     0,    42,    88,    95,   -66,
      81,     8,    25,    31,    23,    90,    59,   -66,   -66,   -66,
      92,   -66,   -66,   -66,    87,    74,    23,    23,    23,    23,
     -66,   -66,   108,   -66,     8,     8,    89,    93,    28,    83,
      50,    85,   -66,   -66,    47,    47,   -66,   -66,   -66,   104,
     -66,   102,   -66,    98,   105,   -66,   -66,   145,   -66,   145,
      50,   100,   145,   109,   145,   -66,    50,   113,   -66,   114,
     -66,   -66,   -66,   123,   116,   -66,   145,   120,   -66
};

/* YYPGOTO[NTERM-NUM].  */
static const yytype_int8 yypgoto[] =
{
     -66,   -66,   -66,   -66,   -66,   -66,   -29,   -18,   -66,   -66,
     -66,   -66,   -66,   -66,   -66,   -66,    -7,   -66,   -66,   -66,
     -35,   101,   -65,   -66,   -66,   -66,   -66
};

/* YYTABLE[YYPACT[STATE-NUM]].  What to do in state STATE-NUM.  If
   positive, shift that token.  If negative, reduce the rule which
   number is the opposite.  If zero, do what YYDEFACT says.
   If YYTABLE_NINF, syntax error.  */
#define YYTABLE_NINF -66
static const yytype_int8 yytable[] =
{
      33,    53,    48,    39,    40,    41,     6,     7,     8,    42,
      43,    58,    59,    50,   -59,    95,    73,    54,    55,    13,
      24,    25,     1,    44,     4,    27,    39,    40,    41,    29,
      33,    45,    42,    43,    51,   105,    60,    63,    64,    89,
      90,   110,    74,    75,    26,    28,    44,    78,    74,    75,
      66,    67,    68,    69,    45,    37,    30,    76,   -64,    84,
      85,    86,    87,    77,    66,    67,    68,    69,   102,    34,
     104,    68,    69,    57,     5,     6,     7,     8,     9,    10,
      35,    11,    12,    36,    33,    61,    33,   117,    13,    14,
      15,    62,    72,    70,    79,    80,    81,    16,    32,    33,
       5,     6,     7,     8,     9,    10,    83,    11,    12,    66,
      67,    68,    69,    88,    13,    14,    15,    91,    94,    82,
      96,    92,    75,    16,    71,     5,     6,     7,     8,     9,
      10,   -19,    11,    12,   100,   -65,   106,   114,   108,    13,
      14,    15,   111,   112,   116,     0,    65,     0,    16,   118,
       5,     6,     7,     8,     9,    10,     0,    11,    12,     0,
       0,     0,     0,     0,    13,    14,    15,     0,     0,     0,
       0,     0,     0,    16
};

static const yytype_int8 yycheck[] =
{
      18,    36,    31,     3,     4,     5,     6,     7,     8,     9,
      10,     9,    10,     5,    30,    80,    51,    33,    34,    19,
       9,    10,    28,    23,     0,     5,     3,     4,     5,    30,
      48,    31,     9,    10,    26,   100,    34,    44,    45,    74,
      75,   106,    17,    18,    33,     5,    23,    54,    17,    18,
      22,    23,    24,    25,    31,     5,    30,    32,    30,    66,
      67,    68,    69,    32,    22,    23,    24,    25,    97,    30,
      99,    24,    25,    30,     5,     6,     7,     8,     9,    10,
      31,    12,    13,    31,   102,     5,   104,   116,    19,    20,
      21,     5,    11,     5,     4,    36,     4,    28,    29,   117,
       5,     6,     7,     8,     9,    10,    32,    12,    13,    22,
      23,    24,    25,     5,    19,    20,    21,    28,    35,    32,
      35,    28,    18,    28,    29,     5,     6,     7,     8,     9,
      10,    29,    12,    13,    36,    30,    36,    14,    29,    19,
      20,    21,    29,    29,    28,    -1,    45,    -1,    28,    29,
       5,     6,     7,     8,     9,    10,    -1,    12,    13,    -1,
      -1,    -1,    -1,    -1,    19,    20,    21,    -1,    -1,    -1,
      -1,    -1,    -1,    28
};

/* YYSTOS[STATE-NUM] -- The (internal number of the) accessing
   symbol of state STATE-NUM.  */
static const yytype_uint8 yystos[] =
{
       0,    28,    38,    39,     0,     5,     6,     7,     8,     9,
      10,    12,    13,    19,    20,    21,    28,    41,    43,    44,
      52,    54,    55,    58,     9,    10,    33,     5,     5,    30,
      30,    42,    29,    44,    30,    31,    31,     5,    59,     3,
       4,     5,     9,    10,    23,    31,    53,    63,    43,    40,
       5,    26,    57,    57,    33,    34,    60,    30,     9,    10,
      34,     5,     5,    53,    53,    58,    22,    23,    24,    25,
       5,    29,    11,    57,    17,    18,    32,    32,    53,     4,
      36,     4,    32,    32,    53,    53,    53,    53,     5,    57,
      57,    28,    28,    62,    35,    59,    35,    48,    50,    45,
      36,    61,    43,    51,    43,    59,    36,    49,    29,    46,
      59,    29,    29,    47,    14,    56,    28,    43,    29
};

#define yyerrok		(yyerrstatus = 0)
#define yyclearin	(yychar = YYEMPTY)
#define YYEMPTY		(-2)
#define YYEOF		0

#define YYACCEPT	goto yyacceptlab
#define YYABORT		goto yyabortlab
#define YYERROR		goto yyerrorlab


/* Like YYERROR except do call yyerror.  This remains here temporarily
   to ease the transition to the new meaning of YYERROR, for GCC.
   Once GCC version 2 has supplanted version 1, this can go.  */

#define YYFAIL		goto yyerrlab

#define YYRECOVERING()  (!!yyerrstatus)

#define YYBACKUP(Token, Value)					\
do								\
  if (yychar == YYEMPTY && yylen == 1)				\
    {								\
      yychar = (Token);						\
      yylval = (Value);						\
      yytoken = YYTRANSLATE (yychar);				\
      YYPOPSTACK (1);						\
      goto yybackup;						\
    }								\
  else								\
    {								\
      yyerror (YY_("syntax error: cannot back up")); \
      YYERROR;							\
    }								\
while (YYID (0))


#define YYTERROR	1
#define YYERRCODE	256


/* YYLLOC_DEFAULT -- Set CURRENT to span from RHS[1] to RHS[N].
   If N is 0, then set CURRENT to the empty location which ends
   the previous symbol: RHS[0] (always defined).  */

#define YYRHSLOC(Rhs, K) ((Rhs)[K])
#ifndef YYLLOC_DEFAULT
# define YYLLOC_DEFAULT(Current, Rhs, N)				\
    do									\
      if (YYID (N))                                                    \
	{								\
	  (Current).first_line   = YYRHSLOC (Rhs, 1).first_line;	\
	  (Current).first_column = YYRHSLOC (Rhs, 1).first_column;	\
	  (Current).last_line    = YYRHSLOC (Rhs, N).last_line;		\
	  (Current).last_column  = YYRHSLOC (Rhs, N).last_column;	\
	}								\
      else								\
	{								\
	  (Current).first_line   = (Current).last_line   =		\
	    YYRHSLOC (Rhs, 0).last_line;				\
	  (Current).first_column = (Current).last_column =		\
	    YYRHSLOC (Rhs, 0).last_column;				\
	}								\
    while (YYID (0))
#endif


/* YY_LOCATION_PRINT -- Print the location on the stream.
   This macro was not mandated originally: define only if we know
   we won't break user code: when these are the locations we know.  */

#ifndef YY_LOCATION_PRINT
# if defined YYLTYPE_IS_TRIVIAL && YYLTYPE_IS_TRIVIAL
#  define YY_LOCATION_PRINT(File, Loc)			\
     fprintf (File, "%d.%d-%d.%d",			\
	      (Loc).first_line, (Loc).first_column,	\
	      (Loc).last_line,  (Loc).last_column)
# else
#  define YY_LOCATION_PRINT(File, Loc) ((void) 0)
# endif
#endif


/* YYLEX -- calling `yylex' with the right arguments.  */

#ifdef YYLEX_PARAM
# define YYLEX yylex (YYLEX_PARAM)
#else
# define YYLEX yylex ()
#endif

/* Enable debugging if requested.  */
#if YYDEBUG

# ifndef YYFPRINTF
#  include <stdio.h> /* INFRINGES ON USER NAME SPACE */
#  define YYFPRINTF fprintf
# endif

# define YYDPRINTF(Args)			\
do {						\
  if (yydebug)					\
    YYFPRINTF Args;				\
} while (YYID (0))

# define YY_SYMBOL_PRINT(Title, Type, Value, Location)			  \
do {									  \
  if (yydebug)								  \
    {									  \
      YYFPRINTF (stderr, "%s ", Title);					  \
      yy_symbol_print (stderr,						  \
		  Type, Value); \
      YYFPRINTF (stderr, "\n");						  \
    }									  \
} while (YYID (0))


/*--------------------------------.
| Print this symbol on YYOUTPUT.  |
`--------------------------------*/

/*ARGSUSED*/
#if (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
static void
yy_symbol_value_print (FILE *yyoutput, int yytype, YYSTYPE const * const yyvaluep)
#else
static void
yy_symbol_value_print (yyoutput, yytype, yyvaluep)
    FILE *yyoutput;
    int yytype;
    YYSTYPE const * const yyvaluep;
#endif
{
  if (!yyvaluep)
    return;
# ifdef YYPRINT
  if (yytype < YYNTOKENS)
    YYPRINT (yyoutput, yytoknum[yytype], *yyvaluep);
# else
  YYUSE (yyoutput);
# endif
  switch (yytype)
    {
      default:
	break;
    }
}


/*--------------------------------.
| Print this symbol on YYOUTPUT.  |
`--------------------------------*/

#if (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
static void
yy_symbol_print (FILE *yyoutput, int yytype, YYSTYPE const * const yyvaluep)
#else
static void
yy_symbol_print (yyoutput, yytype, yyvaluep)
    FILE *yyoutput;
    int yytype;
    YYSTYPE const * const yyvaluep;
#endif
{
  if (yytype < YYNTOKENS)
    YYFPRINTF (yyoutput, "token %s (", yytname[yytype]);
  else
    YYFPRINTF (yyoutput, "nterm %s (", yytname[yytype]);

  yy_symbol_value_print (yyoutput, yytype, yyvaluep);
  YYFPRINTF (yyoutput, ")");
}

/*------------------------------------------------------------------.
| yy_stack_print -- Print the state stack from its BOTTOM up to its |
| TOP (included).                                                   |
`------------------------------------------------------------------*/

#if (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
static void
yy_stack_print (yytype_int16 *bottom, yytype_int16 *top)
#else
static void
yy_stack_print (bottom, top)
    yytype_int16 *bottom;
    yytype_int16 *top;
#endif
{
  YYFPRINTF (stderr, "Stack now");
  for (; bottom <= top; ++bottom)
    YYFPRINTF (stderr, " %d", *bottom);
  YYFPRINTF (stderr, "\n");
}

# define YY_STACK_PRINT(Bottom, Top)				\
do {								\
  if (yydebug)							\
    yy_stack_print ((Bottom), (Top));				\
} while (YYID (0))


/*------------------------------------------------.
| Report that the YYRULE is going to be reduced.  |
`------------------------------------------------*/

#if (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
static void
yy_reduce_print (YYSTYPE *yyvsp, int yyrule)
#else
static void
yy_reduce_print (yyvsp, yyrule)
    YYSTYPE *yyvsp;
    int yyrule;
#endif
{
  int yynrhs = yyr2[yyrule];
  int yyi;
  unsigned long int yylno = yyrline[yyrule];
  YYFPRINTF (stderr, "Reducing stack by rule %d (line %lu):\n",
	     yyrule - 1, yylno);
  /* The symbols being reduced.  */
  for (yyi = 0; yyi < yynrhs; yyi++)
    {
      fprintf (stderr, "   $%d = ", yyi + 1);
      yy_symbol_print (stderr, yyrhs[yyprhs[yyrule] + yyi],
		       &(yyvsp[(yyi + 1) - (yynrhs)])
		       		       );
      fprintf (stderr, "\n");
    }
}

# define YY_REDUCE_PRINT(Rule)		\
do {					\
  if (yydebug)				\
    yy_reduce_print (yyvsp, Rule); \
} while (YYID (0))

/* Nonzero means print parse trace.  It is left uninitialized so that
   multiple parsers can coexist.  */
int yydebug;
#else /* !YYDEBUG */
# define YYDPRINTF(Args)
# define YY_SYMBOL_PRINT(Title, Type, Value, Location)
# define YY_STACK_PRINT(Bottom, Top)
# define YY_REDUCE_PRINT(Rule)
#endif /* !YYDEBUG */


/* YYINITDEPTH -- initial size of the parser's stacks.  */
#ifndef	YYINITDEPTH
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



#if YYERROR_VERBOSE

# ifndef yystrlen
#  if defined __GLIBC__ && defined _STRING_H
#   define yystrlen strlen
#  else
/* Return the length of YYSTR.  */
#if (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
static YYSIZE_T
yystrlen (const char *yystr)
#else
static YYSIZE_T
yystrlen (yystr)
    const char *yystr;
#endif
{
  YYSIZE_T yylen;
  for (yylen = 0; yystr[yylen]; yylen++)
    continue;
  return yylen;
}
#  endif
# endif

# ifndef yystpcpy
#  if defined __GLIBC__ && defined _STRING_H && defined _GNU_SOURCE
#   define yystpcpy stpcpy
#  else
/* Copy YYSRC to YYDEST, returning the address of the terminating '\0' in
   YYDEST.  */
#if (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
static char *
yystpcpy (char *yydest, const char *yysrc)
#else
static char *
yystpcpy (yydest, yysrc)
    char *yydest;
    const char *yysrc;
#endif
{
  char *yyd = yydest;
  const char *yys = yysrc;

  while ((*yyd++ = *yys++) != '\0')
    continue;

  return yyd - 1;
}
#  endif
# endif

# ifndef yytnamerr
/* Copy to YYRES the contents of YYSTR after stripping away unnecessary
   quotes and backslashes, so that it's suitable for yyerror.  The
   heuristic is that double-quoting is unnecessary unless the string
   contains an apostrophe, a comma, or backslash (other than
   backslash-backslash).  YYSTR is taken from yytname.  If YYRES is
   null, do not copy; instead, return the length of what the result
   would have been.  */
static YYSIZE_T
yytnamerr (char *yyres, const char *yystr)
{
  if (*yystr == '"')
    {
      YYSIZE_T yyn = 0;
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
	    /* Fall through.  */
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

  if (! yyres)
    return yystrlen (yystr);

  return yystpcpy (yyres, yystr) - yyres;
}
# endif

/* Copy into YYRESULT an error message about the unexpected token
   YYCHAR while in state YYSTATE.  Return the number of bytes copied,
   including the terminating null byte.  If YYRESULT is null, do not
   copy anything; just return the number of bytes that would be
   copied.  As a special case, return 0 if an ordinary "syntax error"
   message will do.  Return YYSIZE_MAXIMUM if overflow occurs during
   size calculation.  */
static YYSIZE_T
yysyntax_error (char *yyresult, int yystate, int yychar)
{
  int yyn = yypact[yystate];

  if (! (YYPACT_NINF < yyn && yyn <= YYLAST))
    return 0;
  else
    {
      int yytype = YYTRANSLATE (yychar);
      YYSIZE_T yysize0 = yytnamerr (0, yytname[yytype]);
      YYSIZE_T yysize = yysize0;
      YYSIZE_T yysize1;
      int yysize_overflow = 0;
      enum { YYERROR_VERBOSE_ARGS_MAXIMUM = 5 };
      char const *yyarg[YYERROR_VERBOSE_ARGS_MAXIMUM];
      int yyx;

# if 0
      /* This is so xgettext sees the translatable formats that are
	 constructed on the fly.  */
      YY_("syntax error, unexpected %s");
      YY_("syntax error, unexpected %s, expecting %s");
      YY_("syntax error, unexpected %s, expecting %s or %s");
      YY_("syntax error, unexpected %s, expecting %s or %s or %s");
      YY_("syntax error, unexpected %s, expecting %s or %s or %s or %s");
# endif
      char *yyfmt;
      char const *yyf;
      static char const yyunexpected[] = "syntax error, unexpected %s";
      static char const yyexpecting[] = ", expecting %s";
      static char const yyor[] = " or %s";
      char yyformat[sizeof yyunexpected
		    + sizeof yyexpecting - 1
		    + ((YYERROR_VERBOSE_ARGS_MAXIMUM - 2)
		       * (sizeof yyor - 1))];
      char const *yyprefix = yyexpecting;

      /* Start YYX at -YYN if negative to avoid negative indexes in
	 YYCHECK.  */
      int yyxbegin = yyn < 0 ? -yyn : 0;

      /* Stay within bounds of both yycheck and yytname.  */
      int yychecklim = YYLAST - yyn + 1;
      int yyxend = yychecklim < YYNTOKENS ? yychecklim : YYNTOKENS;
      int yycount = 1;

      yyarg[0] = yytname[yytype];
      yyfmt = yystpcpy (yyformat, yyunexpected);

      for (yyx = yyxbegin; yyx < yyxend; ++yyx)
	if (yycheck[yyx + yyn] == yyx && yyx != YYTERROR)
	  {
	    if (yycount == YYERROR_VERBOSE_ARGS_MAXIMUM)
	      {
		yycount = 1;
		yysize = yysize0;
		yyformat[sizeof yyunexpected - 1] = '\0';
		break;
	      }
	    yyarg[yycount++] = yytname[yyx];
	    yysize1 = yysize + yytnamerr (0, yytname[yyx]);
	    yysize_overflow |= (yysize1 < yysize);
	    yysize = yysize1;
	    yyfmt = yystpcpy (yyfmt, yyprefix);
	    yyprefix = yyor;
	  }

      yyf = YY_(yyformat);
      yysize1 = yysize + yystrlen (yyf);
      yysize_overflow |= (yysize1 < yysize);
      yysize = yysize1;

      if (yysize_overflow)
	return YYSIZE_MAXIMUM;

      if (yyresult)
	{
	  /* Avoid sprintf, as that infringes on the user's name space.
	     Don't have undefined behavior even if the translation
	     produced a string with the wrong number of "%s"s.  */
	  char *yyp = yyresult;
	  int yyi = 0;
	  while ((*yyp = *yyf) != '\0')
	    {
	      if (*yyp == '%' && yyf[1] == 's' && yyi < yycount)
		{
		  yyp += yytnamerr (yyp, yyarg[yyi++]);
		  yyf += 2;
		}
	      else
		{
		  yyp++;
		  yyf++;
		}
	    }
	}
      return yysize;
    }
}
#endif /* YYERROR_VERBOSE */


/*-----------------------------------------------.
| Release the memory associated to this symbol.  |
`-----------------------------------------------*/

/*ARGSUSED*/
#if (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
static void
yydestruct (const char *yymsg, int yytype, YYSTYPE *yyvaluep)
#else
static void
yydestruct (yymsg, yytype, yyvaluep)
    const char *yymsg;
    int yytype;
    YYSTYPE *yyvaluep;
#endif
{
  YYUSE (yyvaluep);

  if (!yymsg)
    yymsg = "Deleting";
  YY_SYMBOL_PRINT (yymsg, yytype, yyvaluep, yylocationp);

  switch (yytype)
    {

      default:
	break;
    }
}


/* Prevent warnings from -Wmissing-prototypes.  */

#ifdef YYPARSE_PARAM
#if defined __STDC__ || defined __cplusplus
int yyparse (void *YYPARSE_PARAM);
#else
int yyparse ();
#endif
#else /* ! YYPARSE_PARAM */
#if defined __STDC__ || defined __cplusplus
int yyparse (void);
#else
int yyparse ();
#endif
#endif /* ! YYPARSE_PARAM */



/* The look-ahead symbol.  */
int yychar;

/* The semantic value of the look-ahead symbol.  */
YYSTYPE yylval;

/* Number of syntax errors so far.  */
int yynerrs;



/*----------.
| yyparse.  |
`----------*/

#ifdef YYPARSE_PARAM
#if (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
int
yyparse (void *YYPARSE_PARAM)
#else
int
yyparse (YYPARSE_PARAM)
    void *YYPARSE_PARAM;
#endif
#else /* ! YYPARSE_PARAM */
#if (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
int
yyparse (void)
#else
int
yyparse ()

#endif
#endif
{
  
  int yystate;
  int yyn;
  int yyresult;
  /* Number of tokens to shift before error messages enabled.  */
  int yyerrstatus;
  /* Look-ahead token as an internal (translated) token number.  */
  int yytoken = 0;
#if YYERROR_VERBOSE
  /* Buffer for error messages, and its allocated size.  */
  char yymsgbuf[128];
  char *yymsg = yymsgbuf;
  YYSIZE_T yymsg_alloc = sizeof yymsgbuf;
#endif

  /* Three stacks and their tools:
     `yyss': related to states,
     `yyvs': related to semantic values,
     `yyls': related to locations.

     Refer to the stacks thru separate pointers, to allow yyoverflow
     to reallocate them elsewhere.  */

  /* The state stack.  */
  yytype_int16 yyssa[YYINITDEPTH];
  yytype_int16 *yyss = yyssa;
  yytype_int16 *yyssp;

  /* The semantic value stack.  */
  YYSTYPE yyvsa[YYINITDEPTH];
  YYSTYPE *yyvs = yyvsa;
  YYSTYPE *yyvsp;



#define YYPOPSTACK(N)   (yyvsp -= (N), yyssp -= (N))

  YYSIZE_T yystacksize = YYINITDEPTH;

  /* The variables used to return semantic value and location from the
     action routines.  */
  YYSTYPE yyval;


  /* The number of symbols on the RHS of the reduced rule.
     Keep to zero when no symbol should be popped.  */
  int yylen = 0;

  YYDPRINTF ((stderr, "Starting parse\n"));

  yystate = 0;
  yyerrstatus = 0;
  yynerrs = 0;
  yychar = YYEMPTY;		/* Cause a token to be read.  */

  /* Initialize stack pointers.
     Waste one element of value and location stack
     so that they stay on the same level as the state stack.
     The wasted elements are never initialized.  */

  yyssp = yyss;
  yyvsp = yyvs;

  goto yysetstate;

/*------------------------------------------------------------.
| yynewstate -- Push a new state, which is found in yystate.  |
`------------------------------------------------------------*/
 yynewstate:
  /* In all cases, when you get here, the value and location stacks
     have just been pushed.  So pushing a state here evens the stacks.  */
  yyssp++;

 yysetstate:
  *yyssp = yystate;

  if (yyss + yystacksize - 1 <= yyssp)
    {
      /* Get the current used size of the three stacks, in elements.  */
      YYSIZE_T yysize = yyssp - yyss + 1;

#ifdef yyoverflow
      {
	/* Give user a chance to reallocate the stack.  Use copies of
	   these so that the &'s don't force the real ones into
	   memory.  */
	YYSTYPE *yyvs1 = yyvs;
	yytype_int16 *yyss1 = yyss;


	/* Each stack pointer address is followed by the size of the
	   data in use in that stack, in bytes.  This used to be a
	   conditional around just the two extra args, but that might
	   be undefined if yyoverflow is a macro.  */
	yyoverflow (YY_("memory exhausted"),
		    &yyss1, yysize * sizeof (*yyssp),
		    &yyvs1, yysize * sizeof (*yyvsp),

		    &yystacksize);

	yyss = yyss1;
	yyvs = yyvs1;
      }
#else /* no yyoverflow */
# ifndef YYSTACK_RELOCATE
      goto yyexhaustedlab;
# else
      /* Extend the stack our own way.  */
      if (YYMAXDEPTH <= yystacksize)
	goto yyexhaustedlab;
      yystacksize *= 2;
      if (YYMAXDEPTH < yystacksize)
	yystacksize = YYMAXDEPTH;

      {
	yytype_int16 *yyss1 = yyss;
	union yyalloc *yyptr =
	  (union yyalloc *) YYSTACK_ALLOC (YYSTACK_BYTES (yystacksize));
	if (! yyptr)
	  goto yyexhaustedlab;
	YYSTACK_RELOCATE (yyss);
	YYSTACK_RELOCATE (yyvs);

#  undef YYSTACK_RELOCATE
	if (yyss1 != yyssa)
	  YYSTACK_FREE (yyss1);
      }
# endif
#endif /* no yyoverflow */

      yyssp = yyss + yysize - 1;
      yyvsp = yyvs + yysize - 1;


      YYDPRINTF ((stderr, "Stack size increased to %lu\n",
		  (unsigned long int) yystacksize));

      if (yyss + yystacksize - 1 <= yyssp)
	YYABORT;
    }

  YYDPRINTF ((stderr, "Entering state %d\n", yystate));

  goto yybackup;

/*-----------.
| yybackup.  |
`-----------*/
yybackup:

  /* Do appropriate processing given the current state.  Read a
     look-ahead token if we need one and don't already have one.  */

  /* First try to decide what to do without reference to look-ahead token.  */
  yyn = yypact[yystate];
  if (yyn == YYPACT_NINF)
    goto yydefault;

  /* Not known => get a look-ahead token if don't already have one.  */

  /* YYCHAR is either YYEMPTY or YYEOF or a valid look-ahead symbol.  */
  if (yychar == YYEMPTY)
    {
      YYDPRINTF ((stderr, "Reading a token: "));
      yychar = YYLEX;
    }

  if (yychar <= YYEOF)
    {
      yychar = yytoken = YYEOF;
      YYDPRINTF ((stderr, "Now at end of input.\n"));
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
      if (yyn == 0 || yyn == YYTABLE_NINF)
	goto yyerrlab;
      yyn = -yyn;
      goto yyreduce;
    }

  if (yyn == YYFINAL)
    YYACCEPT;

  /* Count tokens shifted since error; after three, turn off error
     status.  */
  if (yyerrstatus)
    yyerrstatus--;

  /* Shift the look-ahead token.  */
  YY_SYMBOL_PRINT ("Shifting", yytoken, &yylval, &yylloc);

  /* Discard the shifted token unless it is eof.  */
  if (yychar != YYEOF)
    yychar = YYEMPTY;

  yystate = yyn;
  *++yyvsp = yylval;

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
| yyreduce -- Do a reduction.  |
`-----------------------------*/
yyreduce:
  /* yyn is the number of a rule to reduce with.  */
  yylen = yyr2[yyn];

  /* If YYLEN is nonzero, implement the default value of the action:
     `$$ = $1'.

     Otherwise, the following line sets YYVAL to garbage.
     This behavior is undocumented and Bison
     users should not rely upon it.  Assigning to YYVAL
     unconditionally makes the parser a bit smaller, and it avoids a
     GCC warning that YYVAL may be used uninitialized.  */
  yyval = yyvsp[1-yylen];


  YY_REDUCE_PRINT (yyn);
  switch (yyn)
    {
        case 2:
#line 161 "prob.y"
    {push(&st,0);symhead=(struct SymbolTable*)malloc(sizeof(struct SymbolTable));constructSymTable(symhead,symtop);symtop=symhead; printf("Three Address Code\n"); }
    break;

  case 3:
#line 161 "prob.y"
    {pop(&st);}
    break;

  case 4:
#line 161 "prob.y"
    { if(flag){printf("\nAccepted\n");printf("The Symbol Table\n");printSymTable();}}
    break;

  case 5:
#line 163 "prob.y"
    {/*printf("Inside block\n");*/push(&st,0);printf("\n");struct SymbolTable* temp=(struct SymbolTable*)malloc(sizeof(struct SymbolTable));constructSymTable(temp,symtop);symtop=temp;}
    break;

  case 6:
#line 163 "prob.y"
    { pop(&st); printf("\n");symtop=symtop->prev;}
    break;

  case 12:
#line 170 "prob.y"
    {strcpy((yyvsp[(3) - (5)].s)->istrue,gen_label());strcpy((yyvsp[(3) - (5)].s)->isfalse,gen_label());traversal((yyvsp[(3) - (5)].s));printf("%s: ",(yyvsp[(3) - (5)].s)->istrue);}
    break;

  case 13:
#line 170 "prob.y"
    {printf("goto %s\n",(yyvsp[(1) - (7)].addr));}
    break;

  case 14:
#line 170 "prob.y"
    {printf("%s:\n",(yyvsp[(3) - (9)].s)->isfalse);}
    break;

  case 15:
#line 170 "prob.y"
    {printf("%s:\n",(yyvsp[(1) - (11)].addr));}
    break;

  case 16:
#line 171 "prob.y"
    {strcpy((yyvsp[(3) - (5)].s)->istrue,gen_label());strcpy((yyvsp[(3) - (5)].s)->isfalse,gen_label());traversal((yyvsp[(3) - (5)].s));strcpy(nxt,(yyvsp[(3) - (5)].s)->isfalse);printf("%s: ",(yyvsp[(3) - (5)].s)->istrue);}
    break;

  case 17:
#line 171 "prob.y"
    {printf("goto %s\n",(yyvsp[(1) - (7)].addr));}
    break;

  case 18:
#line 171 "prob.y"
    {printf("%s:\n",(yyvsp[(3) - (9)].s)->isfalse);}
    break;

  case 19:
#line 172 "prob.y"
    {strcpy((yyvsp[(3) - (5)].s)->istrue,gen_label());strcpy((yyvsp[(3) - (5)].s)->isfalse,gen_label());traversal((yyvsp[(3) - (5)].s));printf("%s: ",(yyvsp[(3) - (5)].s)->istrue);}
    break;

  case 20:
#line 172 "prob.y"
    {printf("goto %s\n",(yyvsp[(1) - (6)].addr));}
    break;

  case 21:
#line 172 "prob.y"
    {printf("%s:\n",(yyvsp[(3) - (8)].s)->isfalse);}
    break;

  case 22:
#line 173 "prob.y"
    {printf("goto %s\n",nxt);}
    break;

  case 23:
#line 174 "prob.y"
    {printf("goto %s\n",loop);}
    break;

  case 24:
#line 178 "prob.y"
    {
              
               if(!isDeclared(symtop,(yyvsp[(1) - (3)].addr))){flag=false;printf("error: %s was not declared in the scope\n",(yyvsp[(1) - (3)].addr));};  
              //  strcpy($$,$1);
                char* idtype = getType(symtop,(yyvsp[(1) - (3)].addr));
                if(strcmp(idtype,(yyvsp[(3) - (3)].tc)->type)==0){
                    strcpy(str,(yyvsp[(1) - (3)].addr));
                    strcat(str,"=");
                    strcat(str,(yyvsp[(3) - (3)].tc)->addr);
                    printf("%s\n",str);
                }
                else{
                    strcpy(str,(yyvsp[(1) - (3)].addr));
                    strcat(str,"= (");
                    strcat(str,idtype);
                    strcat(str,")");
                    strcat(str,(yyvsp[(3) - (3)].tc)->addr);
                    printf("%s\n",str);
                }
       
            }
    break;

  case 25:
#line 199 "prob.y"
    {;
            
             strcpy(str,(yyvsp[(1) - (2)].addr));
             strcat(str,"=");
             strcat(str,(yyvsp[(1) - (2)].addr));
             strcat(str,"+1");
             printf("%s\n",str);
            
             if(!isDeclared(symtop,(yyvsp[(1) - (2)].addr))){flag=false;printf("error: %s was not declared in the scope\n",(yyvsp[(1) - (2)].addr));}}
    break;

  case 26:
#line 208 "prob.y"
    { 
         
            strcpy(str,(yyvsp[(1) - (2)].addr));
             strcat(str,"=");
             strcat(str,(yyvsp[(1) - (2)].addr));
             strcat(str,"-1");
             printf("%s\n",str);
            
             if(!isDeclared(symtop,(yyvsp[(1) - (2)].addr))){flag=false;printf("error: %s was not declared in the scope\n",(yyvsp[(1) - (2)].addr));}}
    break;

  case 27:
#line 217 "prob.y"
    {;
            
             strcpy(str,(yyvsp[(2) - (2)].addr));
             strcat(str,"=");
             strcat(str,(yyvsp[(2) - (2)].addr));
             strcat(str,"+1");
             printf("%s\n",str);
            
             if(!isDeclared(symtop,(yyvsp[(2) - (2)].addr))){flag=false;printf("error: %s was not declared in the scope\n",(yyvsp[(2) - (2)].addr));}}
    break;

  case 28:
#line 226 "prob.y"
    {;
            
             strcpy(str,(yyvsp[(2) - (2)].addr));
             strcat(str,"=");
             strcat(str,(yyvsp[(2) - (2)].addr));
             strcat(str,"-1");
             printf("%s\n",str);
            
             if(!isDeclared(symtop,(yyvsp[(2) - (2)].addr))){flag=false;printf("error: %s was not declared in the scope\n",(yyvsp[(2) - (2)].addr));}}
    break;

  case 29:
#line 237 "prob.y"
    { 

                    (yyval.tc)=(struct tc*)malloc(sizeof(struct tc));
                    strcpy((yyval.tc)->type,typecast((yyval.tc),(yyvsp[(1) - (3)].tc),"+",(yyvsp[(3) - (3)].tc)));   
                }
    break;

  case 30:
#line 242 "prob.y"
    {  
                   (yyval.tc)=(struct tc*)malloc(sizeof(struct tc));
                    strcpy((yyval.tc)->type,typecast((yyval.tc),(yyvsp[(1) - (3)].tc),"-",(yyvsp[(3) - (3)].tc)));     
                }
    break;

  case 31:
#line 246 "prob.y"
    {
                   (yyval.tc)=(struct tc*)malloc(sizeof(struct tc));
                    strcpy((yyval.tc)->type,typecast((yyval.tc),(yyvsp[(1) - (3)].tc),"*",(yyvsp[(3) - (3)].tc)));   
                      
                }
    break;

  case 32:
#line 251 "prob.y"
    {
                   (yyval.tc)=(struct tc*)malloc(sizeof(struct tc));
                    strcpy((yyval.tc)->type,typecast((yyval.tc),(yyvsp[(1) - (3)].tc),"/",(yyvsp[(3) - (3)].tc)));   
                }
    break;

  case 33:
#line 255 "prob.y"
    {
                    (yyval.tc)=(struct tc*)malloc(sizeof(struct tc));
                    strcpy((yyval.tc)->addr,(yyvsp[(2) - (3)].tc)->addr);
                }
    break;

  case 34:
#line 259 "prob.y"
    { 
                              (yyval.tc)=(struct tc*)malloc(sizeof(struct tc));
                              strcpy((yyval.tc)->addr,gen_var());
                              strcpy(str,(yyval.tc)->addr);
                              strcat(str,"=");
                              strcat(str," -");
                              strcat(str,(yyvsp[(2) - (2)].tc)->addr);
                              printf("%s\n",str);

                          }
    break;

  case 35:
#line 271 "prob.y"
    {	 (yyval.tc)=(struct tc*)malloc(sizeof(struct tc));
            strcpy((yyval.tc)->addr,gen_var());
               strcpy(str,(yyval.tc)->addr);
                strcat(str,"=");
                strcat(str,(yyvsp[(1) - (1)].addr));    
                 printf("%s\n",str);  
                   
           }
    break;

  case 36:
#line 279 "prob.y"
    {
    (yyval.tc)=(struct tc*)malloc(sizeof(struct tc));
                 strcpy((yyval.tc)->addr,gen_var());
               strcpy(str,(yyval.tc)->addr);
                strcat(str,"=");
                strcat(str,(yyvsp[(1) - (1)].addr));    
                 printf("%s\n",str); 
}
    break;

  case 37:
#line 288 "prob.y"
    {
                 (yyval.tc)=(struct tc*)malloc(sizeof(struct tc));
             	(yyval.tc)->flag=false;
                 strcpy((yyval.tc)->addr,(yyvsp[(1) - (1)].addr)); 
                 if(!isDeclared(symtop,(yyvsp[(1) - (1)].addr))){flag=false;printf("error: %s was not declared in the scope\n",(yyvsp[(1) - (1)].addr));}
                 strcpy((yyval.tc)->type,getType(symtop,(yyvsp[(1) - (1)].addr)));
            }
    break;

  case 38:
#line 295 "prob.y"
    {
     		(yyval.tc)=(struct tc*)malloc(sizeof(struct tc));
     		(yyval.tc)->flag=(yyvsp[(1) - (2)].tc)->flag;
     		 strcpy((yyval.tc)->addr,(yyvsp[(2) - (2)].addr));
     		 strcpy((yyval.tc)->etype,(yyvsp[(1) - (2)].tc)->addr);
     		 if(!isDeclared(symtop,(yyvsp[(2) - (2)].addr))){flag=false;printf("error: %s was not declared in the scope\n",(yyvsp[(2) - (2)].addr));}
             strcpy((yyval.tc)->type,getType(symtop,(yyvsp[(2) - (2)].addr)));}
    break;

  case 39:
#line 302 "prob.y"
    {
              (yyval.tc)=(struct tc*)malloc(sizeof(struct tc));
             strcpy((yyval.tc)->addr,gen_var());
             strcpy((yyval.tc)->type,getType(symtop,(yyvsp[(2) - (2)].addr)));
             strcpy(str,(yyval.tc)->addr);

              strcat(str,"=");
              strcat(str,(yyvsp[(2) - (2)].addr));
              strcat(str,"+1");
              printf("%s\n",str);

              strcpy(str,(yyvsp[(2) - (2)].addr));
              strcat(str,"=");
              strcat(str,(yyval.tc)->addr);
              printf("%s\n",str);
            if(!isDeclared(symtop,(yyvsp[(2) - (2)].addr))){flag=false;printf("error: %s was not declared in the scope\n",(yyvsp[(2) - (2)].addr));}
         }
    break;

  case 40:
#line 319 "prob.y"
    {
             (yyval.tc)=(struct tc*)malloc(sizeof(struct tc));
             strcpy((yyval.tc)->addr,gen_var());
             strcpy((yyval.tc)->type,getType(symtop,(yyvsp[(1) - (2)].addr)));
             strcpy(str,(yyval.tc)->addr);

              strcat(str,"=");
              strcat(str,(yyvsp[(1) - (2)].addr));
              strcat(str,"+1");
              printf("%s\n",str);

              strcpy(str,(yyvsp[(1) - (2)].addr));
              strcat(str,"=");
              strcat(str,(yyval.tc)->addr);
              printf("%s\n",str);
            if(!isDeclared(symtop,(yyvsp[(1) - (2)].addr))){flag=false;printf("error: %s was not declared in the scope\n",(yyvsp[(1) - (2)].addr));}

         }
    break;

  case 41:
#line 337 "prob.y"
    {
            (yyval.tc)=(struct tc*)malloc(sizeof(struct tc));
             strcpy((yyval.tc)->addr,gen_var());
             strcpy((yyval.tc)->type,getType(symtop,(yyvsp[(2) - (2)].addr)));
             strcpy(str,(yyval.tc)->addr);

              strcat(str,"=");
              strcat(str,(yyvsp[(2) - (2)].addr));
              strcat(str,"-1");
              printf("%s\n",str);

              strcpy(str,(yyvsp[(1) - (2)].addr));
              strcat(str,"=");
              strcat(str,(yyval.tc)->addr);
              printf("%s\n",str);
            if(!isDeclared(symtop,(yyvsp[(2) - (2)].addr))){flag=false;printf("error: %s was not declared in the scope\n",(yyvsp[(2) - (2)].addr));}
         }
    break;

  case 42:
#line 354 "prob.y"
    {
             (yyval.tc)=(struct tc*)malloc(sizeof(struct tc));
             strcpy((yyval.tc)->addr,gen_var());
             strcpy((yyval.tc)->type,getType(symtop,(yyvsp[(1) - (2)].addr)));
             strcpy(str,(yyval.tc)->addr);

              strcat(str,"=");
              strcat(str,(yyvsp[(1) - (2)].addr));
              strcat(str,"-1");
              printf("%s\n",str);

              strcpy(str,(yyvsp[(1) - (2)].addr));
              strcat(str,"=");
              strcat(str,(yyval.tc)->addr);
              printf("%s\n",str);
            if(!isDeclared(symtop,(yyvsp[(1) - (2)].addr))){flag=false;printf("error: %s was not declared in the scope\n",(yyvsp[(1) - (2)].addr));}

         }
    break;

  case 43:
#line 372 "prob.y"
    {
      (yyval.tc)=(struct tc*)malloc(sizeof(struct tc));
      char* temp = gen_var();
      strcpy(str,temp);
      strcat(str,"=");
      strcat(str,(yyvsp[(3) - (4)].addr));
      strcat(str,"*");
      int s=w;
      strcat(str,itoa(s));
      printf("%s\n",str);
      strcpy((yyval.tc)->addr,(yyvsp[(1) - (4)].addr));
      strcat((yyval.tc)->addr,"[");
      strcat((yyval.tc)->addr,temp);
      strcat((yyval.tc)->addr,"]");
      if(!isDeclared(symtop,(yyvsp[(1) - (4)].addr))){flag=false;printf("Error: %s was not declared in the scope\n",(yyvsp[(1) - (4)].addr));}
      }
    break;

  case 44:
#line 391 "prob.y"
    {
            strcpy((yyval.addr),gen_label());
            strcpy(loop,(yyval.addr));
            printf("%s:\n",(yyval.addr));
          }
    break;

  case 45:
#line 399 "prob.y"
    {
      strcpy((yyval.addr),gen_label());
   }
    break;

  case 46:
#line 403 "prob.y"
    {}
    break;

  case 48:
#line 406 "prob.y"
    {(yyval.s)= (struct s*)malloc(sizeof(struct s));(yyval.s)->left=(yyvsp[(1) - (3)].s);(yyval.s)->right=(yyvsp[(3) - (3)].s);strcpy((yyval.s)->op,"||");}
    break;

  case 49:
#line 407 "prob.y"
    {(yyval.s)= (struct s*)malloc(sizeof(struct s));(yyval.s)->left=(yyvsp[(1) - (3)].s);(yyval.s)->right=(yyvsp[(3) - (3)].s);strcpy((yyval.s)->op,"&&");}
    break;

  case 50:
#line 408 "prob.y"
    {(yyval.s)= (struct s*)malloc(sizeof(struct s));(yyval.s)->left=NULL;(yyval.s)->right=(yyvsp[(2) - (2)].s);strcpy((yyval.s)->op,"!");}
    break;

  case 51:
#line 409 "prob.y"
    {
                                    (yyval.s)= (struct s*)malloc(sizeof(struct s));              
                                    strcpy((yyval.s)->code,(yyvsp[(1) - (3)].addr));
                                    strcat((yyval.s)->code ,(yyvsp[(2) - (3)].addr));
                                    strcat((yyval.s)->code ,(yyvsp[(3) - (3)].addr));
                                    
                                    
                    }
    break;

  case 52:
#line 417 "prob.y"
    {
                                    (yyval.s)= (struct s*)malloc(sizeof(struct s));              
                                    strcpy((yyval.s)->code,(yyvsp[(1) - (1)].addr));            
                                    
                    }
    break;

  case 53:
#line 432 "prob.y"
    {(yyval.Node)= (struct Node*)malloc(sizeof(struct Node));
            
            strcpy(type,"int");
            w=4;
            (yyval.Node)->w=4;
            }
    break;

  case 54:
#line 438 "prob.y"
    {(yyval.Node)= (struct Node*)malloc(sizeof(struct Node));
            strcpy(type,"float");
            w=8;
            (yyval.Node)->w=8;
        
            }
    break;

  case 55:
#line 444 "prob.y"
    {(yyval.Node)= (struct Node*)malloc(sizeof(struct Node));
            strcpy(type,"char");
            w=1;
            (yyval.Node)->w=1;
           
            }
    break;

  case 56:
#line 450 "prob.y"
    {(yyval.Node)= (struct Node*)malloc(sizeof(struct Node));
            strcpy(type,"bool");
            w=1;
            (yyval.Node)->w=1;
           
            }
    break;

  case 57:
#line 458 "prob.y"
    {
        if(check(symtop,(yyvsp[(1) - (1)].addr),type)==1){
            flag=false;
            printf("error:redeclaration of %s\n",(yyvsp[(1) - (1)].addr));
        }
        else if(check(symtop,(yyvsp[(1) - (1)].addr),type)==2){
            flag=false;
            printf("error:conflicting types for %s\n",(yyvsp[(1) - (1)].addr));
        }
        else{
        
        insert(symtop,peek(st),(yyvsp[(1) - (1)].addr),type);
        int x=peek(st);
        pop(&st);
        x = x+w;
        push(&st,x);
        }

}
    break;

  case 59:
#line 476 "prob.y"
    {
         if(check(symtop,(yyvsp[(1) - (1)].addr),type)==1){
            flag=false;
            printf("error:redeclaration of %s\n",(yyvsp[(1) - (1)].addr));
        }
        else if(check(symtop,(yyvsp[(1) - (1)].addr),type)==2){
            flag=false;
            printf("error:conflicting types for %s\n",(yyvsp[(1) - (1)].addr));
        }
        else{
        insert(symtop,peek(st),(yyvsp[(1) - (1)].addr),type);
        int x=peek(st);
        pop(&st);
        x = x+w;
        push(&st,x);
        
        }
}
    break;

  case 60:
#line 494 "prob.y"
    {
     if(check(symtop,(yyvsp[(1) - (4)].addr),type)==1){
        flag=false;
            printf("error: redeclaration of %s\n",(yyvsp[(1) - (4)].addr));
        }
        else if(check(symtop,(yyvsp[(1) - (4)].addr),type)==2){
            flag=false;
            printf("error:conflicting types for %s\n",(yyvsp[(1) - (4)].addr));
        }
        else{
    strcat(type," ");
    strcat (type,"array");
    insert(symtop,peek(st),(yyvsp[(1) - (4)].addr),type);  
    int x=peek(st);
    pop(&st);
    x = x+w*atoi((yyvsp[(3) - (4)].addr));
    push(&st,x); 
        }
    }
    break;

  case 62:
#line 513 "prob.y"
    {
 if(check(symtop,(yyvsp[(1) - (3)].addr),type)==1){
           flag=false;
            printf("error:redeclaration of %s\n",(yyvsp[(1) - (3)].addr));
        }
        else if(check(symtop,(yyvsp[(1) - (3)].addr),type)==2){
            flag=false;
            printf("error:conflicting types for %s\n",(yyvsp[(1) - (3)].addr));
        }
        else{
   insert(symtop,peek(st),(yyvsp[(1) - (3)].addr),type);
   int x=peek(st);
    pop(&st);
    x = x+w;
    push(&st,x);
    printf("%s=%s\n",(yyvsp[(1) - (3)].addr),(yyvsp[(3) - (3)].tc)->addr);
        }
}
    break;

  case 64:
#line 531 "prob.y"
    {
 if(check(symtop,(yyvsp[(1) - (3)].addr),type)==1){
           flag=false;
            printf("error:redeclaration of %s\n",(yyvsp[(1) - (3)].addr));
        }
        else if(check(symtop,(yyvsp[(1) - (3)].addr),type)==2){
            flag=false;
            printf("error:conflicting types for %s\n",(yyvsp[(1) - (3)].addr));
        }
        else{
   insert(symtop,peek(st),(yyvsp[(1) - (3)].addr),type);
   int x=peek(st);
    pop(&st);
    x = x+w;
    push(&st,x);
    printf("%s=%s\n",(yyvsp[(1) - (3)].addr),(yyvsp[(3) - (3)].tc)->addr);
        }
}
    break;

  case 65:
#line 549 "prob.y"
    {
     if(check(symtop,(yyvsp[(1) - (4)].addr),type)==1){
        flag=false;
            printf("error: redeclaration of %s\n",(yyvsp[(1) - (4)].addr));
        }
        else if(check(symtop,(yyvsp[(1) - (4)].addr),type)==2){
            flag=false;
            printf("error:conflicting types for %s\n",(yyvsp[(1) - (4)].addr));
        }
        else{
    strcat(type," ");
    strcat (type,"array");
    insert(symtop,peek(st),(yyvsp[(1) - (4)].addr),type);  
    int x=peek(st);
    pop(&st);
    x = x+w*atoi((yyvsp[(3) - (4)].addr));
    push(&st,x); 
        }
    }
    break;

  case 66:
#line 569 "prob.y"
    {
            (yyval.tc)=(struct tc*)malloc(sizeof(struct tc));
            strcpy((yyval.tc)->addr,type);
            (yyval.tc)->flag=true;
        }
    break;


/* Line 1267 of yacc.c.  */
#line 2213 "y.tab.c"
      default: break;
    }
  YY_SYMBOL_PRINT ("-> $$ =", yyr1[yyn], &yyval, &yyloc);

  YYPOPSTACK (yylen);
  yylen = 0;
  YY_STACK_PRINT (yyss, yyssp);

  *++yyvsp = yyval;


  /* Now `shift' the result of the reduction.  Determine what state
     that goes to, based on the state we popped back to and the rule
     number reduced by.  */

  yyn = yyr1[yyn];

  yystate = yypgoto[yyn - YYNTOKENS] + *yyssp;
  if (0 <= yystate && yystate <= YYLAST && yycheck[yystate] == *yyssp)
    yystate = yytable[yystate];
  else
    yystate = yydefgoto[yyn - YYNTOKENS];

  goto yynewstate;


/*------------------------------------.
| yyerrlab -- here on detecting error |
`------------------------------------*/
yyerrlab:
  /* If not already recovering from an error, report this error.  */
  if (!yyerrstatus)
    {
      ++yynerrs;
#if ! YYERROR_VERBOSE
      yyerror (YY_("syntax error"));
#else
      {
	YYSIZE_T yysize = yysyntax_error (0, yystate, yychar);
	if (yymsg_alloc < yysize && yymsg_alloc < YYSTACK_ALLOC_MAXIMUM)
	  {
	    YYSIZE_T yyalloc = 2 * yysize;
	    if (! (yysize <= yyalloc && yyalloc <= YYSTACK_ALLOC_MAXIMUM))
	      yyalloc = YYSTACK_ALLOC_MAXIMUM;
	    if (yymsg != yymsgbuf)
	      YYSTACK_FREE (yymsg);
	    yymsg = (char *) YYSTACK_ALLOC (yyalloc);
	    if (yymsg)
	      yymsg_alloc = yyalloc;
	    else
	      {
		yymsg = yymsgbuf;
		yymsg_alloc = sizeof yymsgbuf;
	      }
	  }

	if (0 < yysize && yysize <= yymsg_alloc)
	  {
	    (void) yysyntax_error (yymsg, yystate, yychar);
	    yyerror (yymsg);
	  }
	else
	  {
	    yyerror (YY_("syntax error"));
	    if (yysize != 0)
	      goto yyexhaustedlab;
	  }
      }
#endif
    }



  if (yyerrstatus == 3)
    {
      /* If just tried and failed to reuse look-ahead token after an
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

  /* Else will try to reuse look-ahead token after shifting the error
     token.  */
  goto yyerrlab1;


/*---------------------------------------------------.
| yyerrorlab -- error raised explicitly by YYERROR.  |
`---------------------------------------------------*/
yyerrorlab:

  /* Pacify compilers like GCC when the user code never invokes
     YYERROR and the label yyerrorlab therefore never appears in user
     code.  */
  if (/*CONSTCOND*/ 0)
     goto yyerrorlab;

  /* Do not reclaim the symbols of the rule which action triggered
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
  yyerrstatus = 3;	/* Each real token shifted decrements this.  */

  for (;;)
    {
      yyn = yypact[yystate];
      if (yyn != YYPACT_NINF)
	{
	  yyn += YYTERROR;
	  if (0 <= yyn && yyn <= YYLAST && yycheck[yyn] == YYTERROR)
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
		  yystos[yystate], yyvsp);
      YYPOPSTACK (1);
      yystate = *yyssp;
      YY_STACK_PRINT (yyss, yyssp);
    }

  if (yyn == YYFINAL)
    YYACCEPT;

  *++yyvsp = yylval;


  /* Shift the error token.  */
  YY_SYMBOL_PRINT ("Shifting", yystos[yyn], yyvsp, yylsp);

  yystate = yyn;
  goto yynewstate;


/*-------------------------------------.
| yyacceptlab -- YYACCEPT comes here.  |
`-------------------------------------*/
yyacceptlab:
  yyresult = 0;
  goto yyreturn;

/*-----------------------------------.
| yyabortlab -- YYABORT comes here.  |
`-----------------------------------*/
yyabortlab:
  yyresult = 1;
  goto yyreturn;

#ifndef yyoverflow
/*-------------------------------------------------.
| yyexhaustedlab -- memory exhaustion comes here.  |
`-------------------------------------------------*/
yyexhaustedlab:
  yyerror (YY_("memory exhausted"));
  yyresult = 2;
  /* Fall through.  */
#endif

yyreturn:
  if (yychar != YYEOF && yychar != YYEMPTY)
     yydestruct ("Cleanup: discarding lookahead",
		 yytoken, &yylval);
  /* Do not reclaim the symbols of the rule which action triggered
     this YYABORT or YYACCEPT.  */
  YYPOPSTACK (yylen);
  YY_STACK_PRINT (yyss, yyssp);
  while (yyssp != yyss)
    {
      yydestruct ("Cleanup: popping",
		  yystos[*yyssp], yyvsp);
      YYPOPSTACK (1);
    }
#ifndef yyoverflow
  if (yyss != yyssa)
    YYSTACK_FREE (yyss);
#endif
#if YYERROR_VERBOSE
  if (yymsg != yymsgbuf)
    YYSTACK_FREE (yymsg);
#endif
  /* Make sure YYID is used.  */
  return YYID (yyresult);
}


#line 577 "prob.y"


char* gen_var(){
    char *temp = (char*)calloc(20,sizeof(char));
    sprintf(temp,"t%d",idx);
    idx = idx+1;
  
    return temp;
}

char* gen_label(){
    char *temp = (char*)calloc(20,sizeof(char));
    sprintf(temp,"L%d",idx1);
    idx1 = idx1+1;
  
    return temp;
}

int yyerror(char * s){

    printf("Not Accepted:  %s\n",s);

    return 0;
}
bool isDeclared(struct SymbolTable* s,char lexeme[]){
    struct SymbolTable* temp=s;
   //printf("%d\n",s);
    while(temp!=NULL){
        struct Row* h=temp->head;
        for(struct Row* i=h;i!=NULL;i=i->next){
            if(strcmp(i->lexeme,lexeme)==0){
                return true;
            }
        }
        temp=temp->prev;
    }
       return false;
}
char* getType(struct SymbolTable* s,char lexeme[]){
    struct SymbolTable* temp=s;
   //printf("%d\n",s);
    while(temp!=NULL){
        struct Row* h=temp->head;
        for(struct Row* i=h;i!=NULL;i=i->next){
            if(strcmp(i->lexeme,lexeme)==0){
                return i->type;
            }
        }
        
        temp=temp->prev;
    }
    return "error";
}
int  check(struct SymbolTable* s,char lexeme [ ], char type[]){
    struct Row* h=s->head;
    for(struct Row* i=h;i!=NULL;i=i->next){
        if(strcmp(h->lexeme,lexeme)==0){
            if(strcmp(h->type,type)==0)return 1;
            return 2;
        }
    }
    return 0;
 }
 void insert(struct SymbolTable* s,int addr , char lexeme [ ], char type[]){
    

    if(s->head == NULL){
       counter++;
       struct Row* temp=(struct Row*)malloc(sizeof(struct Row));
       if(global==NULL&&head==NULL){
        global= temp;
        head=global;
       }
       else{
        global->next=temp;
        global=temp;
        global->next=NULL;
       }
        
       s->head = global;
       s->head->address = addr;
       strcpy(s->head->lexeme,lexeme);
       strcpy(s->head->type,type);
       s->tail=s->head;
       s->head->next=NULL;
       /* 
       printf("%d\n",counter);
       printf("%#06x %s %s\n",addr,lexeme,type); 
       */
    }
    else{
        struct Row*  newRow = (struct Row*)malloc(sizeof(struct Row));
        newRow->address = addr;
        strcpy(newRow->lexeme,lexeme);
        strcpy(newRow->type,type);
        global->next=newRow;
        global=newRow;
        global->next=NULL;
        s->tail->next = newRow;
        s->tail = newRow;
        s->tail->next=NULL;
        /* printf("%d\n",counter);
        printf("%#06x %s %s\n",addr,lexeme,type); */
    }

} 


void constructSymTable(struct SymbolTable* s,struct SymbolTable* prev){
  //  printf("Inside constructSymTable\n");
    s->prev=prev;
    s->head=NULL;
    s->tail=NULL;
}

void printSymTable(){
    struct Row* p = head;
    while(p!=NULL){
        printf("%#06x %s %s\n",p->address,p->lexeme,p->type);
        p=p->next;
    } 
}

char* itoa(int num){
    int len, i = 0, q = 0, temp = num;
    char* str = (char*) malloc(sizeof(char)*10);
    if(num == 0){
        str[0] = '0';
        return str;
    }
    while(temp > 0){
        int rem = temp%10;
        q = 10*q + rem;
        temp /= 10;
    }
    temp = q;
    while(temp > 0){
        int rem = temp%10;
        str[i] = '0' + rem;
        temp /= 10;
        i++;
    }
    return str;
}

int getSize(struct SymbolTable* s,char var_name[]){
    struct SymbolTable* temp=s;
    while(temp!=NULL){
        struct Row* h=temp->head;
        for(struct Row* i=h;i!=NULL;i=i->next){
            if(strcmp(i->lexeme,var_name)==0){
                if(strcmp(i->type,"int array")==0||strcmp(i->type,"int")==0){return 4;}
                else if (strcmp(i->type,"char array")==0||strcmp(i->type,"char")==0){return 1;}
                else if (strcmp(i->type,"long array")==0||strcmp(i->type,"long")==0){return 4;}
                else if (strcmp(i->type,"float array")==0||strcmp(i->type,"float")==0){return 4;}
                else if(strcmp(i->type,"double array")==0||strcmp(i->type,"double")==0){return 4;}
            }
        }
        temp=temp->prev;
    }
    return -1;
}
void traversal(struct s* node){
    if(node==NULL)return;
    else{
        if(node->left==NULL && node->right==NULL){
            printf("if %s goto %s\n",node->code,node->istrue);
            printf("goto %s\n",node->isfalse);
        }
        else if(strcmp(node->op,"!")==0){
             struct s* r=node->right;
             strcpy(r->istrue,node->isfalse);
             strcpy(r->isfalse,node->istrue);
             traversal(r);
        }
        else if(strcmp(node->op,"||")==0){
            struct s* l=node->left;
            struct s* r=node->right;
            strcpy(l->istrue,node->istrue);
            strcpy(l->isfalse,gen_label());
            strcpy(r->istrue,node->istrue);
            strcpy(r->isfalse,node->isfalse);
            traversal(l);
            printf("%s: ",l->isfalse);
            traversal(r);

        }
        else if(strcmp(node->op,"&&")==0){
            struct s* l=node->left;
            struct s* r=node->right;
            strcpy(l->istrue,gen_label());
            strcpy(l->isfalse,node->isfalse);
            strcpy(r->istrue,node->istrue);
            strcpy(r->isfalse,node->isfalse);
            traversal(l);
            printf("%s: ",l->istrue);
            traversal(r);
        }

    }
}
char* typecast(struct tc* $$,struct tc* $1,char* op,struct tc* $3){
		if(!$1->flag && !$3->flag){
		            if((strcmp($1->type,"double")==0) && strcmp($3->type,"double")==0){
		                strcpy($$->addr,gen_var());
		                strcpy(str,$$->addr);
		                strcat(str,"=");
		                strcat(str,$1->addr);
		                strcat(str,op);
		                strcat(str,$3->addr);
		                printf("%s\n",str);return "double";
		            }
		            else if(strcmp($1->type,"double")==0){
		                strcpy($$->type,"double");
		                strcpy($$->addr,gen_var());
		                strcpy(str,$$->addr);
		                strcat(str,"=");
		                strcat(str,$1->addr);
		                strcat(str,op);
		                strcat(str,"(double)");
		                strcat(str,$3->addr);
		                printf("%s\n",str);return "double";
		            }
		            else if(strcmp($3->type,"double")==0){
		                strcpy($$->type,"double");
		                strcpy($$->addr,gen_var());
		                strcpy(str,$$->addr);
		                strcat(str,"=");
		                strcat(str,"(double)");
		                strcat(str,$1->addr);
		                strcat(str,op);
		                strcat(str,$3->addr);
		                printf("%s\n",str);return "double";
		            }
		            else if(strcmp($1->type,"float")==0 && strcmp($3->type,"float")==0){
		                strcpy($$->type,"float");
		                strcpy($$->addr,gen_var());
		                strcpy(str,$$->addr);
		                strcat(str,"=");
		                strcat(str,$1->addr);
		                strcat(str,op);
		                strcat(str,$3->addr);
		                printf("%s\n",str);return "float";

		            }
		            else if(strcmp($1->type,"float")==0){

		                strcpy($$->type,"float");
		                strcpy($$->addr,gen_var());
		                strcpy(str,$$->addr);
		                strcat(str,"=");
		                strcat(str,$1->addr);
		                strcat(str,op);
		                strcat(str,"(float)");
		                strcat(str,$3->addr);
		                printf("%s\n",str);return "float";
		            }
		            else if(strcmp($3->type,"float")==0){
		                strcpy($$->type,"float");
		                strcpy($$->addr,gen_var());
		                strcpy(str,$$->addr);
		                strcat(str,"=");
		                strcat(str,"(float)");
		                strcat(str,$1->addr);
		                strcat(str,op);
		                strcat(str,$3->addr);
		                printf("%s\n",str);
		                return "float";
		            }
		            else if((strcmp($1->type,"long")==0) && (strcmp($3->type,"long")==0)){
		                strcpy($$->type,"long");
		                strcpy($$->addr,gen_var());
		                strcpy(str,$$->addr);
		                strcat(str,"=");
		                strcat(str,$1->addr);
		                strcat(str,op);
		                strcat(str,$3->addr);
		                printf("%s\n",str);
		                return "long";

		            }
		            else if(strcmp($1->type,"long")==0){
		                strcpy($$->type,"long");
		                strcpy($$->addr,gen_var());
		                strcpy(str,$$->addr);
		                strcat(str,"=");
		                strcat(str,$1->addr);
		                strcat(str,op);
		                strcat(str,"(long)");
		                strcat(str,$3->addr);
		                printf("%s\n",str);
		                return "long";
		            }
		            else if(strcmp($3->type,"long")==0){
		                strcpy($$->type,"long");
		                strcpy($$->addr,gen_var());
		                strcpy(str,$$->addr);
		                strcat(str,"=");
		                strcat(str,"(long)");
		                strcat(str,$1->addr);
		                strcat(str,op);
		                strcat(str,$3->addr);
		                printf("%s\n",str);return "long";
		            }
		            else{
		            strcpy($$->type,"int");
		            strcpy($$->addr,gen_var());
		            strcpy(str,$$->addr);
		            strcat(str,"=");
		            strcat(str,$1->addr);
		            strcat(str,op);
		            strcat(str,$3->addr);
		            printf("%s\n",str); return "int";
		            }
                    }
                    else{
		            strcpy($$->addr,gen_var());
		            strcpy(str,$$->addr);
		            strcat(str,"=");
		            if($1->flag){
		            	strcat(str,"(");
		            	strcat(str,$1->etype);
		            	strcat(str,")");
		            }
		            strcat(str,$1->addr);
		            strcat(str,op);
		            if($3->flag){
		            strcat(str,"(");
		            	strcat(str,$3->etype);
		            	strcat(str,")");
		            }
		             strcat(str,$3->addr);
		             printf("%s\n",str);
		             if($1->flag){return $1->etype;}
		             return $3->etype;
                    }

}


int main(int argc , char* argv[]){

    if(argc>1){
        FILE *fp = fopen(argv[1],"r");

        if(fp)yyin = fp;
    }

    yyparse();
    return 0;
}
