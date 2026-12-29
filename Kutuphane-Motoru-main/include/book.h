#ifndef BOOK_H
#define BOOK_H

#define MAX_TITLE 128
#define MAX_AUTHOR 64
#define MAX_CATEGORY 32
#define MAX_USERNAME 32

typedef struct {
    int id;
    char title[MAX_TITLE];
    char author[MAX_AUTHOR];
    char category[MAX_CATEGORY];
    int year;
    int is_on_shelf;
    int borrowed_by_id;
    int days_borrowed;
} Book;

typedef struct {
    int id;
    char username[MAX_USERNAME];
    char password[MAX_USERNAME];
    int is_admin;
} Member;

#endif