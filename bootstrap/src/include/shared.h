#ifndef SHARED_H_
#define SHARED_H_

#define _CRT_SECURE_NO_WARNINGS

#include <stdint.h>

typedef uint8_t b8;
typedef uint8_t u8;
typedef uint32_t u32;
typedef uint64_t u64;
typedef int64_t i64;
typedef double f64;

#define BIG_UNSIGNED 18446744073709551615ULL

typedef enum {
    TC_UNKNOWN = 0,
    TC_OPERATOR,
    TC_SEPERATOR,
    TC_LITERAL,
    TC_KEYWORD,
    TC_IDENTIFIER,
} TokenClass;

typedef enum {
    // idk (0-1)
    TOKEN_UNKNOWN = 0,
    IDENTIFIER,

    // Operators
    PLUS,           // + (check for increment)
    PLUSASSIGN,     // +=
    INCREMENT,      // ++
    MINUS,          // - (check for decrement)
    MINUSASSIGN,    // -=
    DECREMENT,      // --
    STAR,           // possible to be multiplication or a pointer dereference
    MULTIPLYASSIGN, // *=
    DIVIDE,         // /
    DIVIDEASSIGN,   // /=
    MODULO,         // %
    MODULOASSIGN,   // %=
    AMPERSAND,      // possible to be the address of something or a bitwise and
    BITWISE_ANDASSIGN,        // &=
    BITWISE_NOT,              // ~
    BITWISE_NOTASSIGN,        // ~=
    BITWISE_OR,               // | (check for or)
    BITWISE_ORASSIGN,         // |=
    BITWISE_XOR,              // ^ (check for exponent)
    BITWISE_XORASSIGN,        // ^=
    EXPONENT,                 // ^^
    EXPONENTASSIGN,           // ^^=
    NOT,                      // !
    NOT_EQUAL,                // !=
    AND,                      // &&
    OR,                       // ||
    ASSIGN,                   // =
    EQUALS,                   // ==
    GREATER_THAN,             // >
    BITWISE_RIGHTSHIFT,       // >>
    BITWISE_RIGHTSHIFTASSIGN, // >>=
    GREATER_THAN_EQUAL,       // >=
    LESS_THAN,                // <
    BITWISE_LEFTSHIFT,        // <<
    BITWISE_LEFTSHIFTASSIGN,  // <<=
    LESS_THAN_EQUAL,          // <=

    // Seperators
    LEFT_PAREN,
    RIGHT_PAREN,
    LEFT_BRACE,
    RIGHT_BRACE,
    LEFT_BRACKET,
    RIGHT_BRACKET,
    SEMICOLON,
    COMMA,
    PERIOD,
    COLON,

    // Literals
    STRING,
    NUMBER, // have support for 0b 0x e _
    FLOAT,

    // Keywords
    WHILE,
    FOR,
    CONTINUE,
    BREAK,
    ELSE,
    RETURN,
    SWITCH,
    CASE,
    DEFAULT,
    SELF,
    ENUM,
    IMPORT

} TokenName;

typedef struct {
    TokenName name;
    TokenClass tc;
    union {
        u64 num;
        f64 fnum;
        struct {
            u32 len;
            char *data;
        } str;
    };
    u32 line;
    u32 col;
} Token;

typedef struct {
    Token *data;
    u64 len;
    u64 cap;
} TokenArray;

char *combine_token_str(char *tname, i64 tname_len, char *val, i64 val_len);
char *get_token(Token *token);
void print_token_array(TokenArray *tokens);
void error(const char *fmt, ...);

#endif
