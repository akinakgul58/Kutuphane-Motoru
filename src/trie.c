#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "trie.h"

size_t trie_normalize_key(const char *src, unsigned char *dst, size_t max_len) {
    size_t i = 0;
    size_t out = 0;

    if (src == NULL || dst == NULL || max_len == 0) {
        return 0;
    }

    while (src[i] != '\0' && out < max_len) {
        unsigned char c = (unsigned char)src[i];

        if (c == 0xC3 && src[i + 1] != '\0') {
            unsigned char c2 = (unsigned char)src[i + 1];
            if (c2 == 0x87 || c2 == 0xA7) {
                dst[out++] = 0xE7;
                i += 2;
                continue;
            }
            if (c2 == 0x96 || c2 == 0xB6) {
                dst[out++] = 0xF6;
                i += 2;
                continue;
            }
            if (c2 == 0x9C || c2 == 0xBC) {
                dst[out++] = 0xFC;
                i += 2;
                continue;
            }
        } else if (c == 0xC4 && src[i + 1] != '\0') {
            unsigned char c2 = (unsigned char)src[i + 1];
            if (c2 == 0x9E || c2 == 0x9F) {
                dst[out++] = 0xF0;
                i += 2;
                continue;
            }
            if (c2 == 0xB0) {
                dst[out++] = 'i';
                i += 2;
                continue;
            }
            if (c2 == 0xB1) {
                dst[out++] = 0xFD;
                i += 2;
                continue;
            }
        } else if (c == 0xC5 && src[i + 1] != '\0') {
            unsigned char c2 = (unsigned char)src[i + 1];
            if (c2 == 0x9E || c2 == 0x9F) {
                dst[out++] = 0xFE;
                i += 2;
                continue;
            }
        }

        int next_is_cont = (src[i + 1] != '\0' && (((unsigned char)src[i + 1] & 0xC0) == 0x80));
        if (!next_is_cont) {
            if (c == 0xC7) {
                dst[out++] = 0xE7;
                i++;
                continue;
            }
            if (c == 0xD0) {
                dst[out++] = 0xF0;
                i++;
                continue;
            }
            if (c == 0xD6) {
                dst[out++] = 0xF6;
                i++;
                continue;
            }
            if (c == 0xDC) {
                dst[out++] = 0xFC;
                i++;
                continue;
            }
            if (c == 0xDD) {
                dst[out++] = 'i';
                i++;
                continue;
            }
            if (c == 0xDE) {
                dst[out++] = 0xFE;
                i++;
                continue;
            }
        }

        if (c < 128) {
            dst[out++] = (unsigned char)tolower(c);
        } else {
            dst[out++] = c;
        }
        i++;
    }

    return out;
}

int trie_normalized_contains(const char *haystack, const char *needle) {
    if (haystack == NULL || needle == NULL) {
        return 0;
    }
    unsigned char hbuf[512];
    unsigned char nbuf[512];
    size_t nlen = trie_normalize_key(needle, nbuf, sizeof(nbuf));
    if (nlen == 0) {
        return 1;
    }
    size_t hlen = trie_normalize_key(haystack, hbuf, sizeof(hbuf));
    if (nlen > hlen) {
        return 0;
    }
    for (size_t i = 0; i <= hlen - nlen; i++) {
        if (memcmp(hbuf + i, nbuf, nlen) == 0) {
            return 1;
        }
    }
    return 0;
}

static void trie_add_id(TrieNode *node, int book_id) {
    for (int i = 0; i < node->id_count; i++) {
        if (node->book_ids[i] == book_id) {
            return;
        }
    }
    if (node->id_count >= node->id_capacity) {
        int new_cap = (node->id_capacity == 0) ? 2 : node->id_capacity * 2;
        int *new_ids = (int *)realloc(node->book_ids, sizeof(int) * (size_t)new_cap);
        if (new_ids == NULL) {
            return;
        }
        node->book_ids = new_ids;
        node->id_capacity = new_cap;
    }
    node->book_ids[node->id_count++] = book_id;
    node->is_end_of_word = 1;
}

TrieNode *trie_create_node(void) {
    TrieNode *node = (TrieNode *)calloc(1, sizeof(TrieNode));
    if (node != NULL) {
        node->is_end_of_word = 0;
        node->book_ids = NULL;
        node->id_count = 0;
        node->id_capacity = 0;
    }
    return node;
}

