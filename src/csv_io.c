#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#ifdef _WIN32
#include <windows.h>
#endif
#include "csv_io.h"

#define CSV_TMP_PATH_MAX 512

static FILE *csv_open_temp_file(const char *target_path, char *tmp_path, size_t tmp_size) {
    if (target_path == NULL || target_path[0] == '\0' || tmp_path == NULL || tmp_size == 0) {
        return NULL;
    }
    int n = snprintf(tmp_path, tmp_size, "%s.tmp", target_path);
    if (n < 0 || (size_t)n >= tmp_size) {
        return NULL;
    }
    return fopen(tmp_path, "w");
}

static int csv_finish_temp_file(FILE *fp, const char *tmp_path, const char *target_path) {
    if (fp == NULL) {
        return 0;
    }
    int write_err = (ferror(fp) != 0);
    if (fflush(fp) != 0) {
        write_err = 1;
    }
    if (fclose(fp) != 0) {
        write_err = 1;
    }
    if (write_err) {
        remove(tmp_path);
        return 0;
    }
#ifdef _WIN32
    if (!MoveFileExA(tmp_path, target_path, MOVEFILE_REPLACE_EXISTING)) {
        remove(tmp_path);
        return 0;
    }
    return 1;
#else
    if (rename(tmp_path, target_path) != 0) {
        remove(tmp_path);
        return 0;
    }
    return 1;
#endif
}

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

        token = strtok(NULL, ",");
        b.extended = (token != NULL && atoi(token) != 0) ? 1 : 0;

        token = strtok(NULL, ",");
        int copies = (token != NULL) ? atoi(token) : 1;
        b.total_copies = (copies > 0) ? copies : 1;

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
    fprintf(fp, "%d,%s,%s,%s,%d,%d,%d,%d,%d,%d\n",
            b->id, b->title, b->author, b->category,
            b->year, b->is_on_shelf, b->borrowed_by_id, b->days_borrowed,
            b->extended ? 1 : 0, book_total_copies(b));
    write_avl_inorder(fp, root->right);
}

int csv_save_books(const char *filename, AVLNode *avl_root) {
    char tmp_path[CSV_TMP_PATH_MAX];
    FILE *fp = csv_open_temp_file(filename, tmp_path, sizeof(tmp_path));
    if (fp == NULL) {
        return 0;
    }
    fprintf(fp, "id,title,author,category,year,is_on_shelf,borrowed_by_id,days_borrowed,extended,total_copies\n");
    write_avl_inorder(fp, avl_root);
    return csv_finish_temp_file(fp, tmp_path, filename);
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
    if (graph == NULL) {
        return 0;
    }
    char tmp_path[CSV_TMP_PATH_MAX];
    FILE *fp = csv_open_temp_file(filename, tmp_path, sizeof(tmp_path));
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
    return csv_finish_temp_file(fp, tmp_path, filename);
}

int csv_load_members(const char *filename, Member *members, int max_members) {
    if (members == NULL || max_members <= 0) {
        return 0;
    }
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        if (max_members < 2) {
            members[0].id = 0;
            strcpy(members[0].username, "admin");
            strcpy(members[0].password, "admin");
            members[0].role = ROLE_MAIN_ADMIN;
            return 1;
        }
        members[0].id = 0;
        strcpy(members[0].username, "admin");
        strcpy(members[0].password, "admin");
        members[0].role = ROLE_MAIN_ADMIN;

        members[1].id = 1;
        strcpy(members[1].username, "akin");
        strcpy(members[1].password, "1234");
        members[1].role = ROLE_MEMBER;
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
            int parsed_role = atoi(t4);
            if (parsed_role < ROLE_MEMBER) {
                parsed_role = ROLE_MEMBER;
            } else if (parsed_role > ROLE_MAIN_ADMIN) {
                parsed_role = ROLE_MAIN_ADMIN;
            }
            members[count].id = atoi(t1);
            strncpy(members[count].username, t2, MAX_USERNAME - 1);
            members[count].username[MAX_USERNAME - 1] = '\0';
            strncpy(members[count].password, t3, MAX_USERNAME - 1);
            members[count].password[MAX_USERNAME - 1] = '\0';
            members[count].role = parsed_role;
            count++;
        }
    }

    fclose(fp);
    return count;
}

