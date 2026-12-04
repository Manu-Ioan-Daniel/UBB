%option noyywrap nounput noinput yylineno never-interactive

%{
#include "parser.h"

extern int eroriLexicale;

void raporteazaEroareLexicala() {
    eroriLexicale++;
}
%}

%%

[0-9]+          { return OPERAND; }
"+"             { return '+'; }
"("             { return '('; }
")"             { return ')'; }
[ \t\r\n]+      { }
.               { raporteazaEroareLexicala(); return INVALID; }
<<EOF>>         { return 0; }

%%

YY_BUFFER_STATE seteazaBufferString(const char* str) {
    return yy_scan_string(str);
}

void stergeBufferString(YY_BUFFER_STATE buffer) {
    yy_delete_buffer(buffer);
}
