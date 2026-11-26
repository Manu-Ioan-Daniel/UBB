%option noyywrap nounput noinput yylineno never-interactive

%{
#include <iostream>
#include <string>

void adaugaAtom(const std::string& valoare, int cod);
void adaugaAtomFix(const std::string& valoare);
bool eroareLexicala = false;

void raporteazaEroare(const char* valoare, int linie) {
    std::cerr << "eroare lexicala, linia " << linie << ": " << valoare << '\n';
    eroareLexicala = true;
}
%}

CIFRE           [0-9]('?[0-9])*
EXP_REAL        ([eE][+-]?{CIFRE})
SUF_REAL        [fFlL]

U_SUFFIX        [uU]
L_SUFFIX        ([lL]|ll|LL|[zZ])
INT_SUFFIX      ({U_SUFFIX}{L_SUFFIX}?|{L_SUFFIX}{U_SUFFIX}?)

DEC_INT         [1-9]('?[0-9])*
OCT_INT         0('?[0-7])*
HEX_INT         0[xX][0-9a-fA-F]('?[0-9a-fA-F])*
BIN_INT         0[bB][01]('?[01])*
INT_LITERAL     ({DEC_INT}|{OCT_INT}|{HEX_INT}|{BIN_INT}){INT_SUFFIX}?

REAL_CLASIC     {CIFRE}\.{CIFRE}{EXP_REAL}?
REAL_FARA_ZEC   {CIFRE}\.{EXP_REAL}?
REAL_FARA_INT   \.{CIFRE}{EXP_REAL}?
REAL_DOAR_EXP   {CIFRE}{EXP_REAL}
REAL_LITERAL    ({REAL_CLASIC}|{REAL_FARA_ZEC}|{REAL_FARA_INT}|{REAL_DOAR_EXP}){SUF_REAL}?

ID              [a-zA-Z_][a-zA-Z0-9_]*
SIR             \"[^\"\n]*\"

%%

[ \t\n]+                      { }
"struct"|"int"|"double"|"main"|"return"|"if"|"else"|"while"|"repeta"|"panacand"|"sfrepeta" { adaugaAtomFix(yytext); }
"std::cout"|"std::cin"|"std::endl"|"#include"|"<iostream>" { adaugaAtomFix(yytext); }
"=="|"!="|"<="|">="|"<<"|">>"    { adaugaAtomFix(yytext); }
[-=+*/<>;.(){}]                  { adaugaAtomFix(yytext); }

{REAL_LITERAL}                  { adaugaAtom(yytext, 1); }
{INT_LITERAL}                   { adaugaAtom(yytext, 1); }
{SIR}                           { adaugaAtom(yytext, 1); }

0[bB][0-9a-zA-Z_']*              { raporteazaEroare(yytext, yylineno); }
0[xX][0-9a-zA-Z_']*              { raporteazaEroare(yytext, yylineno); }
{REAL_LITERAL}[a-zA-Z0-9_'.]+    { raporteazaEroare(yytext, yylineno); }
[0-9][0-9a-zA-Z_']*              { raporteazaEroare(yytext, yylineno); }

{ID}                            { adaugaAtom(yytext, 0); }
\"[^\"\n]*                     { raporteazaEroare(yytext, yylineno); }
.                               { raporteazaEroare(yytext, yylineno); }

%%

#include "TabelaSimboluri.h"
#include <algorithm>
#include <cstdio>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

using namespace std;

extern FILE* yyin;
extern bool eroareLexicala;
int yylex();

struct Atom {
    int cod;
    string valoare;
};

const vector<string> atomiFicsi = {
    "struct", "int", "double", "return", "if", "else", "while",
    "std::cout", "std::cin", "std::endl", "#include", "<iostream>",
    "==", "!=", "<=", ">=", "<<", ">>", "=", "+", "-", "*", "/", "<", ">",
    ";", ".", "(", ")", "{", "}", "main",
    "repeta", "panacand", "sfrepeta"
};

vector<Atom> atomi;
TabelaSimboluri ts;

void adaugaAtom(const string& valoare, int cod) {
    atomi.push_back({cod, valoare});
    if (cod <= 1) {
        ts.insert(valoare);
    }
}

void adaugaAtomFix(const string& valoare) {
    auto it = find(atomiFicsi.begin(), atomiFicsi.end(), valoare);
    int cod = static_cast<int>(it - atomiFicsi.begin()) + 2;
    adaugaAtom(valoare, cod);
}

int main(int argc, char* argv[]) {
    const char* fisier = argc > 1 ? argv[1] : "../Lab 1/coduri sursa/sursa_1.cpp";
    yyin = fopen(fisier, "r");
    if (!yyin) {
        cerr << "fisier inaccesibil: " << fisier << '\n';
        return 1;
    }

    yylex();
    fclose(yyin);

    ofstream fisierTS("TS.txt");
    ofstream fisierFIP("FIP.txt");
    if (!fisierTS || !fisierFIP) {
        cerr << "eroare la deschiderea FIP sau TS pentru scriere\n";
        return 1;
    }

    ts.save(fisierTS);
    for (const Atom& atom : atomi) {
        int pozitie = atom.cod <= 1 ? ts.position(atom.valoare) : -1;
        fisierFIP << atom.cod << ' ' << pozitie << '\n';
    }

    fisierTS.close();
    fisierFIP.close();
    if (!fisierTS || !fisierFIP) {
        cerr << "eroare la salvarea FIP sau TS\n";
        return 1;
    }

    cout << "fip si ts salvate\n";
    return eroareLexicala ? 1 : 0;
}