int csv_save_members(const char *filename, const Member *members, int count) {
    if (members == NULL && count > 0) {
        return 0;
    }
    char tmp_path[CSV_TMP_PATH_MAX];
    FILE *fp = csv_open_temp_file(filename, tmp_path, sizeof(tmp_path));
    if (fp == NULL) {
        return 0;
    }
    fprintf(fp, "id,username,password,role\n");
    for (int i = 0; i < count; i++) {
        fprintf(fp, "%d,%s,%s,%d\n",
                members[i].id, members[i].username,
                members[i].password, members[i].role);
    }
    return csv_finish_temp_file(fp, tmp_path, filename);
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
    char tmp_path[CSV_TMP_PATH_MAX];
    FILE *fp = csv_open_temp_file(filename, tmp_path, sizeof(tmp_path));
    if (fp == NULL) {
        return 0;
    }
    fprintf(fp, "book_id,member_id\n");
    QueueNode *curr = queue->front;
    while (curr != NULL) {
        fprintf(fp, "%d,%d\n", curr->data.book_id, curr->data.member_id);
        curr = curr->next;
    }
    return csv_finish_temp_file(fp, tmp_path, filename);
}

int csv_load_history(const char *filename, ReadHistory *history, int max_history) {
    if (history == NULL || max_history <= 0) {
        return 0;
    }
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        return 0;
    }

    char line[512];
    int count = 0;
    int is_header = 1;

    while (fgets(line, sizeof(line), fp) != NULL && count < max_history) {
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
        char *t5 = strtok(NULL, ",");
        char *t6 = strtok(NULL, ",");
        char *t7 = strtok(NULL, ",");
        char *t8 = strtok(NULL, ",");
        char *t9 = strtok(NULL, ",");
        if (t1 == NULL || t2 == NULL || t3 == NULL || t4 == NULL ||
            t5 == NULL || t6 == NULL || t7 == NULL || t8 == NULL || t9 == NULL) {
            continue;
        }

        ReadHistory *h = &history[count];
        h->member_id = atoi(t1);
        strncpy(h->username, t2, MAX_USERNAME - 1);
        h->username[MAX_USERNAME - 1] = '\0';
        h->book_id = atoi(t3);
        strncpy(h->book_title, t4, MAX_TITLE - 1);
        h->book_title[MAX_TITLE - 1] = '\0';
        strncpy(h->book_author, t5, MAX_AUTHOR - 1);
        h->book_author[MAX_AUTHOR - 1] = '\0';
        h->days_held = atoi(t6);
        strncpy(h->return_date, t7, MAX_DATE - 1);
        h->return_date[MAX_DATE - 1] = '\0';
        h->fine_paid = atoi(t8);
        int rating = atoi(t9);
        if (rating < 0) {
            rating = 0;
        } else if (rating > 5) {
            rating = 5;
        }
        h->rating = rating;
        count++;
    }

    fclose(fp);
    return count;
}

int csv_save_history(const char *filename, const ReadHistory *history, int count) {
    if (history == NULL && count > 0) {
        return 0;
    }
    char tmp_path[CSV_TMP_PATH_MAX];
    FILE *fp = csv_open_temp_file(filename, tmp_path, sizeof(tmp_path));
    if (fp == NULL) {
        return 0;
    }
    fprintf(fp, "member_id,username,book_id,book_title,book_author,days_held,return_date,fine_paid,rating\n");
    for (int i = 0; i < count; i++) {
        fprintf(fp, "%d,%s,%d,%s,%s,%d,%s,%d,%d\n",
                history[i].member_id,
                history[i].username,
                history[i].book_id,
                history[i].book_title,
                history[i].book_author,
                history[i].days_held,
                history[i].return_date,
                history[i].fine_paid,
                history[i].rating);
    }
    return csv_finish_temp_file(fp, tmp_path, filename);
}

int csv_load_loans(const char *filename, ActiveLoan *loans, int max_loans, int *out_file_existed) {
    if (out_file_existed != NULL) {
        *out_file_existed = 0;
    }
    if (loans == NULL || max_loans <= 0) {
        return 0;
    }
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        return 0;
    }
    if (out_file_existed != NULL) {
        *out_file_existed = 1;
    }

    char line[256];
    int count = 0;
    int is_header = 1;

    while (fgets(line, sizeof(line), fp) != NULL && count < max_loans) {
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
        if (t1 == NULL || t2 == NULL || t3 == NULL) {
            continue;
        }

        int book_id = atoi(t1);
        int member_id = atoi(t2);
        int days = atoi(t3);
        int ext = (t4 != NULL && atoi(t4) != 0) ? 1 : 0;
        if (book_id <= 0 || member_id < 0) {
            continue;
        }
        if (days < 0) {
            days = 0;
        }
        if (loans_find_index(loans, count, book_id, member_id) != -1) {
            continue;
        }

        loans[count].book_id = book_id;
        loans[count].member_id = member_id;
        loans[count].days_borrowed = days;
        loans[count].extended = ext;
        count++;
    }

    fclose(fp);
    return count;
}

