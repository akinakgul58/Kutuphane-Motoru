#ifndef BOOK_H
#define BOOK_H

#include <stddef.h>

#define MAX_TITLE 128
#define MAX_AUTHOR 64
#define MAX_CATEGORY 32
#define MAX_USERNAME 32
#define MAX_DATE 16
#define MAX_HISTORY 512
#define MAX_LOANS 512
#define MAX_CATEGORIES 64

#define ROLE_MEMBER     0
#define ROLE_ADMIN      1
#define ROLE_MAIN_ADMIN 2

#define BASE_LOAN_DAYS    15
#define EXTEND_BONUS_DAYS 3
#define DAILY_FINE_TL     5

typedef struct {
    int id;
    char title[MAX_TITLE];
    char author[MAX_AUTHOR];
    char category[MAX_CATEGORY];
    int year;
    int is_on_shelf;
    int borrowed_by_id;
    int days_borrowed;
    int extended;
    int total_copies;
} Book;

typedef struct {
    int book_id;
    int member_id;
    int days_borrowed;
    int extended;
} ActiveLoan;

typedef struct {
    int id;
    char username[MAX_USERNAME];
    char password[MAX_USERNAME];
    int role;
} Member;

typedef struct {
    int member_id;
    char username[MAX_USERNAME];
    int book_id;
    char book_title[MAX_TITLE];
    char book_author[MAX_AUTHOR];
    int days_held;
    char return_date[MAX_DATE];
    int fine_paid;
    int rating;
} ReadHistory;

static inline int book_total_copies(const Book *b) {
    return (b != NULL && b->total_copies > 0) ? b->total_copies : 1;
}

static inline int loan_due_limit(const ActiveLoan *l) {
    return (l != NULL && l->extended) ? (BASE_LOAN_DAYS + EXTEND_BONUS_DAYS) : BASE_LOAN_DAYS;
}

static inline int loan_overdue_days(const ActiveLoan *l) {
    if (l == NULL) {
        return 0;
    }
    int limit = loan_due_limit(l);
    return (l->days_borrowed > limit) ? (l->days_borrowed - limit) : 0;
}

static inline int loan_fine_tl(const ActiveLoan *l) {
    return loan_overdue_days(l) * DAILY_FINE_TL;
}

static inline int loans_count_for_book(const ActiveLoan *loans, int loan_count, int book_id) {
    int cnt = 0;
    if (loans != NULL) {
        for (int i = 0; i < loan_count; i++) {
            if (loans[i].book_id == book_id) {
                cnt++;
            }
        }
    }
    return cnt;
}

static inline int loans_find_index(const ActiveLoan *loans, int loan_count, int book_id, int member_id) {
    if (loans != NULL) {
        for (int i = 0; i < loan_count; i++) {
            if (loans[i].book_id == book_id && loans[i].member_id == member_id) {
                return i;
            }
        }
    }
    return -1;
}

static inline int book_available_copies(const Book *b, const ActiveLoan *loans, int loan_count) {
    if (b == NULL) {
        return 0;
    }
    int total = book_total_copies(b);
    int borrowed = loans_count_for_book(loans, loan_count, b->id);
    return (total > borrowed) ? (total - borrowed) : 0;
}

static inline double book_rating_average(const ReadHistory *history, int history_count,
                                         int book_id, int *out_vote_count) {
    int sum = 0;
    int votes = 0;
    if (history != NULL && history_count > 0) {
        for (int i = 0; i < history_count; i++) {
            if (history[i].book_id == book_id &&
                history[i].rating >= 1 && history[i].rating <= 5) {
                sum += history[i].rating;
                votes++;
            }
        }
    }
    if (out_vote_count != NULL) {
        *out_vote_count = votes;
    }
    return (votes > 0) ? ((double)sum / (double)votes) : 0.0;
}

static inline int member_is_staff(const Member *m) {
    return (m != NULL && m->role >= ROLE_ADMIN);
}

static inline int member_is_main_admin(const Member *m) {
    return (m != NULL && m->role == ROLE_MAIN_ADMIN);
}

static inline const char *role_label(int role) {
    if (role == ROLE_MAIN_ADMIN) {
        return "Main Admin";
    }
    if (role == ROLE_ADMIN) {
        return "Admin";
    }
    return "Uye";
}

#endif