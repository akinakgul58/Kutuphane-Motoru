#ifndef TRIE_H
#define TRIE_H

#include "avl.h"

#define TRIE_CHARS 256

typedef struct TrieNode {
    struct TrieNode *children[TRIE_CHARS];
    int is_end_of_word;
    int *book_ids;
    int id_count;
    int id_capacity;
} TrieNode;

TrieNode *trie_create_node(void);
void trie_insert(TrieNode *root, const char *title, int book_id);
void trie_remove(TrieNode *root, const char *title, int book_id);
void trie_search_prefix(TrieNode *root, const char *prefix, AVLNode *avl_root);
int trie_count_prefix(TrieNode *root, const char *prefix);
int trie_collect_prefix_ids(TrieNode *root, const char *prefix, int *out_ids, int max_count);
void trie_free(TrieNode *root);

#endif