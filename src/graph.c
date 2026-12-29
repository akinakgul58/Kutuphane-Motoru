#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <ctype.h>
#include "graph.h"

BookGraph *graph_create(int initial_capacity) {
    BookGraph *g = (BookGraph *)malloc(sizeof(BookGraph));
    if (g == NULL) {
        return NULL;
    }
    g->num_vertices = 0;
    g->max_vertices = initial_capacity > 0 ? initial_capacity : 16;
    g->book_ids = (int *)malloc(sizeof(int) * (size_t)g->max_vertices);
    g->head = (AdjNode **)calloc((size_t)g->max_vertices, sizeof(AdjNode *));
    if (g->book_ids == NULL || g->head == NULL) {
        free(g->book_ids);
        free(g->head);
        free(g);
        return NULL;
    }
    return g;
}

int graph_find_vertex(const BookGraph *g, int book_id) {
    if (g == NULL) {
        return -1;
    }
    for (int i = 0; i < g->num_vertices; i++) {
        if (g->book_ids[i] == book_id) {
            return i;
        }
    }
    return -1;
}

int graph_get_or_add_vertex(BookGraph *g, int book_id) {
    if (g == NULL) {
        return -1;
    }
    int idx = graph_find_vertex(g, book_id);
    if (idx != -1) {
        return idx;
    }
    if (g->num_vertices >= g->max_vertices) {
        int new_cap = g->max_vertices * 2;
        int *new_ids = (int *)malloc(sizeof(int) * (size_t)new_cap);
        AdjNode **new_head = (AdjNode **)calloc((size_t)new_cap, sizeof(AdjNode *));
        if (new_ids == NULL || new_head == NULL) {
            free(new_ids);
            free(new_head);
            return -1;
        }
        for (int i = 0; i < g->num_vertices; i++) {
            new_ids[i] = g->book_ids[i];
            new_head[i] = g->head[i];
        }
        free(g->book_ids);
        free(g->head);
        g->book_ids = new_ids;
        g->head = new_head;
        g->max_vertices = new_cap;
    }
    idx = g->num_vertices;
    g->book_ids[idx] = book_id;
    g->head[idx] = NULL;
    g->num_vertices++;
    return idx;
}

static void graph_add_directed_edge(BookGraph *g, int u, int v, int weight) {
    AdjNode *curr = g->head[u];
    while (curr != NULL) {
        if (curr->dest_index == v) {
            curr->weight = weight;
            return;
        }
        curr = curr->next;
    }
    AdjNode *node = (AdjNode *)malloc(sizeof(AdjNode));
    if (node == NULL) {
        return;
    }
    node->dest_index = v;
    node->weight = weight;
    node->next = g->head[u];
    g->head[u] = node;
}

void graph_add_edge(BookGraph *g, int book_id_1, int book_id_2, int weight) {
    if (g == NULL || book_id_1 == book_id_2) {
        return;
    }
    int u = graph_get_or_add_vertex(g, book_id_1);
    int v = graph_get_or_add_vertex(g, book_id_2);
    if (u == -1 || v == -1) {
        return;
    }
    graph_add_directed_edge(g, u, v, weight);
    graph_add_directed_edge(g, v, u, weight);
}

static int graph_str_eq_nocase(const char *a, const char *b) {
    if (a == NULL || b == NULL) {
        return 0;
    }
    while (*a != '\0' && *b != '\0') {
        if (tolower((unsigned char)*a) != tolower((unsigned char)*b)) {
            return 0;
        }
        a++;
        b++;
    }
    return (*a == '\0' && *b == '\0');
}

static int graph_abs_diff(int a, int b) {
    return (a >= b) ? (a - b) : (b - a);
}

