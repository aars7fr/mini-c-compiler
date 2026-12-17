#include <stdio.h>
#include "lexer.h"
#include "parser.h"

int main(void) {
    const char *input = "12 + 4 * (5 - 3)";
    printf("Expression: %s\n\n", input);

    Token *tokens = tokenize(input);
    ASTNode *tree = parse(tokens);

    printf("Abstract Syntax Tree:\n");
    print_ast(tree, 0);

    int result = eval_ast(tree);
    printf("\nEvaluated Result: %d\n", result);

    free_ast(tree);
    free_tokens(tokens);
    return 0;
}