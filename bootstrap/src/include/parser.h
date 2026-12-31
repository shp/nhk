#ifndef PARSER_H_
#define PARSER_H_

#include "shared.h"

typedef struct {
    TokenArray *tokens;
    AST ast;
} Parser;

Parser parser_init(TokenArray *tokens);

#endif
