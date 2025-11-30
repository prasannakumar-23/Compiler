%{
    #include <stdio.h>
    #include<stdlib.h>
    #include "y.tab.h"
%}

alpha [A-Za-z_]
digit [0-9]
relationalOp  \<=|\>=|\<|==|\>|\!=
True "true"|"TRUE"
False   "FALSE"|"false"
%%

"int" return INT;
"char" return CHAR;
"float" return FLOAT;
"if"    return IF;
"bool"  return BOOL;
"else"  return ELSE;
"while" return WHILE;
"break" return BREAK;
"continue" return CONTINUE;
{True}  {strcpy(yylval.addr,yytext);return BOOLTRUE;}
{False} {strcpy(yylval.addr,yytext);return BOOLFALSE;}
{relationalOp}  {strcpy(yylval.addr ,yytext);return RELOP;}
{digit}+                         { strcpy(yylval.addr ,yytext); return NUM; };
{digit}*\.{digit}+          { strcpy(yylval.addr ,yytext); return FNUM; };
"++"                             {strcpy(yylval.addr, yytext);  return INC;}
"--"                             {strcpy(yylval.addr, yytext);  return DEC;}
{alpha}({alpha}|{digit})*        {  strcpy(yylval.addr ,yytext); return ID; };
"||"                             { strcpy(yylval.addr,yytext);return OR;};
"&&"                              { strcpy(yylval.addr,yytext);return AND;};

[ \t\n] ;

"$" return 0;

. return yytext[0];

%%