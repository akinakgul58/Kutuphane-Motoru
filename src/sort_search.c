#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "sort_search.h"

static int str_cmp_nocase(const char *a, const char *b) {
    while (*a != '\0' && *b != '\0') {
        int ca = tolower((unsigned char)*a);
        int cb = tolower((unsigned char)*b);
        if (ca != cb) {
            return ca - cb;
        }
        a++;
        b++;
    }
    return tolower((unsigned char)*a) - tolower((unsigned char)*b);
}

static void swap_books(Book **a, Book **b) {
    Book *temp = *a;
    *a = *b;
    *b = temp;
}

static void swap_loans(ActiveLoan *a, ActiveLoan *b) {
    ActiveLoan temp = *a;
    *a = *b;
    *b = temp;
}

static int cmp_book_overdue_desc(const Book *a, const Book *b) {
    if (a->days_borrowed != b->days_borrowed) {
        return (a->days_borrowed > b->days_borrowed) ? -1 : 1;
    }
    if (a->id != b->id) {
        return (a->id < b->id) ? -1 : 1;
    }
    return 0;
}

static int cmp_loan_overdue_desc(const ActiveLoan *a, const ActiveLoan *b) {
    int late_a = loan_overdue_days(a);
    int late_b = loan_overdue_days(b);
    if (late_a != late_b) {
        return (late_a > late_b) ? -1 : 1;
    }
    if (a->days_borrowed != b->days_borrowed) {
        return (a->days_borrowed > b->days_borrowed) ? -1 : 1;
    }
    if (a->book_id != b->book_id) {
        return (a->book_id < b->book_id) ? -1 : 1;
    }
    if (a->member_id != b->member_id) {
        return (a->member_id < b->member_id) ? -1 : 1;
    }
    return 0;
}

static int median_of_three_books(Book **arr, int low, int high) {
    int mid = low + (high - low) / 2;
    if (cmp_book_overdue_desc(arr[mid], arr[low]) < 0) {
        swap_books(&arr[low], &arr[mid]);
    }
    if (cmp_book_overdue_desc(arr[high], arr[low]) < 0) {
        swap_books(&arr[low], &arr[high]);
    }
    if (cmp_book_overdue_desc(arr[high], arr[mid]) < 0) {
        swap_books(&arr[mid], &arr[high]);
    }
    return mid;
}

static int median_of_three_loans(ActiveLoan *arr, int low, int high) {
    int mid = low + (high - low) / 2;
    if (cmp_loan_overdue_desc(&arr[mid], &arr[low]) < 0) {
        swap_loans(&arr[low], &arr[mid]);
    }
    if (cmp_loan_overdue_desc(&arr[high], &arr[low]) < 0) {
        swap_loans(&arr[low], &arr[high]);
    }
    if (cmp_loan_overdue_desc(&arr[high], &arr[mid]) < 0) {
        swap_loans(&arr[mid], &arr[high]);
    }
    return mid;
}

void quick_sort_by_overdue(Book **arr, int low, int high) {
    if (arr == NULL || low < 0) {
        return;
    }
    while (low < high) {
        int mid = median_of_three_books(arr, low, high);
        Book *pivot = arr[mid];
        int lt = low;
        int i = low;
        int gt = high;
        while (i <= gt) {
            int c = cmp_book_overdue_desc(arr[i], pivot);
            if (c < 0) {
                swap_books(&arr[lt], &arr[i]);
                lt++;
                i++;
            } else if (c > 0) {
                swap_books(&arr[i], &arr[gt]);
                gt--;
            } else {
                i++;
            }
        }
        if (lt - low < high - gt) {
            if (low < lt - 1) {
                quick_sort_by_overdue(arr, low, lt - 1);
            }
            low = gt + 1;
        } else {
            if (gt + 1 < high) {
                quick_sort_by_overdue(arr, gt + 1, high);
            }
            high = lt - 1;
        }
    }
}

