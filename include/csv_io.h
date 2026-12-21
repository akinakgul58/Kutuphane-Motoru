#ifndef CSV_IO_H
#define CSV_IO_H

#include "avl.h"
#include "trie.h"
#include "graph.h"
#include "stack_queue.h"

int csv_load_books(const char *filename, AVLNode **avl_root, TrieNode *trie_root);
int csv_save_books(const char *filename, AVLNode *avl_root);
int csv_load_relations(const char *filename, BookGraph *graph);
int csv_save_relations(const char *filename, const BookGraph *graph);
int csv_load_members(const char *filename, Member *members, int max_members);
int csv_save_members(const char *filename, const Member *members, int count);
int csv_load_reservations(const char *filename, ResQueue *queue);
int csv_save_reservations(const char *filename, const ResQueue *queue);
int csv_load_history(const char *filename, ReadHistory *history, int max_history);
int csv_save_history(const char *filename, const ReadHistory *history, int count);
int csv_load_loans(const char *filename, ActiveLoan *loans, int max_loans, int *out_file_existed);
int csv_save_loans(const char *filename, const ActiveLoan *loans, int count);
int csv_load_categories(const char *filename, char categories[][MAX_CATEGORY], int max_categories, AVLNode *avl_root);
int csv_save_categories(const char *filename, const char categories[][MAX_CATEGORY], int count);

#endif