#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "csv_io.h"

static void trim_newline(char *str) {
    size_t len = strlen(str);
    while (len > 0 && (str[len - 1] == '\n' || str[len - 1] == '\r')) {
        str[len - 1] = '\0';
        len--;
    }
}

int csv_load_books(const char *filename, AVLNode **avl_root, TrieNode *trie_root) {
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        return 0;
    }

    char line[512];
    int count = 0;
    int is_header = 1;

    while (fgets(line, sizeof(line), fp) != NULL) {
        trim_newline(line);
        if (line[0] == '\0') {
            continue;
        }
        if (is_header) {
            is_header = 0;
            continue;
        }

        Book b;
        char *token = strtok(line, ",");
        if (token == NULL) continue;
        b.id = atoi(token);

        token = strtok(NULL, ",");
        if (token == NULL) continue;
        strncpy(b.title, token, MAX_TITLE - 1);
        b.title[MAX_TITLE - 1] = '\0';

        token = strtok(NULL, ",");
        if (token == NULL) continue;
        strncpy(b.author, token, MAX_AUTHOR - 1);
        b.author[MAX_AUTHOR - 1] = '\0';

        token = strtok(NULL, ",");
        if (token == NULL) continue;
        strncpy(b.category, token, MAX_CATEGORY - 1);
        b.category[MAX_CATEGORY - 1] = '\0';

        token = strtok(NULL, ",");
        if (token == NULL) continue;
        b.year = atoi(token);

        token = strtok(NULL, ",");
        if (token == NULL) continue;
        b.is_on_shelf = atoi(token);

        token = strtok(NULL, ",");
        if (token == NULL) continue;
        b.borrowed_by_id = atoi(token);

        token = strtok(NULL, ",");
        if (token == NULL) continue;
        b.days_borrowed = atoi(token);

        int inserted = 0;
        *avl_root = avl_insert(*avl_root, b, &inserted);
        if (inserted) {
            trie_insert(trie_root, b.title, b.id);
            count++;
        }
    }

    fclose(fp);
    return count;
}

static void write_avl_inorder(FILE *fp, AVLNode *root) {
    if (root == NULL) {
        return;
    }
    write_avl_inorder(fp, root->left);
    Book *b = &(root->data);
    fprintf(fp, "%d,%s,%s,%s,%d,%d,%d,%d\n",
            b->id, b->title, b->author, b->category,
            b->year, b->is_on_shelf, b->borrowed_by_id, b->days_borrowed);
    write_avl_inorder(fp, root->right);
}

int csv_save_books(const char *filename, AVLNode *avl_root) {
    FILE *fp = fopen(filename, "w");
    if (fp == NULL) {
        return 0;
    }
    fprintf(fp, "id,title,author,category,year,is_on_shelf,borrowed_by_id,days_borrowed\n");
    write_avl_inorder(fp, avl_root);
    fclose(fp);
    return 1;
}

int csv_load_relations(const char *filename, BookGraph *graph) {
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        return 0;
    }
    char line[256];
    int count = 0;
    int is_header = 1;

    while (fgets(line, sizeof(line), fp) != NULL) {
        trim_newline(line);
        if (line[0] == '\0') {
            continue;
        }
        if (is_header) {
            is_header = 0;
            continue;
        }

        char *t1 = strtok(line, ",");
        char *t2 = strtok(NULL, ",");
        char *t3 = strtok(NULL, ",");
        if (t1 != NULL && t2 != NULL && t3 != NULL) {
            graph_add_edge(graph, atoi(t1), atoi(t2), atoi(t3));
            count++;
        }
    }

    fclose(fp);
    return count;
}

