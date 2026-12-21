#ifndef STACK_QUEUE_H
#define STACK_QUEUE_H

#include "book.h"

typedef struct StackNode {
    Book data;
    struct StackNode *next;
} StackNode;

typedef struct {
    StackNode *top;
    int size;
} UndoStack;

typedef struct QueueItem {
    int book_id;
    int member_id;
} QueueItem;

typedef struct QueueNode {
    QueueItem data;
    struct QueueNode *next;
} QueueNode;

typedef struct {
    QueueNode *front;
    QueueNode *rear;
    int size;
} ResQueue;

void stack_init(UndoStack *s);
int stack_is_empty(const UndoStack *s);
void stack_push(UndoStack *s, Book book);
int stack_pop(UndoStack *s, Book *out_book);
void stack_free(UndoStack *s);

void queue_init(ResQueue *q);
int queue_is_empty(const ResQueue *q);
void queue_enqueue(ResQueue *q, int book_id, int member_id);
int queue_dequeue(ResQueue *q, QueueItem *out_item);
int queue_pop_book_waiter(ResQueue *q, int book_id, int *out_member_id);
int queue_has_member_for_book(const ResQueue *q, int book_id, int member_id);
int queue_has_waiter_for_book(const ResQueue *q, int book_id);
int queue_position_for_member_book(const ResQueue *q, int book_id, int member_id);
int queue_remove_member_for_book(ResQueue *q, int book_id, int member_id);
int queue_count_by_member(const ResQueue *q, int member_id);
int queue_remove_by_member(ResQueue *q, int member_id);
void queue_print(const ResQueue *q);
void queue_print_for_member(const ResQueue *q, int member_id);
void queue_free(ResQueue *q);

#endif