#ifndef SORT_SEARCH_H
#define SORT_SEARCH_H

#include "book.h"

void quick_sort_by_overdue(Book **arr, int low, int high);
void quick_sort_loans_by_overdue(ActiveLoan *arr, int low, int high);
void merge_sort_by_title(Book **arr, int left, int right);
void merge_sort_by_year(Book **arr, int left, int right);
int binary_search_by_year(Book **arr, int n, int target_year);
int binary_search_by_id(Book **arr, int n, int target_id);

#endif