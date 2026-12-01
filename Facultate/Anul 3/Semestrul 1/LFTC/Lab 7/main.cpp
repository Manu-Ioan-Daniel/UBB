#include <cstdio>
#include <iostream>
#include "parser.h"

extern FILE* yyin;
extern int yylineno;
extern char* yytext;
extern int yyleng;

int eroriLexicale = 0;
int eroriSintactice = 0;

void yyerror(const char*) {

    extern int yychar;
    if (yychar == INVALID) {
        return;
    }

    std::cerr << "eroare sintactica, linia " << yylineno;
    if (yyleng > 0) {
        std::cerr << ": " << yytext;
    } else {
        std::cerr << ": sfarsit de fisier";
    }
    std::cerr << '\n';
    eroriSintactice++;
}

int main(int argc, char* argv[]) {
    if (argc != 2) {
        std::cerr << "utilizare: " << argv[0] << " fisier_sursa\n";
        return 1;
    }

    yyin = std::fopen(argv[1], "r");
    if (!yyin) {
        std::cerr << "fisier inaccesibil: " << argv[1] << '\n';
        return 1;
    }

    int rezultat = yyparse();
    std::fclose(yyin);

    if (rezultat == 0 && eroriLexicale == 0 && eroriSintactice == 0) {
        std::cout << "program corect sintactic\n";
        return 0;
    }

    return 1;
}