void quick_sort_loans_by_overdue(ActiveLoan *arr, int low, int high) {
    if (arr == NULL || low < 0) {
        return;
    }
    while (low < high) {
        int mid = median_of_three_loans(arr, low, high);
        ActiveLoan pivot = arr[mid];
        int lt = low;
        int i = low;
        int gt = high;
        while (i <= gt) {
            int c = cmp_loan_overdue_desc(&arr[i], &pivot);
            if (c < 0) {
                swap_loans(&arr[lt], &arr[i]);
                lt++;
                i++;
            } else if (c > 0) {
                swap_loans(&arr[i], &arr[gt]);
                gt--;
            } else {
                i++;
            }
        }
        if (lt - low < high - gt) {
            if (low < lt - 1) {
                quick_sort_loans_by_overdue(arr, low, lt - 1);
            }
            low = gt + 1;
        } else {
            if (gt + 1 < high) {
                quick_sort_loans_by_overdue(arr, gt + 1, high);
            }
            high = lt - 1;
        }
    }
}

static void merge_title(Book **arr, int left, int mid, int right) {
    int n1 = mid - left + 1;
    int n2 = right - mid;

    Book **L = (Book **)malloc(sizeof(Book *) * (size_t)n1);
    Book **R = (Book **)malloc(sizeof(Book *) * (size_t)n2);
    if (L == NULL || R == NULL) {
        free(L);
        free(R);
        return;
    }

    for (int i = 0; i < n1; i++) {
        L[i] = arr[left + i];
    }
    for (int j = 0; j < n2; j++) {
        R[j] = arr[mid + 1 + j];
    }

    int i = 0;
    int j = 0;
    int k = left;
    while (i < n1 && j < n2) {
        if (str_cmp_nocase(L[i]->title, R[j]->title) <= 0) {
            arr[k++] = L[i++];
        } else {
            arr[k++] = R[j++];
        }
    }
    while (i < n1) {
        arr[k++] = L[i++];
    }
    while (j < n2) {
        arr[k++] = R[j++];
    }

    free(L);
    free(R);
}

void merge_sort_by_title(Book **arr, int left, int right) {
    if (left < right) {
        int mid = left + (right - left) / 2;
        merge_sort_by_title(arr, left, mid);
        merge_sort_by_title(arr, mid + 1, right);
        merge_title(arr, left, mid, right);
    }
}

static void merge_year(Book **arr, int left, int mid, int right) {
    int n1 = mid - left + 1;
    int n2 = right - mid;

    Book **L = (Book **)malloc(sizeof(Book *) * (size_t)n1);
    Book **R = (Book **)malloc(sizeof(Book *) * (size_t)n2);
    if (L == NULL || R == NULL) {
        free(L);
        free(R);
        return;
    }

    for (int i = 0; i < n1; i++) {
        L[i] = arr[left + i];
    }
    for (int j = 0; j < n2; j++) {
        R[j] = arr[mid + 1 + j];
    }

    int i = 0;
    int j = 0;
    int k = left;
    while (i < n1 && j < n2) {
        if (L[i]->year <= R[j]->year) {
            arr[k++] = L[i++];
        } else {
            arr[k++] = R[j++];
        }
    }
    while (i < n1) {
        arr[k++] = L[i++];
    }
    while (j < n2) {
        arr[k++] = R[j++];
    }

    free(L);
    free(R);
}

void merge_sort_by_year(Book **arr, int left, int right) {
    if (left < right) {
        int mid = left + (right - left) / 2;
        merge_sort_by_year(arr, left, mid);
        merge_sort_by_year(arr, mid + 1, right);
        merge_year(arr, left, mid, right);
    }
}

int binary_search_by_year(Book **arr, int n, int target_year) {
    int left = 0;
    int right = n - 1;
    int result = -1;
    while (left <= right) {
        int mid = left + (right - left) / 2;
        if (arr[mid]->year == target_year) {
            result = mid;
            right = mid - 1;
        } else if (arr[mid]->year < target_year) {
            left = mid + 1;
        } else {
            right = mid - 1;
        }
    }
    return result;
}

int binary_search_by_id(Book **arr, int n, int target_id) {
    int left = 0;
    int right = n - 1;
    while (left <= right) {
        int mid = left + (right - left) / 2;
        if (arr[mid]->id == target_id) {
            return mid;
        } else if (arr[mid]->id < target_id) {
            left = mid + 1;
        } else {
            right = mid - 1;
        }
    }
    return -1;
}