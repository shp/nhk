#define _CRT_SECURE_NO_WARNINGS

#include "include/lexer.h"

#include "include/array.h"
#include <assert.h>
#include <ctype.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static const u8 nums[256] = {['0'] = 1, ['1'] = 2, ['2'] = 3, ['3'] = 4,
                             ['4'] = 5, ['5'] = 6, ['6'] = 7, ['7'] = 8,
                             ['8'] = 9, ['9'] = 10};

static const u8 hex_code[256] = {
    ['0'] = 0,  ['1'] = 1,  ['2'] = 2,  ['3'] = 3,  ['4'] = 4,  ['5'] = 5,
    ['6'] = 6,  ['7'] = 7,  ['8'] = 8,  ['9'] = 9,  ['a'] = 10, ['A'] = 10,
    ['b'] = 11, ['B'] = 11, ['c'] = 12, ['C'] = 12, ['d'] = 13, ['D'] = 13,
    ['e'] = 14, ['E'] = 14, ['f'] = 15, ['F'] = 15};

#define LONGEST_KEYWORD 10
#define KEYWORD_AMOUNT 10
static const u8 keyword_lengths[LONGEST_KEYWORD][KEYWORD_AMOUNT] = {
    {},
    {},
    {FOR},
    {CASE, ELSE, SELF, ENUM},
    {WHILE, BREAK},
    {SWITCH, RETURN, IMPORT},
    {DEFAULT},
    {CONTINUE},
    {},
    {}};

static const char *keywords[256] = {
    [WHILE] = "while",   [FOR] = "for",   [CONTINUE] = "continue",
    [BREAK] = "break",   [ELSE] = "else", [RETURN] = "return",
    [SWITCH] = "switch", [CASE] = "case", [DEFAULT] = "default",
    [SELF] = "self",     [ENUM] = "enum", [IMPORT] = "import",
};

static b8 lex_identifier_allowed(char c) { return isalnum(c) || c == '_'; }

char lex_peek(Lexer *lex, u32 amt) { return lex->src[lex->ptr + amt]; }

void lex_advance(Lexer *lex, u32 amt) {
    for (u32 i = 0; i < amt && lex->ptr < lex->len; i++) {
        lex->col++;
        if (lex->src[lex->ptr] == '\n') {
            lex->line++;
            lex->col = 1;
        }
        lex->ptr++;
    }
}

void lex_skip_whitespace(Lexer *lex) {
    while (lex->ptr < lex->len && isspace(lex_peek(lex, 0)))
        lex_advance(lex, 1);
}

b8 lex_skip_comments(Lexer *lex) {
    if (lex->ptr < lex->len && lex_peek(lex, 0) == '/') {
        switch (lex_peek(lex, 1)) {
        case '/':
            while (lex->ptr < lex->len && lex_peek(lex, 0) != '\n')
                lex_advance(lex, 1);
            return 1;
        case '*':
            lex_advance(lex, 1);
            while (lex->ptr < lex->len &&
                   !(lex_peek(lex, 0) == '*' && lex_peek(lex, 1) == '/')) {
                lex_advance(lex, 1);
            }
            lex_advance(lex, 2);
            return 1;
        }
    }
    return 0;
}

