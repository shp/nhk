#ifndef LEXER_H_
#define LEXER_H_

#include "shared.h"

typedef struct {
    const char *src;
    const u32 len;
    u32 line;
    u32 col;
    u32 ptr;
} Lexer;

char lex_peek(Lexer *lex, u32 amt);
void lex_skip_whitespace(Lexer *lex);
void lex_skip_comments(Lexer *lex);
void lex_advance(Lexer *lex, u32 amt);
Token lex_next_token(Lexer *lex);

TokenArray lex_start(Lexer *lex);

Lexer lex_from_src(const char *src);
Lexer lex_from_file(const char *dir);

#endif
