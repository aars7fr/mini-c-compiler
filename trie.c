#include <stdio.h>
#include <stdlib.h>
#include "trie.h"

TrieNode *trie_create_node(void) {
    TrieNode *node = (TrieNode *)calloc(1, sizeof(TrieNode));
    if (!node) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(1);
    }
    return node;
}

void trie_insert(TrieNode *root, const char *key, int value) {
    TrieNode *curr = root;
    for (int i = 0; key[i] != '\0'; i++) {
        int idx = key[i] - 'a';
        if (idx < 0 || idx >= ALPHABET_SIZE) {
            fprintf(stderr, "Invalid variable character: '%c'\n", key[i]);
            exit(1);
        }
        if (curr->children[idx] == NULL) {
            curr->children[idx] = trie_create_node();
        }
        curr = curr->children[idx];
    }
    curr->is_end = 1;
    curr->value = value;
}

// Returns 1 if found (and writes value to *out_value), 0 if not found
int trie_lookup(TrieNode *root, const char *key, int *out_value) {
    TrieNode *curr = root;
    for (int i = 0; key[i] != '\0'; i++) {
        int idx = key[i] - 'a';
        if (idx < 0 || idx >= ALPHABET_SIZE || curr->children[idx] == NULL) {
            return 0;
        }
        curr = curr->children[idx];
    }
    if (curr->is_end) {
        *out_value = curr->value;
        return 1;
    }
    return 0;
}

void trie_free(TrieNode *root) {
    if (!root) return;
    for (int i = 0; i < ALPHABET_SIZE; i++) {
        trie_free(root->children[i]);
    }
    free(root);
}