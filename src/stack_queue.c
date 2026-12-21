#include <stdio.h>
#include <stdlib.h>
#include "stack_queue.h"

void stack_init(UndoStack *s) {
    s->top = NULL;
    s->size = 0;
}

int stack_is_empty(const UndoStack *s) {
    return s->top == NULL;
}

void stack_push(UndoStack *s, Book book) {
    StackNode *node = (StackNode *)malloc(sizeof(StackNode));
    if (node == NULL) {
        return;
    }
    node->data = book;
    node->next = s->top;
    s->top = node;
    s->size++;
}

int stack_pop(UndoStack *s, Book *out_book) {
    if (stack_is_empty(s)) {
        return 0;
    }
    StackNode *temp = s->top;
    if (out_book != NULL) {
        *out_book = temp->data;
    }
    s->top = temp->next;
    free(temp);
    s->size--;
    return 1;
}

void stack_free(UndoStack *s) {
    Book dummy;
    while (!stack_is_empty(s)) {
        stack_pop(s, &dummy);
    }
}

void queue_init(ResQueue *q) {
    q->front = NULL;
    q->rear = NULL;
    q->size = 0;
}

int queue_is_empty(const ResQueue *q) {
    return q->front == NULL;
}

void queue_enqueue(ResQueue *q, int book_id, int member_id) {
    QueueNode *node = (QueueNode *)malloc(sizeof(QueueNode));
    if (node == NULL) {
        return;
    }
    node->data.book_id = book_id;
    node->data.member_id = member_id;
    node->next = NULL;

    if (q->rear == NULL) {
        q->front = node;
        q->rear = node;
    } else {
        q->rear->next = node;
        q->rear = node;
    }
    q->size++;
}

int queue_dequeue(ResQueue *q, QueueItem *out_item) {
    if (queue_is_empty(q)) {
        return 0;
    }
    QueueNode *temp = q->front;
    if (out_item != NULL) {
        *out_item = temp->data;
    }
    q->front = temp->next;
    if (q->front == NULL) {
        q->rear = NULL;
    }
    free(temp);
    q->size--;
    return 1;
}

int queue_pop_book_waiter(ResQueue *q, int book_id, int *out_member_id) {
    QueueNode *curr = q->front;
    QueueNode *prev = NULL;

    while (curr != NULL) {
        if (curr->data.book_id == book_id) {
            if (out_member_id != NULL) {
                *out_member_id = curr->data.member_id;
            }
            if (prev == NULL) {
                q->front = curr->next;
            } else {
                prev->next = curr->next;
            }
            if (curr == q->rear) {
                q->rear = prev;
            }
            free(curr);
            q->size--;
            return 1;
        }
        prev = curr;
        curr = curr->next;
    }
    return 0;
}

int queue_has_member_for_book(const ResQueue *q, int book_id, int member_id) {
    if (q == NULL) {
        return 0;
    }
    QueueNode *curr = q->front;
    while (curr != NULL) {
        if (curr->data.book_id == book_id && curr->data.member_id == member_id) {
            return 1;
        }
        curr = curr->next;
    }
    return 0;
}

int queue_has_waiter_for_book(const ResQueue *q, int book_id) {
    if (q == NULL) {
        return 0;
    }
    const QueueNode *curr = q->front;
    while (curr != NULL) {
        if (curr->data.book_id == book_id) {
            return 1;
        }
        curr = curr->next;
    }
    return 0;
}

int queue_position_for_member_book(const ResQueue *q, int book_id, int member_id) {
    if (q == NULL) {
        return 0;
    }
    int pos = 0;
    const QueueNode *curr = q->front;
    while (curr != NULL) {
        if (curr->data.book_id == book_id) {
            pos++;
            if (curr->data.member_id == member_id) {
                return pos;
            }
        }
        curr = curr->next;
    }
    return 0;
}

int queue_remove_member_for_book(ResQueue *q, int book_id, int member_id) {
    if (q == NULL) {
        return 0;
    }
    QueueNode *curr = q->front;
    QueueNode *prev = NULL;
    while (curr != NULL) {
        if (curr->data.book_id == book_id && curr->data.member_id == member_id) {
            if (prev == NULL) {
                q->front = curr->next;
            } else {
                prev->next = curr->next;
            }
            if (curr == q->rear) {
                q->rear = prev;
            }
            free(curr);
            q->size--;
            return 1;
        }
        prev = curr;
        curr = curr->next;
    }
    return 0;
}

int queue_count_by_member(const ResQueue *q, int member_id) {
    if (q == NULL) {
        return 0;
    }
    int count = 0;
    const QueueNode *curr = q->front;
    while (curr != NULL) {
        if (curr->data.member_id == member_id) {
            count++;
        }
        curr = curr->next;
    }
    return count;
}

int queue_remove_by_member(ResQueue *q, int member_id) {
    if (q == NULL) {
        return 0;
    }
    int removed = 0;
    QueueNode *curr = q->front;
    QueueNode *prev = NULL;
    while (curr != NULL) {
        QueueNode *next = curr->next;
        if (curr->data.member_id == member_id) {
            if (prev == NULL) {
                q->front = next;
            } else {
                prev->next = next;
            }
            if (curr == q->rear) {
                q->rear = prev;
            }
            free(curr);
            q->size--;
            removed++;
        } else {
            prev = curr;
        }
        curr = next;
    }
    return removed;
}

void queue_print(const ResQueue *q) {
    if (queue_is_empty(q)) {
        printf("Bekleme kuyrugu su an bos.\n");
        return;
    }
    QueueNode *curr = q->front;
    int pos = 1;
    while (curr != NULL) {
        printf("  %d. Sira -> Kitap ID: %d | Bekleyen Uye ID: %d\n",
               pos++, curr->data.book_id, curr->data.member_id);
        curr = curr->next;
    }
}

void queue_print_for_member(const ResQueue *q, int member_id) {
    if (q == NULL || queue_is_empty(q)) {
        printf("Bekleme kuyrugunda kaydiniz bulunmamaktadir.\n");
        return;
    }
    const QueueNode *curr = q->front;
    int found = 0;
    while (curr != NULL) {
        if (curr->data.member_id == member_id) {
            int pos = queue_position_for_member_book(q, curr->data.book_id, member_id);
            printf("  Kitap ID: %d | Kuyruktaki Siraniz: %d. sira\n",
                   curr->data.book_id, pos);
            found++;
        }
        curr = curr->next;
    }
    if (found == 0) {
        printf("Bekleme kuyrugunda kaydiniz bulunmamaktadir.\n");
    }
}

void queue_free(ResQueue *q) {
    QueueItem dummy;
    while (!queue_is_empty(q)) {
        queue_dequeue(q, &dummy);
    }
}