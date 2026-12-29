#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "trie.h"

TrieNode *trie_create_node(void) {
    TrieNode *node = (TrieNode *)calloc(1, sizeof(TrieNode));
    if (node != NULL) {
        node->is_end_of_word = 0;
        node->book_id = -1;
    }
    return node;
}

void trie_insert(TrieNode *root, const char *title, int book_id) {
    if (root == NULL || title == NULL) {
        return;
    }
    TrieNode *curr = root;
    for (size_t i = 0; title[i] != '\0'; i++) {
        unsigned char idx = (unsigned char)tolower((unsigned char)title[i]);
        if (idx >= TRIE_CHARS) {
            continue;
        }
        if (curr->children[idx] == NULL) {
            curr->children[idx] = trie_create_node();
            if (curr->children[idx] == NULL) {
                return;
            }
        }
        curr = curr->children[idx];
    }
    curr->is_end_of_word = 1;
    curr->book_id = book_id;
}

void trie_remove(TrieNode *root, const char *title) {
    if (root == NULL || title == NULL) {
        return;
    }
    TrieNode *curr = root;
    for (size_t i = 0; title[i] != '\0'; i++) {
        unsigned char idx = (unsigned char)tolower((unsigned char)title[i]);
        if (idx >= TRIE_CHARS) {
            continue;
        }
        if (curr->children[idx] == NULL) {
            return;
        }
        curr = curr->children[idx];
    }
    curr->is_end_of_word = 0;
    curr->book_id = -1;
}

static void trie_collect_print(TrieNode *node, AVLNode *avl_root, int *found_count) {
    if (node == NULL) {
        return;
    }
    if (node->is_end_of_word) {
        Book *b = avl_search(avl_root, node->book_id);
        if (b != NULL) {
            printf("  [ID: %d] %s - %s (%s, %d) [%s]\n",
                   b->id, b->title, b->author, b->category, b->year,
                   b->is_on_shelf ? "Mevcut" : "Odunc Alinmis");
            (*found_count)++;
        }
    }
    for (int i = 0; i < TRIE_CHARS; i++) {
        if (node->children[i] != NULL) {
            trie_collect_print(node->children[i], avl_root, found_count);
        }
    }
}

static int trie_collect_count(TrieNode *node) {
    if (node == NULL) {
        return 0;
    }
    int total = node->is_end_of_word ? 1 : 0;
    for (int i = 0; i < TRIE_CHARS; i++) {
        if (node->children[i] != NULL) {
            total += trie_collect_count(node->children[i]);
        }
    }
    return total;
}

void trie_search_prefix(TrieNode *root, const char *prefix, AVLNode *avl_root) {
    if (root == NULL || prefix == NULL) {
        return;
    }
    TrieNode *curr = root;
    for (size_t i = 0; prefix[i] != '\0'; i++) {
        unsigned char idx = (unsigned char)tolower((unsigned char)prefix[i]);
        if (idx >= TRIE_CHARS) {
            continue;
        }
        if (curr->children[idx] == NULL) {
            printf("'%s' oneki ile baslayan kitap bulunamadi.\n", prefix);
            return;
        }
        curr = curr->children[idx];
    }
    int found_count = 0;
    trie_collect_print(curr, avl_root, &found_count);
    if (found_count == 0) {
        printf("'%s' oneki ile baslayan kitap bulunamadi.\n", prefix);
    }
}

int trie_count_prefix(TrieNode *root, const char *prefix) {
    if (root == NULL || prefix == NULL) {
        return 0;
    }
    TrieNode *curr = root;
    for (size_t i = 0; prefix[i] != '\0'; i++) {
        unsigned char idx = (unsigned char)tolower((unsigned char)prefix[i]);
        if (idx >= TRIE_CHARS) {
            continue;
        }
        if (curr->children[idx] == NULL) {
            return 0;
        }
        curr = curr->children[idx];
    }
    return trie_collect_count(curr);
}

void trie_free(TrieNode *root) {
    if (root == NULL) {
        return;
    }
    for (int i = 0; i < TRIE_CHARS; i++) {
        if (root->children[i] != NULL) {
            trie_free(root->children[i]);
        }
    }
    free(root);
}