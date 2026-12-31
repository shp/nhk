#include "include/shared.h"
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void error(const char *fmt, ...) {
    va_list v = {0};
    va_start(v, fmt);
    vfprintf(stderr, fmt, v);
    va_end(v);
    exit(1);
}

char *combine_token_str(char *tname, i64 tname_len, char *val, i64 val_len) {
    if (tname_len == -1)
        tname_len = strlen(tname);
    if (val_len == -1)
        val_len = strlen(val);
    char *buff = (char *)calloc(tname_len + val_len + 3, 1);
    buff[tname_len] = '(';
    buff[tname_len + val_len + 1] = ')';
    memcpy(buff, tname, tname_len);
    memcpy(buff + tname_len + 1, val, val_len);

    return buff;
}

static char *token_operators[6] = {
    [TC_UNKNOWN] = "UNK", [TC_OPERATOR] = "OP", [TC_SEPERATOR] = "SEP",
    [TC_LITERAL] = "LIT", [TC_KEYWORD] = "KEY", [TC_IDENTIFIER] = "ID"};

char *get_token(Token *token) {
    switch (token->name) {
    case TOKEN_UNKNOWN:
        return "UNKNOWN";
    case IDENTIFIER:
        return combine_token_str(token_operators[token->tc], -1,
                                 token->str.data, token->str.len);
    case PLUS:
        return combine_token_str(token_operators[token->tc], -1, "+", -1);
    case PLUSASSIGN:
        return combine_token_str(token_operators[token->tc], -1, "+=", -1);
    case INCREMENT:
        return combine_token_str(token_operators[token->tc], -1, "++", -1);
    case MINUS:
        return combine_token_str(token_operators[token->tc], -1, "-", -1);
    case MINUSASSIGN:
        return combine_token_str(token_operators[token->tc], -1, "-=", -1);
    case DECREMENT:
        return combine_token_str(token_operators[token->tc], -1, "--", -1);
    case STAR:
        return combine_token_str(token_operators[token->tc], -1, "*", -1);
    case MULTIPLYASSIGN:
        return combine_token_str(token_operators[token->tc], -1, "*=", -1);
    case DIVIDE:
        return combine_token_str(token_operators[token->tc], -1, "/", -1);
    case DIVIDEASSIGN:
        return combine_token_str(token_operators[token->tc], -1, "/=", -1);
    case MODULO:
        return combine_token_str(token_operators[token->tc], -1, "%", -1);
    case MODULOASSIGN:
        return combine_token_str(token_operators[token->tc], -1, "%=", -1);
    case AMPERSAND:
        return combine_token_str(token_operators[token->tc], -1, "&", -1);
    case BITWISE_ANDASSIGN:
        return combine_token_str(token_operators[token->tc], -1, "&=", -1);
    case BITWISE_NOT:
        return combine_token_str(token_operators[token->tc], -1, "~", -1);
    case BITWISE_NOTASSIGN:
        return combine_token_str(token_operators[token->tc], -1, "~=", -1);
    case BITWISE_OR:
        return combine_token_str(token_operators[token->tc], -1, "|", -1);
    case BITWISE_ORASSIGN:
        return combine_token_str(token_operators[token->tc], -1, "|=", -1);
    case BITWISE_XOR:
        return combine_token_str(token_operators[token->tc], -1, "^", -1);
    case BITWISE_XORASSIGN:
        return combine_token_str(token_operators[token->tc], -1, "^=", -1);
    case EXPONENT:
        return combine_token_str(token_operators[token->tc], -1, "**", -1);
    case EXPONENTASSIGN:
        return combine_token_str(token_operators[token->tc], -1, "**=", -1);
    case NOT:
        return combine_token_str(token_operators[token->tc], -1, "!", -1);
    case NOT_EQUAL:
        return combine_token_str(token_operators[token->tc], -1, "!=", -1);

    case AND:
        return combine_token_str(token_operators[token->tc], -1, "&&", -1);
    case OR:
        return combine_token_str(token_operators[token->tc], -1, "||", -1);
    case ASSIGN:
        return combine_token_str(token_operators[token->tc], -1, "=", -1);
    case EQUALS:
        return combine_token_str(token_operators[token->tc], -1, "==", -1);
    case GREATER_THAN:
        return combine_token_str(token_operators[token->tc], -1, ">", -1);
    case BITWISE_RIGHTSHIFT:
        return combine_token_str(token_operators[token->tc], -1, ">>", -1);
    case BITWISE_RIGHTSHIFTASSIGN:
        return combine_token_str(token_operators[token->tc], -1, ">>=", -1);
    case GREATER_THAN_EQUAL:
        return combine_token_str(token_operators[token->tc], -1, ">=", -1);
    case LESS_THAN:
        return combine_token_str(token_operators[token->tc], -1, "<", -1);
    case BITWISE_LEFTSHIFT:
        return combine_token_str(token_operators[token->tc], -1, "<<", -1);
    case BITWISE_LEFTSHIFTASSIGN:
        return combine_token_str(token_operators[token->tc], -1, "<<=", -1);
    case LESS_THAN_EQUAL:
        return combine_token_str(token_operators[token->tc], -1, "<=", -1);
    case LEFT_PAREN:
        return combine_token_str(token_operators[token->tc], -1, "(", -1);
    case RIGHT_PAREN:
        return combine_token_str(token_operators[token->tc], -1, ")", -1);
    case LEFT_BRACE:
        return combine_token_str(token_operators[token->tc], -1, "{", -1);
    case RIGHT_BRACE:
        return combine_token_str(token_operators[token->tc], -1, "}", -1);
    case LEFT_BRACKET:
        return combine_token_str(token_operators[token->tc], -1, "[", -1);
    case RIGHT_BRACKET:
        return combine_token_str(token_operators[token->tc], -1, "]", -1);
    case SEMICOLON:
        return combine_token_str(token_operators[token->tc], -1, ";", -1);
    case COMMA:
        return combine_token_str(token_operators[token->tc], -1, ",", -1);
    case PERIOD:
        return combine_token_str(token_operators[token->tc], -1, ".", -1);
    case COLON:
        return combine_token_str(token_operators[token->tc], -1, ":", -1);
    case STRING:
        return combine_token_str(token_operators[token->tc], -1,
                                 token->str.data, token->str.len);
    case NUMBER:
        char buff[64];
        sprintf(buff, "%llu", token->num);
        return combine_token_str(token_operators[token->tc], -1, buff, -1);
    case FLOAT:
        char fbuff[64];
        sprintf(fbuff, "%.4f", token->fnum);
        return combine_token_str(token_operators[token->tc], -1, fbuff, -1);
    case WHILE:
        return combine_token_str(token_operators[token->tc], -1, "while", -1);
    case FOR:
        return combine_token_str(token_operators[token->tc], -1, "for", -1);
    case CONTINUE:
        return combine_token_str(token_operators[token->tc], -1, "continue",
                                 -1);
    case BREAK:
        return combine_token_str(token_operators[token->tc], -1, "break", -1);
    case ELSE:
        return combine_token_str(token_operators[token->tc], -1, "else", -1);
    case RETURN:
        return combine_token_str(token_operators[token->tc], -1, "return", -1);
    case SWITCH:
        return combine_token_str(token_operators[token->tc], -1, "switch", -1);
    case CASE:
        return combine_token_str(token_operators[token->tc], -1, "case", -1);
    case DEFAULT:
        return combine_token_str(token_operators[token->tc], -1, "default", -1);
    case SELF:
        return combine_token_str(token_operators[token->tc], -1, "self", -1);
    case ENUM:
        return combine_token_str(token_operators[token->tc], -1, "enum", -1);
    case IMPORT:
        return combine_token_str(token_operators[token->tc], -1, "import", -1);
    }
}

void print_token_array(TokenArray *tokens) {
    u32 last_line = 1;
    for (u32 i = 0; i < tokens->len; i++) {
        Token t = tokens->data[i];
        if (t.line != last_line) {
            last_line = t.line;
            printf("\n");
        }
        printf("%s ", get_token(&t));
    }
}
