#include "parser.h"
#include "logger.h"
#include "tokeniser.h"
#include <stdlib.h>
#include <string.h>

static char *copy_value(struct token *token) {
    if (!token) return NULL;
    char *value = malloc(sizeof(char) * (token->length + 1));
    if (!value) return NULL;
    memcpy(value, token->value, token->length);
    value[token->length] = '\0';
    return value;
}

static struct node *node_create(int type) {
    struct node *node = malloc(sizeof(struct node));
    if (!node) return NULL;
    node->type = type;
    return node;
}

static void node_destroy(struct node *node) {
    if (!node) return;

    switch (node->type) {
    case NODE_PROGRAM: {
        if (node->u.program.nodes) {
            for (size_t i = 0; i < node->u.program.count; i++) {
                node_destroy(node->u.program.nodes[i]);
            }

            free(node->u.program.nodes);
        }

        break;
    }

    case NODE_SET: {
        if (node->u.set.id) free(node->u.set.id);
        node_destroy(node->u.set.expr);
    }

    case NODE_EXPR:
        /* TODO */
        break;
    }

    free(node);
}

static struct node *parse_expr(struct token **tokens) {
    if (!tokens || !*tokens) return NULL;

    log_error_at(
        (*tokens)->line_no, (*tokens)->char_no, "TODO: Expression parsing\n");
    return NULL;
}

static struct node *parse_set(struct token **tokens) {
    if (!tokens || !*tokens) return NULL;
    char *id          = NULL;
    struct node *expr = NULL;

    struct token *read = *tokens;

    /* SET */
    if (read->type != TOKEN_SET) goto err;
    read++;

    /* Identifier */
    if (read->type != TOKEN_IDENTIFIER) goto err;
    id = copy_value(read);
    if (!id) goto err;
    read++;

    /* TO */
    if (read->type != TOKEN_TO) goto err;
    read++;

    /* Expression */
    expr = parse_expr(&read);
    if (!expr) goto err;

    /* Create and return node */
    struct node *node = node_create(NODE_SET);
    if (!node) goto err;
    node->u.set.id   = id;
    node->u.set.expr = expr;
    *tokens          = read;
    return node;

err:
    if (id) free(id);
    if (expr) node_destroy(expr);
    return NULL;
}

static struct node *parse_stmt(struct token **tokens) {
    struct node *(*stmt_parsers[])(struct token **) = {
        parse_set,
    };

    const size_t stmt_parsers_count = sizeof(stmt_parsers)
                                      / sizeof(stmt_parsers[0]);

    for (size_t i = 0; i < stmt_parsers_count; i++) {
        struct node *res = stmt_parsers[i](tokens);
        if (res) return res;
    }

    return NULL;
}

static struct node *parse_program(struct token **tokens) {
    struct node *node = node_create(NODE_PROGRAM);
    if (!node) return NULL;

    size_t cap            = 32;
    node->u.program.count = 0;

    node->u.program.nodes = malloc(sizeof(struct node *) * cap);
    if (!node->u.program.nodes) goto err;

    while ((*tokens)->type != TOKEN_EOF) {
        struct node *stmt = parse_stmt(tokens);
        if (!stmt) goto err;

        if (node->u.program.count >= cap) {
            cap *= 2;
            struct node **new = realloc(
                node->u.program.nodes, sizeof(struct node *) * cap);
            if (!new) goto err;
            node->u.program.nodes = new;
        }

        node->u.program.nodes[node->u.program.count] = stmt;
    }

err:
    node_destroy(node);
    return NULL;
}

struct node *parse(struct token *tokens) { return parse_program(&tokens); }
