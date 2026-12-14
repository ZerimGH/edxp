#include "logger.h"
#include "tokeniser.h"
#include "parser.h"
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

char *read_file(const char *path) {
    if (!path) return NULL;
    FILE *file = fopen(path, "rb");
    if (!file) return NULL;

    fseek(file, 0, SEEK_END);
    size_t len = ftell(file);
    fseek(file, 0, SEEK_SET);

    char *buf = malloc(sizeof(char) * (len + 1));
    if (!buf) {
        fclose(file);
        return NULL;
    }

    if (len) {
        if (fread(buf, sizeof(char), len, file) != len) {
            fclose(file);
            free(buf);
            return NULL;
        }
    }

    fclose(file);
    buf[len] = '\0';
    return buf;
}

void usage(void) { printf("Usage: edxp [file.edxp]\n"); }

int main(int argc, char **argv) {
    if (argc < 2) {
        fprintf(stderr, "Error: No input file specified\n");
        usage();
        return 1;
    }

    const char *file_path = argv[argc - 1];
    char *src             = read_file(file_path);
    if (!src) {
        fprintf(stderr, "Error: Failed to read file %s\n", file_path);
        return 1;
    }

    logger_init(file_path, src);

    struct token *tokens = tokenise(src);
    if (!tokens) {
        // fprintf(stderr, "Error: Failed to tokenise source\n");
        free(src);
        return 1;
    }

    /* 
    struct token *cur = tokens;
    while (cur->type != TOKEN_EOF) {
        char buf[1024] = {0};
        strncpy(buf, cur->value, cur->length);
        printf("type = %-12d | value = %-12s | length = %-12zu | line_no = "
               "%-12zu | char_no = %-12zu\n",
            cur->type,
            buf,
            cur->length,
            cur->line_no,
            cur->char_no);
        cur++;
    }
    */

    struct node *program = parse(tokens);
    if (!program) {
        // fprintf(stderr, "Error: Failed to parse tokens\n");
        free(src);
        free(tokens);
        return 1;
    }

    logger_deinit();
    free(src);
    free(tokens);

    return 0;
}
