/* A Bison parser, made by GNU Bison 2.3.  */

/* Skeleton interface for Bison's Yacc-like parsers in C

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
/* Line 1529 of yacc.c.  */
#line 101 "y.tab.h"
	YYSTYPE;
# define yystype YYSTYPE /* obsolescent; will be withdrawn */
# define YYSTYPE_IS_DECLARED 1
# define YYSTYPE_IS_TRIVIAL 1
#endif

extern YYSTYPE yylval;

