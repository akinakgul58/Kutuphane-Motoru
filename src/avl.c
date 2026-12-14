#include <stdio.h>
#include <stdlib.h>
#include "avl.h"

static int avl_height(AVLNode *n) {
    return n == NULL ? 0 : n->height;
}

static int max_int(int a, int b) {
    return (a > b) ? a : b;
}

static AVLNode *avl_new_node(Book book) {
    AVLNode *node = (AVLNode *)malloc(sizeof(AVLNode));
    if (node == NULL) {
        return NULL;
    }
    node->data = book;
    node->left = NULL;
    node->right = NULL;
    node->height = 1;
    return node;
}

static AVLNode *avl_right_rotate(AVLNode *y) {
    AVLNode *x = y->left;
    AVLNode *t2 = x->right;

    x->right = y;
    y->left = t2;

    y->height = max_int(avl_height(y->left), avl_height(y->right)) + 1;
    x->height = max_int(avl_height(x->left), avl_height(x->right)) + 1;

    return x;
}

static AVLNode *avl_left_rotate(AVLNode *x) {
    AVLNode *y = x->right;
    AVLNode *t2 = y->left;

    y->left = x;
    x->right = t2;

    x->height = max_int(avl_height(x->left), avl_height(x->right)) + 1;
    y->height = max_int(avl_height(y->left), avl_height(y->right)) + 1;

    return y;
}

static int avl_get_balance(AVLNode *n) {
    return n == NULL ? 0 : avl_height(n->left) - avl_height(n->right);
}

static AVLNode *avl_min_value_node(AVLNode *node) {
    AVLNode *current = node;
    while (current != NULL && current->left != NULL) {
        current = current->left;
    }
    return current;
}

AVLNode *avl_insert(AVLNode *node, Book book, int *inserted) {
    if (node == NULL) {
        if (inserted != NULL) {
            *inserted = 1;
        }
        return avl_new_node(book);
    }

    if (book.id < node->data.id) {
        node->left = avl_insert(node->left, book, inserted);
    } else if (book.id > node->data.id) {
        node->right = avl_insert(node->right, book, inserted);
    } else {
        if (inserted != NULL) {
            *inserted = 0;
        }
        return node;
    }

    node->height = 1 + max_int(avl_height(node->left), avl_height(node->right));
    int balance = avl_get_balance(node);

    if (balance > 1 && book.id < node->left->data.id) {
        return avl_right_rotate(node);
    }
    if (balance < -1 && book.id > node->right->data.id) {
        return avl_left_rotate(node);
    }
    if (balance > 1 && book.id > node->left->data.id) {
        node->left = avl_left_rotate(node->left);
        return avl_right_rotate(node);
    }
    if (balance < -1 && book.id < node->right->data.id) {
        node->right = avl_right_rotate(node->right);
        return avl_left_rotate(node);
    }

    return node;
}

AVLNode *avl_delete(AVLNode *root, int id, Book *deleted_book, int *deleted) {
    if (root == NULL) {
        return NULL;
    }

    if (id < root->data.id) {
        root->left = avl_delete(root->left, id, deleted_book, deleted);
    } else if (id > root->data.id) {
        root->right = avl_delete(root->right, id, deleted_book, deleted);
    } else {
        if (deleted != NULL) {
            *deleted = 1;
        }
        if (deleted_book != NULL) {
            *deleted_book = root->data;
        }

        if (root->left == NULL || root->right == NULL) {
            AVLNode *temp = root->left ? root->left : root->right;
            if (temp == NULL) {
                free(root);
                return NULL;
            } else {
                *root = *temp;
                free(temp);
            }
        } else {
            AVLNode *temp = avl_min_value_node(root->right);
            int dummy = 0;
            root->data = temp->data;
            root->right = avl_delete(root->right, temp->data.id, NULL, &dummy);
        }
    }

    if (root == NULL) {
        return NULL;
    }

    root->height = 1 + max_int(avl_height(root->left), avl_height(root->right));
    int balance = avl_get_balance(root);

    if (balance > 1 && avl_get_balance(root->left) >= 0) {
        return avl_right_rotate(root);
    }
    if (balance > 1 && avl_get_balance(root->left) < 0) {
        root->left = avl_left_rotate(root->left);
        return avl_right_rotate(root);
    }
    if (balance < -1 && avl_get_balance(root->right) <= 0) {
        return avl_left_rotate(root);
    }
    if (balance < -1 && avl_get_balance(root->right) > 0) {
        root->right = avl_right_rotate(root->right);
        return avl_left_rotate(root);
    }

    return root;
}

Book *avl_search(AVLNode *root, int id) {
    AVLNode *curr = root;
    while (curr != NULL) {
        if (id == curr->data.id) {
            return &(curr->data);
        } else if (id < curr->data.id) {
            curr = curr->left;
        } else {
            curr = curr->right;
        }
    }
    return NULL;
}

int avl_count(AVLNode *root) {
    if (root == NULL) {
        return 0;
    }
    return 1 + avl_count(root->left) + avl_count(root->right);
}

void avl_to_array(AVLNode *root, Book **arr, int *index) {
    if (root == NULL) {
        return;
    }
    avl_to_array(root->left, arr, index);
    arr[*index] = &(root->data);
    (*index)++;
    avl_to_array(root->right, arr, index);
}

void avl_inorder_print(AVLNode *root, int current_member_id, int is_admin) {
    if (root == NULL) {
        return;
    }
    avl_inorder_print(root->left, current_member_id, is_admin);

    Book *b = &(root->data);
    char status[64];
    if (b->is_on_shelf) {
        snprintf(status, sizeof(status), "Mevcut");
    } else if (b->borrowed_by_id == current_member_id) {
        if (b->days_borrowed > 15) {
            snprintf(status, sizeof(status), "Sizde (%d gun gecikti - Ceza: %d TL)",
                     b->days_borrowed - 15, (b->days_borrowed - 15) * 5);
        } else {
            snprintf(status, sizeof(status), "Sizde (%d gundur)", b->days_borrowed);
        }
    } else if (is_admin) {
        if (b->days_borrowed > 15) {
            snprintf(status, sizeof(status), "Uye ID:%d (Gecikti: %d TL)",
                     b->borrowed_by_id, (b->days_borrowed - 15) * 5);
        } else {
            snprintf(status, sizeof(status), "Uye ID:%d (%d gun)",
                     b->borrowed_by_id, b->days_borrowed);
        }
    } else {
        snprintf(status, sizeof(status), "Odunc Alinmis");
    }

    printf("%-4d | %-28s | %-20s | %-10s | %-4d | %s\n",
           b->id, b->title, b->author, b->category, b->year, status);

    avl_inorder_print(root->right, current_member_id, is_admin);
}

void avl_free(AVLNode *root) {
    if (root == NULL) {
        return;
    }
    avl_free(root->left);
    avl_free(root->right);
    free(root);
}