int csv_save_loans(const char *filename, const ActiveLoan *loans, int count) {
    if (loans == NULL && count > 0) {
        return 0;
    }
    char tmp_path[CSV_TMP_PATH_MAX];
    FILE *fp = csv_open_temp_file(filename, tmp_path, sizeof(tmp_path));
    if (fp == NULL) {
        return 0;
    }
    fprintf(fp, "book_id,member_id,days_borrowed,extended\n");
    for (int i = 0; i < count; i++) {
        fprintf(fp, "%d,%d,%d,%d\n",
                loans[i].book_id,
                loans[i].member_id,
                loans[i].days_borrowed,
                loans[i].extended ? 1 : 0);
    }
    return csv_finish_temp_file(fp, tmp_path, filename);
}

static int csv_cat_equals_nocase(const char *a, const char *b) {
    unsigned char ka[MAX_CATEGORY * 2];
    unsigned char kb[MAX_CATEGORY * 2];
    size_t la = trie_normalize_key(a, ka, sizeof(ka));
    size_t lb = trie_normalize_key(b, kb, sizeof(kb));
    if (la != lb) {
        return 0;
    }
    return (la == 0 || memcmp(ka, kb, la) == 0);
}

static int csv_add_unique_category(char categories[][MAX_CATEGORY], int *count, int max_categories, const char *name) {
    if (name == NULL || *count >= max_categories) {
        return 0;
    }
    while (*name != '\0' && isspace((unsigned char)*name)) {
        name++;
    }
    char clean[MAX_CATEGORY];
    strncpy(clean, name, MAX_CATEGORY - 1);
    clean[MAX_CATEGORY - 1] = '\0';
    size_t len = strlen(clean);
    while (len > 0 && isspace((unsigned char)clean[len - 1])) {
        clean[len - 1] = '\0';
        len--;
    }
    if (len == 0) {
        return 0;
    }
    for (int i = 0; i < *count; i++) {
        if (csv_cat_equals_nocase(categories[i], clean)) {
            return 0;
        }
    }
    strncpy(categories[*count], clean, MAX_CATEGORY - 1);
    categories[*count][MAX_CATEGORY - 1] = '\0';
    (*count)++;
    return 1;
}

static void csv_collect_avl_categories(AVLNode *root, char categories[][MAX_CATEGORY],
                                       int *count, int max_categories, int *added_any) {
    if (root == NULL) {
        return;
    }
    csv_collect_avl_categories(root->left, categories, count, max_categories, added_any);
    if (csv_add_unique_category(categories, count, max_categories, root->data.category)) {
        if (added_any != NULL) {
            *added_any = 1;
        }
    }
    csv_collect_avl_categories(root->right, categories, count, max_categories, added_any);
}

int csv_load_categories(const char *filename, char categories[][MAX_CATEGORY], int max_categories, AVLNode *avl_root) {
    if (categories == NULL || max_categories <= 0) {
        return 0;
    }
    int count = 0;
    int need_save = 0;

    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        static const char *defaults[5] = {"Roman", "Tarih", "Bilim", "Yazilim", "Felsefe"};
        for (int i = 0; i < 5; i++) {
            csv_add_unique_category(categories, &count, max_categories, defaults[i]);
        }
        need_save = 1;
    } else {
        char line[128];
        int is_header = 1;
        while (fgets(line, sizeof(line), fp) != NULL && count < max_categories) {
            trim_newline(line);
            if (line[0] == '\0') {
                continue;
            }
            if (is_header) {
                is_header = 0;
                if (csv_cat_equals_nocase(line, "category") || csv_cat_equals_nocase(line, "name")) {
                    continue;
                }
            }
            csv_add_unique_category(categories, &count, max_categories, line);
        }
        fclose(fp);
        if (count == 0) {
            static const char *defaults[5] = {"Roman", "Tarih", "Bilim", "Yazilim", "Felsefe"};
            for (int i = 0; i < 5; i++) {
                csv_add_unique_category(categories, &count, max_categories, defaults[i]);
            }
            need_save = 1;
        }
    }

    csv_collect_avl_categories(avl_root, categories, &count, max_categories, &need_save);
    if (need_save) {
        csv_save_categories(filename, (const char (*)[MAX_CATEGORY])categories, count);
    }
    return count;
}

int csv_save_categories(const char *filename, const char categories[][MAX_CATEGORY], int count) {
    if (categories == NULL && count > 0) {
        return 0;
    }
    char tmp_path[CSV_TMP_PATH_MAX];
    FILE *fp = csv_open_temp_file(filename, tmp_path, sizeof(tmp_path));
    if (fp == NULL) {
        return 0;
    }
    fprintf(fp, "category\n");
    for (int i = 0; i < count; i++) {
        fprintf(fp, "%s\n", categories[i]);
    }
    return csv_finish_temp_file(fp, tmp_path, filename);
}