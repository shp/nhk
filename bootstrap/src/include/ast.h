#ifndef AST_H_
#define AST_H_

#include <stdint.h>

typedef uint32_t u32;

typedef enum {
    AST_MODULE,
    AST_BINARYOP,
    AST_UNARYOP,
    AST_FUNC,

} AST_Token;

typedef struct AST_Node {
    AST_Token name;
    AST_Token type;

    union val {
        struct module {
            AST_Node *data;
            u32 len;
            u32 cap;
        };
        struct unaryop {
            AST_Node *val;
        };
        struct binaryop {
            AST_Node *left;
            AST_Node *right;
        };
        struct func {
            struct body {
                AST_Node *data;
                u32 len;
                u32 cap;
            };
            struct args {
                AST_Node *data;
                u32 len;
                u32 cap;
            };
        };
    };

} AST_Node;

#endif
