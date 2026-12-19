#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "benchmark.h"
#include "avl.h"
#include "trie.h"
#include "stack_queue.h"
#include "graph.h"
#include "sort_search.h"

void print_complexity_table(void) {
    printf("\n==================== ZAMAN VE UZAY KARMASIKLIGI TABLOSU ====================\n");
    printf("%-22s | %-18s | %-18s | %-16s\n", "Veri Yapisi/Algoritma", "Operasyon", "Zaman (Ortalama)", "Uzay (Space)");
    printf("----------------------------------------------------------------------------\n");
    printf("%-22s | %-18s | %-18s | %-16s\n", "AVL Tree", "Insert/Search/Del", "O(log n)", "O(n)");
    printf("%-22s | %-18s | %-18s | %-16s\n", "Trie (Prefix Tree)", "Insert/PrefixSrch", "O(L) (L=uzunluk)", "O(N * L * 256)");
    printf("%-22s | %-18s | %-18s | %-16s\n", "Undo Stack (Linked)", "Push / Pop", "O(1) / O(1)", "O(k) (k=silinen)");
    printf("%-22s | %-18s | %-18s | %-16s\n", "FIFO Queue (Linked)", "Enqueue / Dequeue", "O(1) / O(1)", "O(m) (m=bekleyen)");
    printf("%-22s | %-18s | %-18s | %-16s\n", "Graph (Adj. List)", "BFS Shortest Path", "O(V + E)", "O(V + E)");
    printf("%-22s | %-18s | %-18s | %-16s\n", "Graph (Adj. List)", "Dijkstra Path", "O(V^2)", "O(V + E)");
    printf("%-22s | %-18s | %-18s | %-16s\n", "QuickSort", "Sort Array", "O(n log n)", "O(log n) stack");
    printf("%-22s | %-18s | %-18s | %-16s\n", "MergeSort", "Sort Array", "O(n log n)", "O(n)");
    printf("%-22s | %-18s | %-18s | %-16s\n", "Binary Search", "Search Sorted Arr", "O(log n)", "O(1)");
    printf("============================================================================\n");
}

