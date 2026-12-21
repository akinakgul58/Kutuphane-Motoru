#ifndef TRIE_H
#define TRIE_H

#include <stddef.h>
#include "avl.h"

#define TRIE_CHARS 256

typedef struct TrieNode {
    struct TrieNode *children[TRIE_CHARS];
    int is_end_of_word;
    int *book_ids;
    int id_count;
    int id_capacity;
} TrieNode;

size_t trie_normalize_key(const char *src, unsigned char *dst, size_t max_len);
int trie_normalized_contains(const char *haystack, const char *needle);
TrieNode *trie_create_node(void);
void trie_insert(TrieNode *root, const char *title, int book_id);
void trie_remove(TrieNode *root, const char *title, int book_id);
void trie_insert_text(TrieNode *root, const char *text, int book_id);
void trie_remove_text(TrieNode *root, const char *text, int book_id);
void trie_search_prefix(TrieNode *root, const char *prefix, AVLNode *avl_root);
int trie_count_prefix(TrieNode *root, const char *prefix);
int trie_collect_prefix_ids(TrieNode *root, const char *prefix, int *out_ids, int max_count);
int trie_collect_prefix_ids_unique(TrieNode *root, const char *prefix, int *out_ids,
                                   int max_count, unsigned char *seen, int seen_size);
void trie_free(TrieNode *root);

#endif