#ifndef TRIE_H
#define TRIE_H

#define ALPHABET_SIZE 26

typedef struct TrieNode {
    struct TrieNode *children[ALPHABET_SIZE];
    int is_end;     // 1 if a variable ends at this node
    int value;      // Stored integer value of the variable
} TrieNode;

TrieNode *trie_create_node(void);
void trie_insert(TrieNode *root, const char *key, int value);
int trie_lookup(TrieNode *root, const char *key, int *out_value);
void trie_free(TrieNode *root);

#endif