static void run_single_size_benchmark(int n) {
    AVLNode *avl = NULL;
    TrieNode *trie = trie_create_node();
    UndoStack stack;
    ResQueue queue;
    BookGraph *graph = graph_create(n);

    stack_init(&stack);
    queue_init(&queue);

    Book *raw = (Book *)malloc(sizeof(Book) * (size_t)n);
    if (raw == NULL || trie == NULL || graph == NULL) {
        free(raw);
        if (graph != NULL) {
            graph_free(graph);
        }
        if (trie != NULL) {
            trie_free(trie);
        }
        return;
    }

    for (int i = 0; i < n; i++) {
        raw[i].id = i + 1;
        snprintf(raw[i].title, MAX_TITLE, "BookTitle_%d", (i * 7) % n);
        snprintf(raw[i].author, MAX_AUTHOR, "Author_%d", i % 50);
        snprintf(raw[i].category, MAX_CATEGORY, "Category_%d", i % 5);
        raw[i].year = 1950 + (i % 75);
        raw[i].is_on_shelf = 1;
        raw[i].borrowed_by_id = -1;
        raw[i].days_borrowed = i % 30;
    }

    clock_t t0 = clock();
    for (int i = 0; i < n; i++) {
        int ins = 0;
        avl = avl_insert(avl, raw[i], &ins);
    }
    clock_t t1 = clock();
    double avl_ins_ms = ((double)(t1 - t0) / CLOCKS_PER_SEC) * 1000.0;

    t0 = clock();
    for (int i = 0; i < n; i++) {
        avl_search(avl, (i % n) + 1);
    }
    t1 = clock();
    double avl_srch_ms = ((double)(t1 - t0) / CLOCKS_PER_SEC) * 1000.0;

    t0 = clock();
    for (int i = 0; i < n; i++) {
        trie_insert(trie, raw[i].title, raw[i].id);
    }
    t1 = clock();
    double trie_ins_ms = ((double)(t1 - t0) / CLOCKS_PER_SEC) * 1000.0;

    int count = avl_count(avl);
    Book **arr1 = (Book **)malloc(sizeof(Book *) * (size_t)count);
    Book **arr2 = (Book **)malloc(sizeof(Book *) * (size_t)count);
    if (arr1 == NULL || arr2 == NULL) {
        free(arr1);
        free(arr2);
        free(raw);
        stack_free(&stack);
        queue_free(&queue);
        graph_free(graph);
        trie_free(trie);
        avl_free(avl);
        return;
    }

    int idx = 0;
    avl_to_array(avl, arr1, &idx);
    memcpy(arr2, arr1, sizeof(Book *) * (size_t)count);

    t0 = clock();
    quick_sort_by_overdue(arr1, 0, count - 1);
    t1 = clock();
    double qsort_ms = ((double)(t1 - t0) / CLOCKS_PER_SEC) * 1000.0;

    t0 = clock();
    merge_sort_by_year(arr2, 0, count - 1);
    t1 = clock();
    double msort_ms = ((double)(t1 - t0) / CLOCKS_PER_SEC) * 1000.0;

    t0 = clock();
    for (int i = 0; i < 1000; i++) {
        binary_search_by_year(arr2, count, 1950 + (i % 75));
    }
    t1 = clock();
    double bsearch_ms = ((double)(t1 - t0) / CLOCKS_PER_SEC) * 1000.0;

    t0 = clock();
    for (int i = 0; i < n; i++) {
        stack_push(&stack, raw[i]);
        queue_enqueue(&queue, raw[i].id, i);
    }
    for (int i = 0; i < n; i++) {
        Book b_out;
        QueueItem q_out;
        stack_pop(&stack, &b_out);
        queue_dequeue(&queue, &q_out);
    }
    t1 = clock();
    double sq_ms = ((double)(t1 - t0) / CLOCKS_PER_SEC) * 1000.0;

    for (int i = 1; i < n; i++) {
        graph_add_edge(graph, i, i + 1, (i % 5) + 1);
    }
    int *path = (int *)malloc(sizeof(int) * (size_t)n);
    if (path == NULL) {
        free(arr1);
        free(arr2);
        free(raw);
        stack_free(&stack);
        queue_free(&queue);
        graph_free(graph);
        trie_free(trie);
        avl_free(avl);
        return;
    }
    int plen = 0;

    t0 = clock();
    graph_bfs_shortest_path(graph, 1, n, path, &plen);
    t1 = clock();
    double bfs_ms = ((double)(t1 - t0) / CLOCKS_PER_SEC) * 1000.0;

    t0 = clock();
    graph_dijkstra_shortest_path(graph, 1, n, path, &plen);
    t1 = clock();
    double dijkstra_ms = ((double)(t1 - t0) / CLOCKS_PER_SEC) * 1000.0;

    printf("%-6d | %-8.3f | %-8.3f | %-8.3f | %-8.3f | %-8.3f | %-8.3f | %-8.3f | %-8.3f | %-8.3f\n",
           n, avl_ins_ms, avl_srch_ms, trie_ins_ms, qsort_ms, msort_ms, bsearch_ms, sq_ms, bfs_ms, dijkstra_ms);

    free(path);
    free(arr1);
    free(arr2);
    free(raw);
    stack_free(&stack);
    queue_free(&queue);
    graph_free(graph);
    trie_free(trie);
    avl_free(avl);
}

void run_performance_benchmarks(void) {
    printf("\n==================== PERFORMANS OLCUMLERI (milisaniye) ====================\n");
    printf("%-6s | %-8s | %-8s | %-8s | %-8s | %-8s | %-8s | %-8s | %-8s | %-8s\n",
           "N", "AVL_Ins", "AVL_Srch", "Trie_Ins", "QSort", "MergeSrt", "BinSrch", "Stk+Que", "BFS", "Dijkstra");
    printf("---------------------------------------------------------------------------------------------------\n");
    run_single_size_benchmark(100);
    run_single_size_benchmark(500);
    run_single_size_benchmark(1000);
    printf("===================================================================================================\n");
}