#ifndef GRAPH_H
#define GRAPH_H

#include "avl.h"

typedef struct AdjNode {
    int dest_index;
    int weight;
    struct AdjNode *next;
} AdjNode;

typedef struct {
    int num_vertices;
    int max_vertices;
    int *book_ids;
    AdjNode **head;
} BookGraph;

BookGraph *graph_create(int initial_capacity);
int graph_find_vertex(const BookGraph *g, int book_id);
int graph_get_or_add_vertex(BookGraph *g, int book_id);
void graph_add_edge(BookGraph *g, int book_id_1, int book_id_2, int weight);
int graph_auto_connect_book(BookGraph *g, AVLNode *avl_root, const Book *new_book);
int graph_bfs_shortest_path(const BookGraph *g, int start_book_id, int end_book_id,
                            int *path_out, int max_len, int *path_len);
int graph_dijkstra_shortest_path(const BookGraph *g, int start_book_id, int end_book_id,
                                 int *path_out, int max_len, int *path_len);
int graph_bfs_shortest_path_active(const BookGraph *g, AVLNode *avl_root,
                                   int start_book_id, int end_book_id,
                                   int *path_out, int max_len, int *path_len);
int graph_dijkstra_shortest_path_active(const BookGraph *g, AVLNode *avl_root,
                                        int start_book_id, int end_book_id,
                                        int *path_out, int max_len, int *path_len);
void graph_print_recommendations(const BookGraph *g, int start_book_id, AVLNode *avl_root);
void graph_free(BookGraph *g);

#endif