int csv_save_relations(const char *filename, const BookGraph *graph) {
    FILE *fp = fopen(filename, "w");
    if (fp == NULL) {
        return 0;
    }
    fprintf(fp, "book_id_1,book_id_2,distance\n");
    for (int i = 0; i < graph->num_vertices; i++) {
        int id1 = graph->book_ids[i];
        AdjNode *curr = graph->head[i];
        while (curr != NULL) {
            int id2 = graph->book_ids[curr->dest_index];
            if (id1 < id2) {
                fprintf(fp, "%d,%d,%d\n", id1, id2, curr->weight);
            }
            curr = curr->next;
        }
    }
    fclose(fp);
    return 1;
}

int csv_load_members(const char *filename, Member *members, int max_members) {
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        members[0].id = 0;
        strcpy(members[0].username, "admin");
        strcpy(members[0].password, "admin");
        members[0].is_admin = 1;

        members[1].id = 1;
        strcpy(members[1].username, "akin");
        strcpy(members[1].password, "1234");
        members[1].is_admin = 0;
        return 2;
    }

    char line[256];
    int count = 0;
    int is_header = 1;

    while (fgets(line, sizeof(line), fp) != NULL && count < max_members) {
        trim_newline(line);
        if (line[0] == '\0') {
            continue;
        }
        if (is_header) {
            is_header = 0;
            continue;
        }

        char *t1 = strtok(line, ",");
        char *t2 = strtok(NULL, ",");
        char *t3 = strtok(NULL, ",");
        char *t4 = strtok(NULL, ",");
        if (t1 != NULL && t2 != NULL && t3 != NULL && t4 != NULL) {
            members[count].id = atoi(t1);
            strncpy(members[count].username, t2, MAX_USERNAME - 1);
            members[count].username[MAX_USERNAME - 1] = '\0';
            strncpy(members[count].password, t3, MAX_USERNAME - 1);
            members[count].password[MAX_USERNAME - 1] = '\0';
            members[count].is_admin = atoi(t4);
            count++;
        }
    }

    fclose(fp);
    return count;
}

int csv_save_members(const char *filename, const Member *members, int count) {
    FILE *fp = fopen(filename, "w");
    if (fp == NULL) {
        return 0;
    }
    fprintf(fp, "id,username,password,is_admin\n");
    for (int i = 0; i < count; i++) {
        fprintf(fp, "%d,%s,%s,%d\n",
                members[i].id, members[i].username,
                members[i].password, members[i].is_admin);
    }
    fclose(fp);
    return 1;
}
int csv_load_reservations(const char *filename, ResQueue *queue) {
    FILE *fp = fopen(filename, "r");
    if (fp == NULL || queue == NULL) {
        if (fp != NULL) {
            fclose(fp);
        }
        return 0;
    }

    char line[128];
    int count = 0;
    int is_header = 1;

    while (fgets(line, sizeof(line), fp) != NULL) {
        trim_newline(line);
        if (line[0] == '\0') {
            continue;
        }
        if (is_header) {
            is_header = 0;
            continue;
        }

        char *t1 = strtok(line, ",");
        char *t2 = strtok(NULL, ",");
        if (t1 == NULL || t2 == NULL) {
            continue;
        }

        char *end1 = NULL;
        char *end2 = NULL;
        long book_id = strtol(t1, &end1, 10);
        long member_id = strtol(t2, &end2, 10);
        if (end1 == t1 || end2 == t2 || book_id <= 0 || member_id < 0) {
            continue;
        }

        if (!queue_has_member_for_book(queue, (int)book_id, (int)member_id)) {
            queue_enqueue(queue, (int)book_id, (int)member_id);
            count++;
        }
    }

    fclose(fp);
    return count;
}

int csv_save_reservations(const char *filename, const ResQueue *queue) {
    if (queue == NULL) {
        return 0;
    }
    FILE *fp = fopen(filename, "w");
    if (fp == NULL) {
        return 0;
    }
    fprintf(fp, "book_id,member_id\n");
    QueueNode *curr = queue->front;
    while (curr != NULL) {
        fprintf(fp, "%d,%d\n", curr->data.book_id, curr->data.member_id);
        curr = curr->next;
    }
    fclose(fp);
    return 1;
}