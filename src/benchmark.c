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

static void bench_advance_off(size_t *off, int written, size_t out_size) {
    if (off == NULL || written <= 0 || *off >= out_size) {
        return;
    }
    size_t rem = out_size - *off;
    if ((size_t)written >= rem) {
        *off = out_size;
    } else {
        *off += (size_t)written;
    }
}

static void append_complexity_table(char *out, size_t out_size, size_t *off, const char *nl) {
    int w = snprintf(out + *off, out_size - *off,
        "==================== ZAMAN VE UZAY KARMASIKLIGI TABLOSU ====================%s"
        "%-22s | %-18s | %-13s | %-13s | %-16s%s"
        "--------------------------------------------------------------------------------------------%s"
        "%-22s | %-18s | %-13s | %-13s | %-16s%s"
        "%-22s | %-18s | %-13s | %-13s | %-16s%s"
        "%-22s | %-18s | %-13s | %-13s | %-16s%s"
        "%-22s | %-18s | %-13s | %-13s | %-16s%s"
        "%-22s | %-18s | %-13s | %-13s | %-16s%s"
        "%-22s | %-18s | %-13s | %-13s | %-16s%s"
        "%-22s | %-18s | %-13s | %-13s | %-16s%s"
        "%-22s | %-18s | %-13s | %-13s | %-16s%s"
        "%-22s | %-18s | %-13s | %-13s | %-16s%s"
        "============================================================================================%s",
        nl,
        "Veri Yapisi/Algoritma", "Operasyon", "Zaman (Ort.)", "Zaman (En K.)", "Uzay (Space)", nl,
        nl,
        "AVL Tree",            "Insert/Search/Del", "O(log n)",    "O(log n)",    "O(n)",             nl,
        "Trie (Prefix Tree)",  "Insert/PrefixSrch", "O(L)",        "O(L)",        "O(N * L * 256)",   nl,
        "Undo Stack (Linked)", "Push / Pop",        "O(1) / O(1)", "O(1) / O(1)", "O(k) (k=silinen)", nl,
        "FIFO Queue (Linked)", "Enqueue / Dequeue", "O(1) / O(1)", "O(1) / O(1)", "O(m) (m=bekleyen)",nl,
        "Graph (Adj. List)",   "BFS Shortest Path", "O(V + E)",    "O(V + E)",    "O(V + E)",         nl,
        "Graph (Adj. List)",   "Dijkstra Path",     "O(V^2)",      "O(V^2)",      "O(V + E)",         nl,
        "QuickSort (3-Way)",   "Sort Array",        "O(n log n)",  "O(n^2)",      "O(log n) stack",   nl,
        "MergeSort",           "Sort Array",        "O(n log n)",  "O(n log n)",  "O(n)",             nl,
        "Binary Search",       "Search Sorted Arr", "O(log n)",    "O(log n)",    "O(1)",             nl,
        nl);
    bench_advance_off(off, w, out_size);
}

static void run_single_size_benchmark(int n, char *out, size_t out_size, size_t *off, const char *nl) {
    AVLNode *avl = NULL;
    TrieNode *trie = trie_create_node();
    UndoStack stack;
    ResQueue queue;
    BookGraph *graph = graph_create(n);

    stack_init(&stack);
    queue_init(&queue);

    Book *raw = (Book *)calloc((size_t)n, sizeof(Book));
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
        raw[i].extended = 0;
        raw[i].total_copies = 1;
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
    graph_bfs_shortest_path(graph, 1, n, path, n, &plen);
    t1 = clock();
    double bfs_ms = ((double)(t1 - t0) / CLOCKS_PER_SEC) * 1000.0;

    t0 = clock();
    graph_dijkstra_shortest_path(graph, 1, n, path, n, &plen);
    t1 = clock();
    double dijkstra_ms = ((double)(t1 - t0) / CLOCKS_PER_SEC) * 1000.0;

    if (*off < out_size) {
        int w = snprintf(out + *off, out_size - *off,
            "%-6d | %-8.3f | %-8.3f | %-8.3f | %-8.3f | %-8.3f | %-8.3f | %-8.3f | %-8.3f | %-8.3f%s",
            n, avl_ins_ms, avl_srch_ms, trie_ins_ms, qsort_ms, msort_ms, bsearch_ms, sq_ms, bfs_ms, dijkstra_ms, nl);
        bench_advance_off(off, w, out_size);
    }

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

static void append_performance_benchmarks(char *out, size_t out_size, size_t *off, const char *nl) {
    if (*off < out_size) {
        int w = snprintf(out + *off, out_size - *off,
            "==================== PERFORMANS OLCUMLERI (milisaniye) ====================%s"
            "%-6s | %-8s | %-8s | %-8s | %-8s | %-8s | %-8s | %-8s | %-8s | %-8s%s"
            "---------------------------------------------------------------------------------------------------%s",
            nl,
            "N", "AVL_Ins", "AVL_Srch", "Trie_Ins", "QSort", "MergeSrt", "BinSrch", "Stk+Que", "BFS", "Dijkstra", nl,
            nl);
        bench_advance_off(off, w, out_size);
    }
    run_single_size_benchmark(100, out, out_size, off, nl);
    run_single_size_benchmark(500, out, out_size, off, nl);
    run_single_size_benchmark(1000, out, out_size, off, nl);
    if (*off < out_size) {
        int w = snprintf(out + *off, out_size - *off,
            "===================================================================================================%s",
            nl);
        bench_advance_off(off, w, out_size);
    }
}

void benchmark_format_complexity_table(char *out, size_t out_size, int use_crlf) {
    if (out == NULL || out_size == 0) {
        return;
    }
    out[0] = '\0';
    size_t off = 0;
    append_complexity_table(out, out_size, &off, use_crlf ? "\r\n" : "\n");
}

void benchmark_format_performance_report(char *out, size_t out_size, int use_crlf) {
    if (out == NULL || out_size == 0) {
        return;
    }
    out[0] = '\0';
    size_t off = 0;
    append_performance_benchmarks(out, out_size, &off, use_crlf ? "\r\n" : "\n");
}

void benchmark_format_full_report(char *out, size_t out_size, int use_crlf) {
    if (out == NULL || out_size == 0) {
        return;
    }
    const char *nl = use_crlf ? "\r\n" : "\n";
    out[0] = '\0';
    size_t off = 0;
    append_complexity_table(out, out_size, &off, nl);
    if (off < out_size) {
        int w = snprintf(out + off, out_size - off, "%s", nl);
        bench_advance_off(&off, w, out_size);
    }
    append_performance_benchmarks(out, out_size, &off, nl);
}

void print_complexity_table(void) {
    char buf[4096];
    benchmark_format_complexity_table(buf, sizeof(buf), 0);
    printf("\n%s", buf);
}

void run_performance_benchmarks(void) {
    char buf[4096];
    benchmark_format_performance_report(buf, sizeof(buf), 0);
    printf("\n%s", buf);
}