int graph_auto_connect_book(BookGraph *g, AVLNode *avl_root, const Book *new_book) {
    if (g == NULL || avl_root == NULL || new_book == NULL) {
        return 0;
    }
    int total = avl_count(avl_root);
    if (total <= 1) {
        return 0;
    }
    Book **books = (Book **)malloc(sizeof(Book *) * (size_t)total);
    if (books == NULL) {
        return 0;
    }
    int count = 0;
    avl_to_array(avl_root, books, &count);

    int chosen_id[2] = {-1, -1};
    int chosen_weight[2] = {0, 0};
    int chosen_cnt = 0;

    /* 1) Ayni yazar: en fazla 2 farkli kitap (agirlik 2), yayin yili en yakin tercih */
    while (chosen_cnt < 2 && new_book->author[0] != '\0') {
        int best_id = -1;
        int best_diff = INT_MAX;
        for (int i = 0; i < count; i++) {
            const Book *cand = books[i];
            if (cand == NULL || cand->id == new_book->id) {
                continue;
            }
            if ((chosen_cnt > 0 && cand->id == chosen_id[0]) ||
                avl_search(avl_root, cand->id) == NULL) {
                continue;
            }
            if (graph_str_eq_nocase(cand->author, new_book->author)) {
                int diff = graph_abs_diff(cand->year, new_book->year);
                if (best_id == -1 || diff < best_diff || (diff == best_diff && cand->id < best_id)) {
                    best_id = cand->id;
                    best_diff = diff;
                }
            }
        }
        if (best_id == -1) {
            break;
        }
        chosen_id[chosen_cnt] = best_id;
        chosen_weight[chosen_cnt] = 2;
        chosen_cnt++;
    }

    /* 2) Baglanti sayisi < 2 ise ayni kategori: yayin yili en yakin (agirlik 4) */
    while (chosen_cnt < 2 && new_book->category[0] != '\0') {
        int best_id = -1;
        int best_diff = INT_MAX;
        for (int i = 0; i < count; i++) {
            const Book *cand = books[i];
            if (cand == NULL || cand->id == new_book->id) {
                continue;
            }
            if ((chosen_cnt > 0 && cand->id == chosen_id[0]) ||
                avl_search(avl_root, cand->id) == NULL) {
                continue;
            }
            if (graph_str_eq_nocase(cand->category, new_book->category)) {
                int diff = graph_abs_diff(cand->year, new_book->year);
                if (best_id == -1 || diff < best_diff || (diff == best_diff && cand->id < best_id)) {
                    best_id = cand->id;
                    best_diff = diff;
                }
            }
        }
        if (best_id == -1) {
            break;
        }
        chosen_id[chosen_cnt] = best_id;
        chosen_weight[chosen_cnt] = 4;
        chosen_cnt++;
    }

    /* 3) Hic eslesme yoksa graf kopuk kalmasin diye yayin yili en yakin aktif kitaba bagla (agirlik 7) */
    if (chosen_cnt == 0) {
        int best_id = -1;
        int best_diff = INT_MAX;
        for (int i = 0; i < count; i++) {
            const Book *cand = books[i];
            if (cand == NULL || cand->id == new_book->id ||
                avl_search(avl_root, cand->id) == NULL) {
                continue;
            }
            int diff = graph_abs_diff(cand->year, new_book->year);
            if (best_id == -1 || diff < best_diff || (diff == best_diff && cand->id < best_id)) {
                best_id = cand->id;
                best_diff = diff;
            }
        }
        if (best_id != -1) {
            chosen_id[chosen_cnt] = best_id;
            chosen_weight[chosen_cnt] = 7;
            chosen_cnt++;
        }
    }

    for (int i = 0; i < chosen_cnt; i++) {
        graph_add_edge(g, new_book->id, chosen_id[i], chosen_weight[i]);
    }

    free(books);
    return chosen_cnt;
}

static int reconstruct_path(const BookGraph *g, const int *parent, int start, int end,
                            int *path_out, int max_len, int *path_len) {
    (void)start;
    int count = 0;
    int curr = end;
    while (curr != -1 && count <= g->num_vertices) {
        count++;
        curr = parent[curr];
    }
    if (path_len != NULL) {
        *path_len = 0;
    }
    if (path_out != NULL && path_len != NULL && max_len > 0 && count > 0) {
        if (count <= max_len) {
            *path_len = count;
            curr = end;
            for (int i = count - 1; i >= 0 && curr != -1; i--) {
                path_out[i] = g->book_ids[curr];
                curr = parent[curr];
            }
        } else {
            int skip = count - max_len;
            curr = end;
            for (int i = 0; i < skip && curr != -1; i++) {
                curr = parent[curr];
            }
            *path_len = max_len;
            for (int i = max_len - 1; i >= 0 && curr != -1; i--) {
                path_out[i] = g->book_ids[curr];
                curr = parent[curr];
            }
        }
    }
    return count - 1;
}

