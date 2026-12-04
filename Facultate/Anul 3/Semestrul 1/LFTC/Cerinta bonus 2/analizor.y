%{
int yylex();
void yyerror(const char*);
%}

%token OPERAND
%token INVALID

%%


expresie
    : expresie '+' termen
    | termen
    ;

termen
    : '(' expresie ')'
    | OPERAND
    ;

%%
