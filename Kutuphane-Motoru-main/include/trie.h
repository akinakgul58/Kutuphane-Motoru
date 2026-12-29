#ifndef TRIE_H
#define TRIE_H

#include "avl.h"

#define TRIE_CHARS 128

typedef struct TrieNode {
    struct TrieNode *children[TRIE_CHARS];
    int is_end_of_word;
    int book_id;
} TrieNode;

TrieNode *trie_create_node(void);
void trie_insert(TrieNode *root, const char *title, int book_id);
void trie_remove(TrieNode *root, const char *title);
void trie_search_prefix(TrieNode *root, const char *prefix, AVLNode *avl_root);
int trie_count_prefix(TrieNode *root, const char *prefix);
void trie_free(TrieNode *root);

#endif