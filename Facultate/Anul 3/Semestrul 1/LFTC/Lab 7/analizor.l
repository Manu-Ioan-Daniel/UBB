%option noyywrap nounput noinput yylineno never-interactive

%{
#include <iostream>
#include "parser.h"

extern int eroriLexicale;

void raporteazaEroareLexicala(const char* valoare, int linie) {
    std::cerr << "eroare lexicala, linia " << linie << ": " << valoare << '\n';
    eroriLexicale++;
}
%}

CIFRE         [0-9]('?[0-9])*
EXP_REAL      [eE][+-]?{CIFRE}
SUF_REAL      [fFlL]

U_SUFFIX      [uU]
L_SUFFIX      ([lL]|ll|LL|[zZ])
INT_SUFFIX    ({U_SUFFIX}{L_SUFFIX}?|{L_SUFFIX}{U_SUFFIX}?)
DEC_INT       [1-9]('?[0-9])*
OCT_INT       0('?[0-7])*
HEX_INT       0[xX][0-9a-fA-F]('?[0-9a-fA-F])*
BIN_INT       0[bB][01]('?[01])*
INT_LITERAL   ({DEC_INT}|{OCT_INT}|{HEX_INT}|{BIN_INT}){INT_SUFFIX}?
REAL_LITERAL  (({CIFRE}\.{CIFRE}?|\.{CIFRE}){EXP_REAL}?|{CIFRE}{EXP_REAL}){SUF_REAL}?

ID            [a-zA-Z_][a-zA-Z0-9_]*
SIR           \"[^\"\r\n]*\"

%%

[ \t\r\n]+                     { }
"#include"                     { return INCLUDE; }
"<iostream>"                   { return IOSTREAM; }
"struct"                       { return STRUCT; }
"int"                          { return INT; }
"double"                       { return DOUBLE; }
"main"                         { return MAIN; }
"return"                       { return RETURN; }
"if"                           { return IF; }
"else"                         { return ELSE; }
"while"                        { return WHILE; }
"std::cout"                    { return COUT; }
"std::cin"                     { return CIN; }
"std::endl"                    { return ENDL; }
"<<"                           { return INSERARE; }
">>"                           { return EXTRAGERE; }
"=="                           { return EGAL; }
"!="                           { return DIFERIT; }
"<="                           { return CEL_MULT; }
">="                           { return CEL_PUTIN; }
[-=+*/<>;.(){}]                 { return yytext[0]; }

"0"                            { return ZERO; }
{REAL_LITERAL}|{INT_LITERAL}   { return CONSTANTA; }
{SIR}                          { return SIR; }
{REAL_LITERAL}[a-zA-Z0-9_'.]+   { raporteazaEroareLexicala(yytext, yylineno); return INVALID; }
[0-9][a-zA-Z0-9_']*             { raporteazaEroareLexicala(yytext, yylineno); return INVALID; }
{ID}                           { return ID; }
\"[^\"\r\n]*                   { raporteazaEroareLexicala(yytext, yylineno); return INVALID; }
.                              { raporteazaEroareLexicala(yytext, yylineno); return INVALID; }
<<EOF>>                        { yyleng = 0; return 0; }

%%
