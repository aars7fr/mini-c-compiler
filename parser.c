#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "parser.h"
#include "codegen.h"

static Token *current_token;

static ASTNode *parse_expr(void);
static ASTNode *parse_term(void);
static ASTNode *parse_factor(void);

static ASTNode *new_number_node(int value) {
    ASTNode *node = (ASTNode *)malloc(sizeof(ASTNode));
    if (!node) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(1);
    }
    node->type = AST_NUMBER;
    node->value = value;
    node->name[0] = '\0';
    node->left = NULL;
    node->right = NULL;
    return node;
}

static ASTNode *new_var_node(const char *name) {
    ASTNode *node = (ASTNode *)malloc(sizeof(ASTNode));
    if (!node) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(1);
    }
    node->type = AST_VAR;
    strncpy(node->name, name, sizeof(node->name) - 1);
    node->name[sizeof(node->name) - 1] = '\0';
    node->left = NULL;
    node->right = NULL;
    return node;
}

static ASTNode *new_binop_node(TokenType op, ASTNode *left, ASTNode *right) {
    ASTNode *node = (ASTNode *)malloc(sizeof(ASTNode));
    if (!node) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(1);
    }
    node->type = AST_BINOP;
    node->op = op;
    node->name[0] = '\0';
    node->left = left;
    node->right = right;
    return node;
}

static void advance(void) {
    if (current_token != NULL && current_token->type != TOKEN_EOF) {
        current_token = current_token->next;
    }
}

// Highest precedence: numbers, variables, and ( expression )
static ASTNode *parse_factor(void) {
    if (current_token->type == TOKEN_NUMBER) {
        int val = current_token->value;
        advance();
        return new_number_node(val);
    }

    if (current_token->type == TOKEN_IDENT) {
        ASTNode *node = new_var_node(current_token->name);
        advance();
        return node;
    }

    if (current_token->type == TOKEN_LPAREN) {
        advance(); // consume '('
        ASTNode *node = parse_expr();
        if (current_token->type != TOKEN_RPAREN) {
            fprintf(stderr, "Syntax error: expected ')'\n");
            exit(1);
        }
        advance(); // consume ')'
        return node;
    }

    fprintf(stderr, "Syntax error: unexpected token\n");
    exit(1);
}

// Medium precedence: *, /, and %
static ASTNode *parse_term(void) {
    ASTNode *left = parse_factor();

    while (current_token->type == TOKEN_STAR ||
           current_token->type == TOKEN_SLASH ||
           current_token->type == TOKEN_MOD) {
        TokenType op = current_token->type;
        advance();
        ASTNode *right = parse_factor();
        left = new_binop_node(op, left, right);
    }

    return left;
}

// Lowest precedence: + and -
static ASTNode *parse_expr(void) {
    ASTNode *left = parse_term();

    while (current_token->type == TOKEN_PLUS ||
           current_token->type == TOKEN_MINUS) {
        TokenType op = current_token->type;
        advance();
        ASTNode *right = parse_term();
        left = new_binop_node(op, left, right);
    }

    return left;
}

int eval_ast(ASTNode *node, TrieNode *symbols) {
    if (node->type == AST_NUMBER) {
        return node->value;
    }

    if (node->type == AST_VAR) {
        int val = 0;
        if (!trie_lookup(symbols, node->name, &val)) {
            fprintf(stderr, "Runtime error: undefined variable '%s'\n", node->name);
            exit(1);
        }
        return val;
    }

    int left_val = eval_ast(node->left, symbols);
    int right_val = eval_ast(node->right, symbols);

    switch (node->op) {
        case TOKEN_PLUS:  return left_val + right_val;
        case TOKEN_MINUS: return left_val - right_val;
        case TOKEN_STAR:  return left_val * right_val;
        case TOKEN_SLASH:
            if (right_val == 0) {
                fprintf(stderr, "Runtime error: division by zero\n");
                exit(1);
            }
            return left_val / right_val;
        case TOKEN_MOD:
            if (right_val == 0) {
                fprintf(stderr, "Runtime error: modulo by zero\n");
                exit(1);
            }
            return left_val % right_val;
        default:
            return 0;
    }
}

void print_ast(ASTNode *node, int depth) {
    if (!node) return;
    for (int i = 0; i < depth; i++) printf("  ");

    if (node->type == AST_NUMBER) {
        printf("%d\n", node->value);
    } else if (node->type == AST_VAR) {
        printf("%s\n", node->name);
    } else {
        char sym = '?';
        if (node->op == TOKEN_PLUS) sym = '+';
        else if (node->op == TOKEN_MINUS) sym = '-';
        else if (node->op == TOKEN_STAR) sym = '*';
        else if (node->op == TOKEN_SLASH) sym = '/';
        else if (node->op == TOKEN_MOD) sym = '%';
        printf("(%c)\n", sym);
        print_ast(node->left, depth + 1);
        print_ast(node->right, depth + 1);
    }
}

void free_ast(ASTNode *node) {
    if (!node) return;
    free_ast(node->left);
    free_ast(node->right);
    free(node);
}

void run_program(Token *tokens, TrieNode *symbols) {
    current_token = tokens;

    while (current_token->type != TOKEN_EOF) {
        if (current_token->type == TOKEN_IDENT &&
            current_token->next != NULL &&
            current_token->next->type == TOKEN_ASSIGN) {
            char var_name[32];
            strncpy(var_name, current_token->name, sizeof(var_name) - 1);
            var_name[sizeof(var_name) - 1] = '\0';

            advance(); // consume identifier
            advance(); // consume '='

            ASTNode *expr = parse_expr();
            if (current_token->type != TOKEN_SEMI) {
                fprintf(stderr, "Syntax error: expected ';' after assignment\n");
                exit(1);
            }
            advance(); // consume ';'

            printf("Bytecode:\n");
            generate_code(expr);
            printf("  STORE %s\n", var_name);

            int result = eval_ast(expr, symbols);
            trie_insert(symbols, var_name, result);
            printf("=> %s = %d\n\n", var_name, result);
            free_ast(expr);
        } else {
            ASTNode *expr = parse_expr();
            if (current_token->type != TOKEN_SEMI) {
                fprintf(stderr, "Syntax error: expected ';' after expression\n");
                exit(1);
            }
            advance(); // consume ';'

            printf("Bytecode:\n");
            generate_code(expr);

            int result = eval_ast(expr, symbols);
            printf("=> %d\n\n", result);
            free_ast(expr);
        }
    }
}