Token lex_next_token(Lexer *lex) {
    do {
        lex_skip_whitespace(lex);
    } while (lex_skip_comments(lex));

    Token token = {.line = lex->line, .col = lex->col};
    if (lex->ptr >= lex->len) {
        token.name = EOF;
        return token;
    }

#define TOKEN(token_name, token_class)                                         \
    token.name = (token_name);                                                 \
    token.tc = (token_class);                                                  \
    lex_advance(lex, 1);                                                       \
    return token

    switch (lex_peek(lex, 0)) {
    case '+':
        switch (lex_peek(lex, 1)) {
        case '+':
            lex_advance(lex, 1);
            TOKEN(INCREMENT, TC_OPERATOR);
        case '=':
            lex_advance(lex, 1);
            TOKEN(PLUSASSIGN, TC_OPERATOR);
        default:
            TOKEN(PLUS, TC_OPERATOR);
        }
    case '-':
        switch (lex_peek(lex, 1)) {
        case '-':
            lex_advance(lex, 1);
            TOKEN(DECREMENT, TC_OPERATOR);
        case '=':
            lex_advance(lex, 1);
            TOKEN(MINUSASSIGN, TC_OPERATOR);
        default:
            TOKEN(MINUS, TC_OPERATOR);
        }
    case '*':
        switch (lex_peek(lex, 1)) {
        case '=':
            lex_advance(lex, 1);
            TOKEN(MULTIPLYASSIGN, TC_OPERATOR);
        default:
            TOKEN(STAR, TC_OPERATOR);
        }
    case '/':
        switch (lex_peek(lex, 1)) {
        case '=':
            lex_advance(lex, 1);
            TOKEN(DIVIDEASSIGN, TC_OPERATOR);
        default:
            TOKEN(DIVIDE, TC_OPERATOR);
        }
    case '%':
        switch (lex_peek(lex, 1)) {
        case '=':
            lex_advance(lex, 1);
            TOKEN(MODULOASSIGN, TC_OPERATOR);
        default:
            TOKEN(MODULO, TC_OPERATOR);
        }
    case '&':
        switch (lex_peek(lex, 1)) {
        case '&':
            lex_advance(lex, 1);
            TOKEN(AND, TC_OPERATOR);
        case '=':
            lex_advance(lex, 1);
            TOKEN(BITWISE_ANDASSIGN, TC_OPERATOR);
        default:
            TOKEN(AMPERSAND, TC_OPERATOR);
        }
    case '~':
        switch (lex_peek(lex, 1)) {
        case '=':
            lex_advance(lex, 1);
            TOKEN(BITWISE_NOTASSIGN, TC_OPERATOR);
        default:
            TOKEN(BITWISE_NOT, TC_OPERATOR);
        }
    case '^':
        switch (lex_peek(lex, 1)) {
        case '^':
            lex_advance(lex, 1);
            switch (lex_peek(lex, 1)) {
            case '=':
                lex_advance(lex, 1);
                TOKEN(EXPONENTASSIGN, TC_OPERATOR);
            default:
                TOKEN(EXPONENT, TC_OPERATOR);
            }

            TOKEN(EXPONENT, TC_OPERATOR);
        case '=':
            lex_advance(lex, 1);
            TOKEN(BITWISE_XORASSIGN, TC_OPERATOR);
        default:
            TOKEN(BITWISE_XOR, TC_OPERATOR);
        }
    case '>':
        switch (lex_peek(lex, 1)) {
        case '>':
            lex_advance(lex, 1);
            switch (lex_peek(lex, 1)) {
            case '=':
                TOKEN(BITWISE_RIGHTSHIFTASSIGN, TC_OPERATOR);
            default:
                TOKEN(BITWISE_RIGHTSHIFT, TC_OPERATOR);
            }
        case '=':
            TOKEN(GREATER_THAN_EQUAL, TC_OPERATOR);
        default:
            TOKEN(GREATER_THAN, TC_OPERATOR);
        }
    case '<':
        switch (lex_peek(lex, 1)) {
        case '<':
            lex_advance(lex, 1);
            switch (lex_peek(lex, 1)) {
            case '=':
                TOKEN(BITWISE_LEFTSHIFTASSIGN, TC_OPERATOR);
            default:
                TOKEN(BITWISE_LEFTSHIFT, TC_OPERATOR);
            }
        case '=':
            TOKEN(LESS_THAN_EQUAL, TC_OPERATOR);
        default:
            TOKEN(LESS_THAN, TC_OPERATOR);
        }
    case '!':
        switch (lex_peek(lex, 1)) {
        case '=':
            lex_advance(lex, 1);
            TOKEN(NOT_EQUAL, TC_OPERATOR);
        default:
            TOKEN(NOT, TC_OPERATOR);
        }

    case '|':
        switch (lex_peek(lex, 1)) {
        case '|':
            lex_advance(lex, 1);
            TOKEN(OR, TC_OPERATOR);
        case '=':
            lex_advance(lex, 1);
            TOKEN(BITWISE_ORASSIGN, TC_OPERATOR);
        default:
            TOKEN(BITWISE_OR, TC_OPERATOR);
        }
    case '=':
        switch (lex_peek(lex, 1)) {
        case '=':
            lex_advance(lex, 1);
            TOKEN(EQUALS, TC_OPERATOR);
        default:
            TOKEN(ASSIGN, TC_OPERATOR);
        }
    case '(':
        TOKEN(LEFT_PAREN, TC_SEPERATOR);
    case ')':
        TOKEN(RIGHT_PAREN, TC_SEPERATOR);
    case '{':
        TOKEN(LEFT_BRACE, TC_SEPERATOR);
    case '}':
        TOKEN(RIGHT_BRACE, TC_SEPERATOR);
    case '[':
        TOKEN(LEFT_BRACKET, TC_SEPERATOR);
    case ']':
        TOKEN(RIGHT_BRACKET, TC_SEPERATOR);
    case ';':
        TOKEN(SEMICOLON, TC_SEPERATOR);
    case ',':
        TOKEN(COMMA, TC_SEPERATOR);
    case '.':
        TOKEN(PERIOD, TC_SEPERATOR);
    case ':':
        TOKEN(COLON, TC_SEPERATOR);

    case '"':
    case '\'':
    case '`':
        const char string_term = lex_peek(lex, 0);
        u32 len = 0;
        u32 offset = 0;
        lex_advance(lex, 1);
        for (u32 i = 0; i < lex->len - lex->ptr; i++) {
            char c = lex_peek(lex, i);

            if (c == string_term) {
                len = i;
                break;
            } else if (c == '\\') {
                offset++;
                i++;
            }
        }
        u32 new_len = len - offset;
        char *data = (char *)calloc(new_len, 1);
        offset = 0;
        for (u32 i = 0; i < len; i++) {
            char c = lex_peek(lex, i);
            if (c == '\\') {
                offset++;
                i++;
                switch (lex_peek(lex, i)) {
                case 'r':
                    c = '\r';
                    break;
                case 'n':
                    c = '\n';
                    break;
                case 'f':
                    c = '\f';
                    break;
                case 't':
                    c = '\t';
                    break;
                case 'v':
                    c = '\v';
                case '\\':
                    c = '\\';
                    break;
                case '\'':
                    c = '\'';
                    break;
                case '\"':
                    c = '\"';
                    break;
                case 'a':
                    c = '\a';
                    break;
                case 'b':
                    c = '\b';
                    break;
                default:
                    error("nhk.lexer:%d:%d invalid escape character provided "
                          "in string",
                          token.line, token.col);
                }
            }
            data[i - offset] = c;
        }
        token.name = STRING;
        token.tc = TC_LITERAL;
        token.str.len = len;
        token.str.data = data;
        lex_advance(lex, len + 1);
        return token;
    default:
        u64 num = nums[(u8)lex_peek(lex, 0)];
        // numbers + floats
        if (num) {
            token.tc = TC_LITERAL;
            num -= 1;
            b8 was_underscore = 0;
            u64 after_decimal = 0;
            u64 exponent = 0;

            u32 decimal_start = 0;
            u32 exponent_start = 0;
            lex_advance(lex, 1);
            if (num == 0 && !nums[(u8)lex_peek(lex, 0)]) {

                switch (lex_peek(lex, 0)) {
                case 'b':
                    lex_advance(lex, 1);

                    b8 should_break = 0;
                    while (lex->ptr < lex->len) {
                        u64 new = num;
                        switch (lex_peek(lex, 0)) {
                        case '0':
                            was_underscore = 0;
                            new <<= 1;
                            break;
                        case '1':
                            was_underscore = 0;
                            new = (new << 1) + 1;
                            break;
                        case '_':
                            if (was_underscore)
                                error("nhk.lexer:%d:%d invalid number (can't "
                                      "have 2 underscores back to back)\n",
                                      token.line, token.col);
                            was_underscore = 1;
                            break;
                        default:
                            should_break = 1;
                            break;
                        }
                        if (should_break)
                            break;
                        if (new < num)
                            num = BIG_UNSIGNED;
                        else
                            num = new;
                        lex_advance(lex, 1);
                    }
                    if (was_underscore)
                        error("nhk.lexer:%d:%d invalid number (can't end with "
                              "an underscore)\n",
                              token.line, token.col);
                    token.name = NUMBER;
                    token.num = num;
                    return token;
                case 'x':
                    lex_advance(lex, 1);

                    while (lex->ptr < lex->len) {
                        char c = lex_peek(lex, 0);
                        if (c == '_') {
                            if (was_underscore)
                                error("nhk.lexer:%d:%d invalid number (can't "
                                      "have 2 underscores back to back)\n",
                                      token.line, token.col);
                            was_underscore = 1;
                            lex_advance(lex, 1);
                            continue;
                        }
                        was_underscore = 0;
                        int n = hex_code[(u8)c];

                        if (n == 0 && c != '0')
                            break;

                        u64 new = (num * 16) + n;

                        if (new < num)
                            num = BIG_UNSIGNED;
                        else
                            num = new;

                        lex_advance(lex, 1);
                    }
                    if (was_underscore)
                        error("nhk.lexer:%d:%d invalid number (can't end with "
                              "an underscore)\n",
                              token.line, token.col);
                    token.name = NUMBER;
                    token.num = num;
                    return token;
                case 'e':
                case '_':
                case '.':
                    break;
                default:
                    break;
                }
            }

            b8 should_break = 0;
            while (lex->ptr < lex->len) {
                u64 new = num;
                u64 newafter_decimal = after_decimal;
                u64 newexponent = exponent;
                switch (lex_peek(lex, 0)) {
                case 'e':
                    if (exponent_start)
                        error("nhk.lexer:%d:%d invalid number\n", token.line,
                              token.col);
                    exponent_start = lex->ptr;
                    break;
                case '.':
                    if (decimal_start || exponent_start)
                        error("nhk.lexer:%d:%d invalid number\n", token.line,
                              token.col);
                    decimal_start = lex->ptr;
                    break;
                case '_':
                    if (was_underscore)
                        error("nhk.lexer:%d:%d invalid number (can't have 2 "
                              "underscores back to back)\n",
                              token.line, token.col);
                    token.name = NUMBER;
                    was_underscore = 1;
                    break;
                default:
                    was_underscore = 0;
                    u8 n = nums[(u8)lex_peek(lex, 0)];
                    if (!n) {
                        should_break = 1;
                        break;
                    }
                    n -= 1;
                    if (exponent_start) {
                        newexponent = (newexponent * 10) + n;
                    } else if (decimal_start)
                        newafter_decimal = (newafter_decimal * 10) + n;
                    else
                        new = (new * 10) + n;
                    break;
                }
                if (should_break)
                    break;
                if (!decimal_start && !exponent_start) {
                    if (new < num)
                        num = BIG_UNSIGNED;
                    else
                        num = new;
                } else if (decimal_start && !exponent_start) {

                    if (newafter_decimal < after_decimal)
                        after_decimal = BIG_UNSIGNED;
                    else
                        after_decimal = newafter_decimal;

                } else {
                    if (newexponent < exponent)
                        exponent = BIG_UNSIGNED;
                    else
                        exponent = newexponent;
                }

                lex_advance(lex, 1);
            }
            if (was_underscore)
                error("nhk.lexer:%d:%d invalid number (can't end with an "
                      "underscore)\n",
                      token.line, token.col);
            token.name = NUMBER;
            if (decimal_start) {
                token.name = FLOAT;

                token.fnum =
                    (num +
                     (after_decimal /
                      pow(10, (exponent_start ? exponent_start - decimal_start
                                              : lex->ptr - decimal_start) -
                                  1))) *

                    pow(10, exponent);
                return token;
            } else {
                token.name = NUMBER;
                token.num = num * pow(10, exponent);
                return token;
            }
        }
        // keywords + identifiers
        u32 kwlen = 0;

        for (u32 i = 0; i < lex->len - lex->ptr; i++) {
            char c = lex_peek(lex, i);
            if (!lex_identifier_allowed(c)) {
                kwlen = i;
                break;
            }
        }
        if (kwlen < LONGEST_KEYWORD) {
            for (int i = 0; i < KEYWORD_AMOUNT; i++) {
                int kw = keyword_lengths[kwlen - 1][i];
                if (!kw)
                    break;
                if (!memcmp(lex->src + lex->ptr, keywords[kw], kwlen)) {
                    token.tc = TC_KEYWORD;
                    token.name = kw;
                    lex_advance(lex, kwlen);
                    return token;
                }
            }
        }
        char *buff = (char *)calloc(kwlen, 1);
        memcpy(buff, lex->src + lex->ptr, kwlen);
        token.str.len = kwlen;
        token.str.data = buff;
        token.name = IDENTIFIER;
        token.tc = TC_IDENTIFIER;
        lex_advance(lex, kwlen);
        return token;
    }
}

TokenArray lex_start(Lexer *lex) {
    TokenArray tokens = {0};
    array_init(&tokens, 1024);

    while (lex->ptr < lex->len) {
        Token token = lex_next_token(lex);
        if (token.name == EOF)
            break;
        array_push(&tokens, token);
    }

    return tokens;
}

Lexer lex_from_src(const char *src) {
    return (Lexer){.src = src, .len = strlen(src), .line = 1, .col = 1};
}

Lexer lex_from_file(const char *dir) {
    FILE *stream = fopen(dir, "rb");
    if (!stream) {
        printf("%s\n", dir);
        error("nhk.lexer: couldn't open file steam: %s\n", dir);
    }
    fseek(stream, 0L, SEEK_END);
    u32 stream_len = (u32)ftell(stream);
    fseek(stream, 0L, SEEK_SET);
    char *src = calloc(stream_len + 1, 1);
    fread(src, 1, stream_len, stream);
    fclose(stream);
    return (Lexer){.src = src, .len = stream_len, .line = 1, .col = 1};
}
