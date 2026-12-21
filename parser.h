#ifndef PARSER_H
#define PARSER_H

#include "lexer.h"
#include "trie.h"

typedef enum {
    AST_NUMBER,
    AST_VAR,
    AST_BINOP
} ASTNodeType;

typedef struct ASTNode {
    ASTNodeType type;
    int value;              // Used if AST_NUMBER
    char name[32];          // Used if AST_VAR
    TokenType op;           // Used if AST_BINOP (+, -, *, /, %)
    struct ASTNode *left;
    struct ASTNode *right;
} ASTNode;

void run_program(Token *tokens, TrieNode *symbols);
int eval_ast(ASTNode *node, TrieNode *symbols);
void print_ast(ASTNode *node, int depth);
void free_ast(ASTNode *node);

#endif