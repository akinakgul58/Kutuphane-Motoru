#ifndef AVL_H
#define AVL_H

#include "book.h"

typedef struct AVLNode {
    Book data;
    struct AVLNode *left;
    struct AVLNode *right;
    int height;
} AVLNode;

AVLNode *avl_insert(AVLNode *node, Book book, int *inserted);
AVLNode *avl_delete(AVLNode *root, int id, Book *deleted_book, int *deleted);
Book *avl_search(AVLNode *root, int id);
int avl_count(AVLNode *root);
void avl_to_array(AVLNode *root, Book **arr, int *index);
void avl_inorder_print(AVLNode *root, int current_member_id, int is_admin);
void avl_free(AVLNode *root);

#endif