%{
int yylex();
void yyerror(const char*);
%}

%token INCLUDE IOSTREAM STRUCT INT DOUBLE MAIN RETURN IF ELSE WHILE
%token COUT CIN ENDL INSERARE EXTRAGERE EGAL DIFERIT CEL_MULT CEL_PUTIN
%token ID ZERO CONSTANTA SIR INVALID

%start program

%%

program
    : INCLUDE IOSTREAM declaratii_struct functie_main
    ;

declaratii_struct
    : %empty
    | declaratii_struct STRUCT ID '{' campuri '}' ';'
    ;

campuri
    : declaratie ';'
    | campuri declaratie ';'
    ;

declaratie
    : tip ID
    ;

tip
    : INT
    | DOUBLE
    | ID
    ;

functie_main
    : INT MAIN '(' ')' '{' instructiuni RETURN ZERO ';' '}'
    ;

bloc
    : '{' instructiuni '}'
    ;

instructiuni
    : instructiune
    | instructiuni instructiune
    ;

instructiune
    : declaratie ';'
    | declaratie '=' expresie ';'
    | variabila '=' expresie ';'
    | CIN intrari ';'
    | COUT iesiri ';'
    | IF '(' conditie ')' bloc ELSE bloc
    | WHILE '(' conditie ')' bloc
    | error ';'
    ;

intrari
    : EXTRAGERE variabila
    | intrari EXTRAGERE variabila
    ;

iesiri
    : INSERARE element_iesire
    | iesiri INSERARE element_iesire
    ;

element_iesire
    : expresie
    | SIR
    | ENDL
    ;

conditie
    : expresie relatie expresie
    ;

relatie
    : EGAL
    | DIFERIT
    | '<'
    | '>'
    | CEL_MULT
    | CEL_PUTIN
    ;

expresie
    : termen
    | expresie '+' termen
    | expresie '-' termen
    ;

termen
    : factor
    | termen '*' factor
    | termen '/' factor
    ;

factor
    : variabila
    | CONSTANTA
    | ZERO
    | '(' expresie ')'
    ;

variabila
    : ID
    | ID '.' ID
    ;

%%
