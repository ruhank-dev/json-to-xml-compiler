#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ast.h"

extern int  yyparse(void);
extern Node *parse_result;

int main(int argc, char *argv[]) {
    int show_ast = 0;

    // check if user passed --ast flag
    for (int i = 1; i < argc; i++)
        if (strcmp(argv[i], "--ast") == 0) show_ast = 1;

    if (yyparse() != 0) return 1;

    if (!parse_result) {
        fprintf(stderr, "Error: nothing parsed\n");
        return 1;
    }

    // print AST to stderr if --ast was given
    if (show_ast) {
        fprintf(stderr, "=== AST ===\n");
        print_ast(parse_result, 0);
        fprintf(stderr, "===========\n");
    }

    to_xml(parse_result, 0);
    free_node(parse_result);
    return 0;
}