int graph_bfs_shortest_path_active(const BookGraph *g, AVLNode *avl_root,
                                   int start_book_id, int end_book_id,
                                   int *path_out, int max_len, int *path_len) {
    if (path_len != NULL) {
        *path_len = 0;
    }
    if (g == NULL) {
        return -1;
    }
    if (avl_root != NULL &&
        (avl_search(avl_root, start_book_id) == NULL || avl_search(avl_root, end_book_id) == NULL)) {
        return -1;
    }
    int start = graph_find_vertex(g, start_book_id);
    int end = graph_find_vertex(g, end_book_id);
    if (start == -1 || end == -1) {
        return -1;
    }
    int n = g->num_vertices;
    int *visited = (int *)calloc((size_t)n, sizeof(int));
    int *parent = (int *)malloc(sizeof(int) * (size_t)n);
    int *queue = (int *)malloc(sizeof(int) * (size_t)n);
    int *active = (avl_root != NULL) ? (int *)malloc(sizeof(int) * (size_t)n) : NULL;
    if (visited == NULL || parent == NULL || queue == NULL || (avl_root != NULL && active == NULL)) {
        free(visited);
        free(parent);
        free(queue);
        free(active);
        return -1;
    }
    for (int i = 0; i < n; i++) {
        parent[i] = -1;
        if (active != NULL) {
            active[i] = (avl_search(avl_root, g->book_ids[i]) != NULL) ? 1 : 0;
        }
    }

    int front = 0;
    int rear = 0;
    visited[start] = 1;
    queue[rear++] = start;

    int found = 0;
    while (front < rear) {
        int u = queue[front++];
        if (u == end) {
            found = 1;
            break;
        }
        AdjNode *adj = g->head[u];
        while (adj != NULL) {
            int v = adj->dest_index;
            if (!visited[v] && (active == NULL || active[v])) {
                visited[v] = 1;
                parent[v] = u;
                queue[rear++] = v;
            }
            adj = adj->next;
        }
    }

    int hops = -1;
    if (found) {
        hops = reconstruct_path(g, parent, start, end, path_out, max_len, path_len);
    }

    free(visited);
    free(parent);
    free(queue);
    free(active);
    return hops;
}

int graph_bfs_shortest_path(const BookGraph *g, int start_book_id, int end_book_id,
                            int *path_out, int max_len, int *path_len) {
    return graph_bfs_shortest_path_active(g, NULL, start_book_id, end_book_id,
                                          path_out, max_len, path_len);
}

int graph_dijkstra_shortest_path_active(const BookGraph *g, AVLNode *avl_root,
                                        int start_book_id, int end_book_id,
                                        int *path_out, int max_len, int *path_len) {
    if (path_len != NULL) {
        *path_len = 0;
    }
    if (g == NULL) {
        return -1;
    }
    if (avl_root != NULL &&
        (avl_search(avl_root, start_book_id) == NULL || avl_search(avl_root, end_book_id) == NULL)) {
        return -1;
    }
    int start = graph_find_vertex(g, start_book_id);
    int end = graph_find_vertex(g, end_book_id);
    if (start == -1 || end == -1) {
        return -1;
    }
    int n = g->num_vertices;
    int *dist = (int *)malloc(sizeof(int) * (size_t)n);
    int *visited = (int *)calloc((size_t)n, sizeof(int));
    int *parent = (int *)malloc(sizeof(int) * (size_t)n);
    int *active = (avl_root != NULL) ? (int *)malloc(sizeof(int) * (size_t)n) : NULL;
    if (dist == NULL || visited == NULL || parent == NULL || (avl_root != NULL && active == NULL)) {
        free(dist);
        free(visited);
        free(parent);
        free(active);
        return -1;
    }

    for (int i = 0; i < n; i++) {
        dist[i] = INT_MAX;
        parent[i] = -1;
        if (active != NULL) {
            active[i] = (avl_search(avl_root, g->book_ids[i]) != NULL) ? 1 : 0;
        }
    }
    dist[start] = 0;

    for (int count = 0; count < n; count++) {
        int u = -1;
        int min_dist = INT_MAX;
        for (int i = 0; i < n; i++) {
            if (!visited[i] && (active == NULL || active[i]) && dist[i] < min_dist) {
                min_dist = dist[i];
                u = i;
            }
        }
        if (u == -1 || u == end) {
            break;
        }
        visited[u] = 1;

        AdjNode *adj = g->head[u];
        while (adj != NULL) {
            int v = adj->dest_index;
            if (!visited[v] && (active == NULL || active[v]) &&
                adj->weight >= 0 && dist[u] <= INT_MAX - adj->weight &&
                dist[u] + adj->weight < dist[v]) {
                dist[v] = dist[u] + adj->weight;
                parent[v] = u;
            }
            adj = adj->next;
        }
    }

    int total_cost = -1;
    if (dist[end] != INT_MAX) {
        total_cost = dist[end];
        reconstruct_path(g, parent, start, end, path_out, max_len, path_len);
    }

    free(dist);
    free(visited);
    free(parent);
    free(active);
    return total_cost;
}

