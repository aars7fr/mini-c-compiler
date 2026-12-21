#include <stdio.h>
#include "lexer.h"
#include "parser.h"
#include "trie.h"

int main(void) {
    const char *program =
        "x = 12;\n"
        "y = 4;\n"
        "result = x + y * (5 - 3);\n"
        "result % 7;\n";

    printf("Program:\n%s\nOutput:\n", program);

    Token *tokens = tokenize(program);
    TrieNode *symbols = trie_create_node();

    run_program(tokens, symbols);

    trie_free(symbols);
    free_tokens(tokens);
    return 0;
}