static int trie_is_token_sep(unsigned char c) {
    if (c < 128 && isspace((int)c)) {
        return 1;
    }
    switch (c) {
        case '-':
        case '.':
        case ',':
        case '/':
        case '\\':
        case ':':
        case ';':
        case '_':
        case '(':
        case ')':
        case '[':
        case ']':
        case '\'':
        case '"':
        case '!':
        case '?':
            return 1;
        default:
            return 0;
    }
}

static void trie_insert_norm_slice(TrieNode *root, const unsigned char *key, size_t len, int book_id) {
    if (root == NULL || key == NULL || len == 0) {
        return;
    }
    TrieNode *curr = root;
    for (size_t i = 0; i < len; i++) {
        unsigned char idx = key[i];
        if (curr->children[idx] == NULL) {
            curr->children[idx] = trie_create_node();
            if (curr->children[idx] == NULL) {
                return;
            }
        }
        curr = curr->children[idx];
    }
    trie_add_id(curr, book_id);
}

static void trie_remove_norm_slice(TrieNode *root, const unsigned char *key, size_t len, int book_id) {
    if (root == NULL || key == NULL || len == 0) {
        return;
    }
    TrieNode *curr = root;
    for (size_t i = 0; i < len; i++) {
        unsigned char idx = key[i];
        if (curr->children[idx] == NULL) {
            return;
        }
        curr = curr->children[idx];
    }
    for (int i = 0; i < curr->id_count; i++) {
        if (curr->book_ids[i] == book_id) {
            for (int j = i; j < curr->id_count - 1; j++) {
                curr->book_ids[j] = curr->book_ids[j + 1];
            }
            curr->id_count--;
            break;
        }
    }
    if (curr->id_count == 0) {
        free(curr->book_ids);
        curr->book_ids = NULL;
        curr->id_capacity = 0;
        curr->is_end_of_word = 0;
    }
}

void trie_insert(TrieNode *root, const char *title, int book_id) {
    if (root == NULL || title == NULL) {
        return;
    }
    unsigned char key[512];
    size_t len = trie_normalize_key(title, key, sizeof(key));
    trie_insert_norm_slice(root, key, len, book_id);
}

void trie_remove(TrieNode *root, const char *title, int book_id) {
    if (root == NULL || title == NULL) {
        return;
    }
    unsigned char key[512];
    size_t len = trie_normalize_key(title, key, sizeof(key));
    trie_remove_norm_slice(root, key, len, book_id);
}

void trie_insert_text(TrieNode *root, const char *text, int book_id) {
    if (root == NULL || text == NULL) {
        return;
    }
    unsigned char key[512];
    size_t len = trie_normalize_key(text, key, sizeof(key));
    if (len == 0) {
        return;
    }
    trie_insert_norm_slice(root, key, len, book_id);

    size_t i = 0;
    while (i < len) {
        while (i < len && trie_is_token_sep(key[i])) {
            i++;
        }
        size_t start = i;
        while (i < len && !trie_is_token_sep(key[i])) {
            i++;
        }
        size_t tlen = i - start;
        if (tlen > 0 && !(start == 0 && tlen == len)) {
            trie_insert_norm_slice(root, key + start, tlen, book_id);
        }
    }
}

void trie_remove_text(TrieNode *root, const char *text, int book_id) {
    if (root == NULL || text == NULL) {
        return;
    }
    unsigned char key[512];
    size_t len = trie_normalize_key(text, key, sizeof(key));
    if (len == 0) {
        return;
    }
    trie_remove_norm_slice(root, key, len, book_id);

    size_t i = 0;
    while (i < len) {
        while (i < len && trie_is_token_sep(key[i])) {
            i++;
        }
        size_t start = i;
        while (i < len && !trie_is_token_sep(key[i])) {
            i++;
        }
        size_t tlen = i - start;
        if (tlen > 0 && !(start == 0 && tlen == len)) {
            trie_remove_norm_slice(root, key + start, tlen, book_id);
        }
    }
}

