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

static int partition_overdue(Book **arr, int low, int high) {
    Book *pivot = arr[high];
    int i = low - 1;
    for (int j = low; j < high; j++) {
        if (arr[j]->days_borrowed > pivot->days_borrowed ||
            (arr[j]->days_borrowed == pivot->days_borrowed && arr[j]->id < pivot->id)) {
            i++;
            swap_books(&arr[i], &arr[j]);
        }
    }
    swap_books(&arr[i + 1], &arr[high]);
    return i + 1;
}

void quick_sort_by_overdue(Book **arr, int low, int high) {
    if (low < high) {
        int pi = partition_overdue(arr, low, high);
        quick_sort_by_overdue(arr, low, pi - 1);
        quick_sort_by_overdue(arr, pi + 1, high);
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