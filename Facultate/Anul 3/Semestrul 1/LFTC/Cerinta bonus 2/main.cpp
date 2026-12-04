#include <iostream>
#include <string>
#include "parser.h"

typedef struct yy_buffer_state* YY_BUFFER_STATE;
extern YY_BUFFER_STATE seteazaBufferString(const char* str);
extern void stergeBufferString(YY_BUFFER_STATE buffer);

int eroriLexicale = 0;
int eroriSintactice = 0;

void yyerror(const char*) {
    eroriSintactice++;
}

int main() {
    std::string linie;
    while (std::getline(std::cin, linie)) {
        if (!linie.empty() && linie.back() == '\r') {
            linie.pop_back();
        }

        const int start = linie.find_first_not_of(" \t");
        if (start == std::string::npos) {
            continue;
        }
        const int end = linie.find_last_not_of(" \t");
        std::string trimmed = linie.substr(start, end - start + 1);
        if (trimmed == "0") {
            break;
        }

        eroriLexicale = 0;
        eroriSintactice = 0;

        YY_BUFFER_STATE buffer = seteazaBufferString(trimmed.c_str());
        int rezultat = yyparse();
        stergeBufferString(buffer);

        if (rezultat == 0 && eroriLexicale == 0 && eroriSintactice == 0) {
            std::cout << "corect\n";
        } else {
            std::cout << "incorect\n";
        }
    }
    return 0;
}
