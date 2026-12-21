#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include "lexer.h"

static Token *create_token(TokenType type, int value, const char *name) {
    Token *tok = (Token *)malloc(sizeof(Token));
    if (!tok) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(1);
    }
    tok->type = type;
    tok->value = value;
    if (name != NULL) {
        strncpy(tok->name, name, sizeof(tok->name) - 1);
        tok->name[sizeof(tok->name) - 1] = '\0';
    } else {
        tok->name[0] = '\0';
    }
    tok->next = NULL;
    return tok;
}

Token *tokenize(const char *src) {
    Token *head = NULL;
    Token *tail = NULL;
    int i = 0;

    while (src[i] != '\0') {
        if (isspace((unsigned char)src[i])) {
            i++;
            continue;
        }

        Token *tok = NULL;

        if (isdigit((unsigned char)src[i])) {
            int num = 0;
            while (isdigit((unsigned char)src[i])) {
                num = num * 10 + (src[i] - '0');
                i++;
            }
            tok = create_token(TOKEN_NUMBER, num, NULL);
        } else if (islower((unsigned char)src[i])) {
            char buf[32];
            int len = 0;
            while (islower((unsigned char)src[i]) && len < 31) {
                buf[len++] = src[i++];
            }
            buf[len] = '\0';
            tok = create_token(TOKEN_IDENT, 0, buf);
        } else {
            switch (src[i]) {
                case '=': tok = create_token(TOKEN_ASSIGN, 0, NULL); break;
                case ';': tok = create_token(TOKEN_SEMI, 0, NULL); break;
                case '+': tok = create_token(TOKEN_PLUS, 0, NULL); break;
                case '-': tok = create_token(TOKEN_MINUS, 0, NULL); break;
                case '*': tok = create_token(TOKEN_STAR, 0, NULL); break;
                case '/': tok = create_token(TOKEN_SLASH, 0, NULL); break;
                case '%': tok = create_token(TOKEN_MOD, 0, NULL); break;
                case '(': tok = create_token(TOKEN_LPAREN, 0, NULL); break;
                case ')': tok = create_token(TOKEN_RPAREN, 0, NULL); break;
                default:
                    fprintf(stderr, "Unknown character: '%c'\n", src[i]);
                    exit(1);
            }
            i++;
        }

        if (head == NULL) {
            head = tail = tok;
        } else {
            tail->next = tok;
            tail = tok;
        }
    }

    Token *eof = create_token(TOKEN_EOF, 0, NULL);
    if (head == NULL) {
        head = eof;
    } else {
        tail->next = eof;
    }

    return head;
}

void free_tokens(Token *head) {
    while (head != NULL) {
        Token *temp = head;
        head = head->next;
        free(temp);
    }
}