#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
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
    int idx = graph_find_vertex(g, book_id);
    if (idx != -1) {
        return idx;
    }
    if (g->num_vertices >= g->max_vertices) {
        int new_cap = g->max_vertices * 2;
        int *new_ids = (int *)realloc(g->book_ids, sizeof(int) * (size_t)new_cap);
        AdjNode **new_head = (AdjNode **)realloc(g->head, sizeof(AdjNode *) * (size_t)new_cap);
        if (new_ids == NULL || new_head == NULL) {
            return -1;
        }
        for (int i = g->max_vertices; i < new_cap; i++) {
            new_head[i] = NULL;
        }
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

static int reconstruct_path(const BookGraph *g, const int *parent, int start, int end, int *path_out, int *path_len) {
    (void)start;
    int count = 0;
    int curr = end;
    while (curr != -1) {
        count++;
        curr = parent[curr];
    }
    if (path_out != NULL && path_len != NULL) {
        *path_len = count;
        curr = end;
        for (int i = count - 1; i >= 0; i--) {
            path_out[i] = g->book_ids[curr];
            curr = parent[curr];
        }
    }
    return count - 1;
}

int graph_bfs_shortest_path(const BookGraph *g, int start_book_id, int end_book_id, int *path_out, int *path_len) {
    int start = graph_find_vertex(g, start_book_id);
    int end = graph_find_vertex(g, end_book_id);
    if (start == -1 || end == -1) {
        return -1;
    }
    int n = g->num_vertices;
    int *visited = (int *)calloc((size_t)n, sizeof(int));
    int *parent = (int *)malloc(sizeof(int) * (size_t)n);
    int *queue = (int *)malloc(sizeof(int) * (size_t)n);
    if (visited == NULL || parent == NULL || queue == NULL) {
        free(visited);
        free(parent);
        free(queue);
        return -1;
    }
    for (int i = 0; i < n; i++) {
        parent[i] = -1;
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
            if (!visited[v]) {
                visited[v] = 1;
                parent[v] = u;
                queue[rear++] = v;
            }
            adj = adj->next;
        }
    }

    int hops = -1;
    if (found) {
        hops = reconstruct_path(g, parent, start, end, path_out, path_len);
    }

    free(visited);
    free(parent);
    free(queue);
    return hops;
}

int graph_dijkstra_shortest_path(const BookGraph *g, int start_book_id, int end_book_id, int *path_out, int *path_len) {
    int start = graph_find_vertex(g, start_book_id);
    int end = graph_find_vertex(g, end_book_id);
    if (start == -1 || end == -1) {
        return -1;
    }
    int n = g->num_vertices;
    int *dist = (int *)malloc(sizeof(int) * (size_t)n);
    int *visited = (int *)calloc((size_t)n, sizeof(int));
    int *parent = (int *)malloc(sizeof(int) * (size_t)n);
    if (dist == NULL || visited == NULL || parent == NULL) {
        free(dist);
        free(visited);
        free(parent);
        return -1;
    }

    for (int i = 0; i < n; i++) {
        dist[i] = INT_MAX;
        parent[i] = -1;
    }
    dist[start] = 0;

    for (int count = 0; count < n; count++) {
        int u = -1;
        int min_dist = INT_MAX;
        for (int i = 0; i < n; i++) {
            if (!visited[i] && dist[i] < min_dist) {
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
            if (!visited[v] && dist[u] != INT_MAX && dist[u] + adj->weight < dist[v]) {
                dist[v] = dist[u] + adj->weight;
                parent[v] = u;
            }
            adj = adj->next;
        }
    }

    int total_cost = -1;
    if (dist[end] != INT_MAX) {
        total_cost = dist[end];
        reconstruct_path(g, parent, start, end, path_out, path_len);
    }

    free(dist);
    free(visited);
    free(parent);
    return total_cost;
}

void graph_print_recommendations(const BookGraph *g, int start_book_id, AVLNode *avl_root) {
    int start = graph_find_vertex(g, start_book_id);
    if (start == -1) {
        printf("Bu kitap icin graf iliski kaydi bulunamadi.\n");
        return;
    }
    int n = g->num_vertices;
    int *dist = (int *)malloc(sizeof(int) * (size_t)n);
    int *visited = (int *)calloc((size_t)n, sizeof(int));
    if (dist == NULL || visited == NULL) {
        free(dist);
        free(visited);
        return;
    }
    for (int i = 0; i < n; i++) {
        dist[i] = INT_MAX;
    }
    dist[start] = 0;

    for (int count = 0; count < n; count++) {
        int u = -1;
        int min_dist = INT_MAX;
        for (int i = 0; i < n; i++) {
            if (!visited[i] && dist[i] < min_dist) {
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
            if (!visited[v] && dist[u] != INT_MAX && dist[u] + adj->weight < dist[v]) {
                dist[v] = dist[u] + adj->weight;
            }
            adj = adj->next;
        }
    }

    printf("Dijkstra En Yakin Kitap Onerileri (Dusuk maliyet = Guclu benzerlik):\n");
    int shown = 0;
    for (int target_cost = 1; target_cost <= 20 && shown < 5; target_cost++) {
        for (int i = 0; i < n && shown < 5; i++) {
            if (i != start && dist[i] == target_cost) {
                Book *b = avl_search(avl_root, g->book_ids[i]);
                if (b != NULL) {
                    printf("  - [Maliyet: %d] ID:%d | %s (%s - %s)\n",
                           dist[i], b->id, b->title, b->author, b->category);
                    shown++;
                }
            }
        }
    }
    if (shown == 0) {
        printf("  Baglantili baska kitap bulunamadi.\n");
    }

    free(dist);
    free(visited);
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