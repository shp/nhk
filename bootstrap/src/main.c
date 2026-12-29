#include "include/lexer.h"
#include <stdio.h>

int main(int argc, char **argv) {
    if (argc < 2)
        error("nhk: must provide a file dir");

    Lexer lex = lex_from_file(argv[1]);
    TokenArray t = lex_start(&lex);

    print_token_array(&t);
    return 0;
}
