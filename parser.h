#ifndef PARSER_H
#define PARSER_H

#include "lexer.h"

typedef enum {
    AST_NUMBER,
    AST_BINOP
} ASTNodeType;

typedef struct ASTNode {
    ASTNodeType type;
    int value;              // Used if AST_NUMBER
    TokenType op;           // Used if AST_BINOP (+, -, *, /, %)
    struct ASTNode *left;
    struct ASTNode *right;
} ASTNode;

ASTNode *parse(Token *tokens);
int eval_ast(ASTNode *node);
void print_ast(ASTNode *node, int depth);
void free_ast(ASTNode *node);

#endif