static void trie_collect_print(TrieNode *node, AVLNode *avl_root, int *found_count) {
    if (node == NULL) {
        return;
    }
    if (node->is_end_of_word) {
        for (int i = 0; i < node->id_count; i++) {
            Book *b = avl_search(avl_root, node->book_ids[i]);
            if (b != NULL) {
                printf("  [ID: %d] %s - %s (%s, %d) [%s]\n",
                       b->id, b->title, b->author, b->category, b->year,
                       b->is_on_shelf ? "Mevcut" : "Odunc Alinmis");
                (*found_count)++;
            }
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
    int total = node->is_end_of_word ? node->id_count : 0;
    for (int i = 0; i < TRIE_CHARS; i++) {
        if (node->children[i] != NULL) {
            total += trie_collect_count(node->children[i]);
        }
    }
    return total;
}

static void trie_collect_ids_recursive(TrieNode *node, int *out_ids, int *count, int max_count) {
    if (node == NULL || *count >= max_count) {
        return;
    }
    if (node->is_end_of_word) {
        for (int i = 0; i < node->id_count && *count < max_count; i++) {
            out_ids[*count] = node->book_ids[i];
            (*count)++;
        }
    }
    for (int i = 0; i < TRIE_CHARS && *count < max_count; i++) {
        if (node->children[i] != NULL) {
            trie_collect_ids_recursive(node->children[i], out_ids, count, max_count);
        }
    }
}

void trie_search_prefix(TrieNode *root, const char *prefix, AVLNode *avl_root) {
    if (root == NULL || prefix == NULL) {
        return;
    }
    unsigned char key[512];
    size_t len = trie_normalize_key(prefix, key, sizeof(key));
    TrieNode *curr = root;
    for (size_t i = 0; i < len; i++) {
        unsigned char idx = key[i];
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
    unsigned char key[512];
    size_t len = trie_normalize_key(prefix, key, sizeof(key));
    TrieNode *curr = root;
    for (size_t i = 0; i < len; i++) {
        unsigned char idx = key[i];
        if (curr->children[idx] == NULL) {
            return 0;
        }
        curr = curr->children[idx];
    }
    return trie_collect_count(curr);
}

static void trie_collect_ids_unique_recursive(TrieNode *node, int *out_ids, int *count,
                                              int max_count, unsigned char *seen, int seen_size) {
    if (node == NULL || *count >= max_count) {
        return;
    }
    if (node->is_end_of_word) {
        for (int i = 0; i < node->id_count && *count < max_count; i++) {
            int bid = node->book_ids[i];
            if (seen != NULL && bid >= 0 && bid < seen_size) {
                if (seen[bid]) {
                    continue;
                }
                seen[bid] = 1;
            }
            out_ids[*count] = bid;
            (*count)++;
        }
    }
    for (int i = 0; i < TRIE_CHARS && *count < max_count; i++) {
        if (node->children[i] != NULL) {
            trie_collect_ids_unique_recursive(node->children[i], out_ids, count, max_count, seen, seen_size);
        }
    }
}

int trie_collect_prefix_ids(TrieNode *root, const char *prefix, int *out_ids, int max_count) {
    if (root == NULL || prefix == NULL || out_ids == NULL || max_count <= 0) {
        return 0;
    }
    unsigned char key[512];
    size_t len = trie_normalize_key(prefix, key, sizeof(key));
    TrieNode *curr = root;
    for (size_t i = 0; i < len; i++) {
        unsigned char idx = key[i];
        if (curr->children[idx] == NULL) {
            return 0;
        }
        curr = curr->children[idx];
    }
    int count = 0;
    trie_collect_ids_recursive(curr, out_ids, &count, max_count);
    return count;
}

int trie_collect_prefix_ids_unique(TrieNode *root, const char *prefix, int *out_ids,
                                   int max_count, unsigned char *seen, int seen_size) {
    if (root == NULL || prefix == NULL || out_ids == NULL || max_count <= 0) {
        return 0;
    }
    unsigned char key[512];
    size_t len = trie_normalize_key(prefix, key, sizeof(key));
    TrieNode *curr = root;
    for (size_t i = 0; i < len; i++) {
        unsigned char idx = key[i];
        if (curr->children[idx] == NULL) {
            return 0;
        }
        curr = curr->children[idx];
    }
    int count = 0;
    trie_collect_ids_unique_recursive(curr, out_ids, &count, max_count, seen, seen_size);
    return count;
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
    free(root->book_ids);
    free(root);
}