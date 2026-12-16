#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

// 1. Token categories our compiler recognizes right now
typedef enum {
    TOKEN_NUMBER,
    TOKEN_PLUS,
    TOKEN_MINUS,
    TOKEN_STAR,
    TOKEN_SLASH,
    TOKEN_MOD,
    TOKEN_EOF
} TokenType;

// 2. Each token is a node in a linked list
typedef struct Token {
    TokenType type;
    int value;           // Used only when type == TOKEN_NUMBER
    struct Token *next;
} Token;

Token *create_token(TokenType type, int value) {
    Token *tok = (Token *)malloc(sizeof(Token));
    if (!tok) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(1);
    }
    tok->type = type;
    tok->value = value;
    tok->next = NULL;
    return tok;
}

// 3. Scan the input string and build the linked list of tokens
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
            tok = create_token(TOKEN_NUMBER, num);
        } else {
            switch (src[i]) {
                case '+': tok = create_token(TOKEN_PLUS, 0); break;
                case '-': tok = create_token(TOKEN_MINUS, 0); break;
                case '*': tok = create_token(TOKEN_STAR, 0); break;
                case '/': tok = create_token(TOKEN_SLASH, 0); break;
                case '%': tok = create_token(TOKEN_MOD, 0); break;
                default:
                    printf("Unknown character: '%c'\n", src[i]);
                    i++;
                    continue;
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

    Token *eof = create_token(TOKEN_EOF, 0);
    if (head == NULL) {
        head = eof;
    } else {
        tail->next = eof;
    }

    return head;
}

void print_tokens(Token *head) {
    const char *names[] = {"NUMBER", "PLUS", "MINUS", "STAR", "SLASH", "MOD", "EOF"};
    Token *curr = head;
    while (curr != NULL) {
        if (curr->type == TOKEN_NUMBER) {
            printf("[%s: %d] -> ", names[curr->type], curr->value);
        } else {
            printf("[%s] -> ", names[curr->type]);
        }
        curr = curr->next;
    }
    printf("NULL\n");
}

void free_tokens(Token *head) {
    while (head != NULL) {
        Token *temp = head;
        head = head->next;
        free(temp);
    }
}

int main(void) {
    const char *input = "12 + 4 * 5 % 3";
    printf("Input: %s\n", input);

    Token *tokens = tokenize(input);
    print_tokens(tokens);

    free_tokens(tokens);
    return 0;
}