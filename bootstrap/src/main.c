#include "include/lexer.h"
#include <stdio.h>

int main(int argc, char **argv) {
    if (argc < 2)
        error("nhk: must provide a file dir");

    Lexer lex = lex_from_file(argv[1]);

    printf("Starting lexical analysis\n");
    TokenArray t = lex_start(&lex);
    printf("Finished lexical analysis\n");
    print_token_array(&t);
    return 0;
}
