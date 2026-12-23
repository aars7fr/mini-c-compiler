#include <stdio.h>
#include "codegen.h"

void generate_code(ASTNode *node) {
    if (!node) return;

    if (node->type == AST_NUMBER) {
        printf("  PUSH %d\n", node->value);
        return;
    }

    if (node->type == AST_VAR) {
        printf("  LOAD %s\n", node->name);
        return;
    }

    // Post-order traversal: generate code for left and right operands first
    generate_code(node->left);
    generate_code(node->right);

    switch (node->op) {
        case TOKEN_PLUS:  printf("  ADD\n"); break;
        case TOKEN_MINUS: printf("  SUB\n"); break;
        case TOKEN_STAR:  printf("  MUL\n"); break;
        case TOKEN_SLASH: printf("  DIV\n"); break;
        case TOKEN_MOD:   printf("  MOD\n"); break;
        default: break;
    }
}