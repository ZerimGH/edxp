#ifndef PARSER_H
#define PARSER_H

#include "tokeniser.h"
#include <stddef.h>

enum {
    NODE_PROGRAM,
    NODE_SET,
    NODE_EXPR,
};

struct node {
    int type;
    union {
        struct {
            struct node **nodes;
            size_t count;
        } program;

        struct {
            char *id;
            struct node *expr;
        } set;

        struct {
            int TODO;
        } expr;
    } u;
};

struct node *parse(struct token *tokens);

#endif /* PARSER_H */