int graph_dijkstra_shortest_path(const BookGraph *g, int start_book_id, int end_book_id,
                                 int *path_out, int max_len, int *path_len) {
    return graph_dijkstra_shortest_path_active(g, NULL, start_book_id, end_book_id,
                                               path_out, max_len, path_len);
}

void graph_print_recommendations(const BookGraph *g, int start_book_id, AVLNode *avl_root) {
    if (g == NULL) {
        return;
    }
    if (avl_root != NULL && avl_search(avl_root, start_book_id) == NULL) {
        printf("ID:%d su an kutuphane katalogunda bulunmamaktadir (silinmis veya kayitsiz).\n", start_book_id);
        return;
    }
    int start = graph_find_vertex(g, start_book_id);
    if (start == -1) {
        printf("Bu kitap icin graf iliski kaydi bulunamadi.\n");
        return;
    }
    int n = g->num_vertices;
    int *dist = (int *)malloc(sizeof(int) * (size_t)n);
    int *visited = (int *)calloc((size_t)n, sizeof(int));
    int *active = (int *)malloc(sizeof(int) * (size_t)n);
    int *printed = (int *)calloc((size_t)n, sizeof(int));
    if (dist == NULL || visited == NULL || active == NULL || printed == NULL) {
        free(dist);
        free(visited);
        free(active);
        free(printed);
        return;
    }
    for (int i = 0; i < n; i++) {
        dist[i] = INT_MAX;
        active[i] = (avl_root == NULL || avl_search(avl_root, g->book_ids[i]) != NULL) ? 1 : 0;
    }
    dist[start] = 0;

    for (int count = 0; count < n; count++) {
        int u = -1;
        int min_dist = INT_MAX;
        for (int i = 0; i < n; i++) {
            if (!visited[i] && active[i] && dist[i] < min_dist) {
                min_dist = dist[i];
                u = i;
            }
        }
        if (u == -1) {
            break;
        }
        visited[u] = 1;
        AdjNode *adj = g->head[u];
        while (adj != NULL) {
            int v = adj->dest_index;
            if (!visited[v] && active[v] &&
                adj->weight >= 0 && dist[u] <= INT_MAX - adj->weight &&
                dist[u] + adj->weight < dist[v]) {
                dist[v] = dist[u] + adj->weight;
            }
            adj = adj->next;
        }
    }

    printf("Dijkstra En Yakin Kitap Onerileri (Dusuk maliyet = Guclu benzerlik):\n");
    int shown = 0;
    while (shown < 5) {
        int best = -1;
        int best_cost = INT_MAX;
        for (int i = 0; i < n; i++) {
            if (i != start && active[i] && !printed[i] && dist[i] < best_cost) {
                best_cost = dist[i];
                best = i;
            }
        }
        if (best == -1) {
            break;
        }
        printed[best] = 1;
        Book *b = avl_search(avl_root, g->book_ids[best]);
        if (b != NULL) {
            printf("  - [Maliyet: %d] ID:%d | %s (%s - %s)\n",
                   dist[best], b->id, b->title, b->author, b->category);
            shown++;
        }
    }
    if (shown == 0) {
        printf("  Baglantili baska kitap bulunamadi.\n");
    }

    free(dist);
    free(visited);
    free(active);
    free(printed);
}

void graph_free(BookGraph *g) {
    if (g == NULL) {
        return;
    }
    for (int i = 0; i < g->num_vertices; i++) {
        AdjNode *curr = g->head[i];
        while (curr != NULL) {
            AdjNode *next = curr->next;
            free(curr);
            curr = next;
        }
    }
    free(g->book_ids);
    free(g->head);
    free(g);
}