#ifndef LEXER_H
#define LEXER_H

typedef enum {
    TOKEN_NUMBER,
    TOKEN_IDENT,
    TOKEN_ASSIGN,
    TOKEN_SEMI,
    TOKEN_PLUS,
    TOKEN_MINUS,
    TOKEN_STAR,
    TOKEN_SLASH,
    TOKEN_MOD,
    TOKEN_LPAREN,
    TOKEN_RPAREN,
    TOKEN_EOF
} TokenType;

typedef struct Token {
    TokenType type;
    int value;
    char name[32];      // Used if TOKEN_IDENT
    struct Token *next;
} Token;

Token *tokenize(const char *src);
void free_tokens(Token *head);

#endif