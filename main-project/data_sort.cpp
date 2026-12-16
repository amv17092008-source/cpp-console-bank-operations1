#include "data_sort.h"
#include <cstring>

// 1. По возрастанию назначения платежа
int compare_by_purpose(bank_operation* a, bank_operation* b) {
    return strcmp(a->purpose, b->purpose);
}

// 2. По возрастанию счёта, затем по возрастанию вида, затем по убыванию суммы
int compare_by_account_type_sum(bank_operation* a, bank_operation* b) {
    int acc_cmp = strcmp(a->account, b->account);
    if (acc_cmp != 0) return acc_cmp;

    int type_cmp = strcmp(a->type, b->type);
    if (type_cmp != 0) return type_cmp;

    if (a->sum > b->sum) return -1;
    if (a->sum < b->sum) return 1;
    return 0;
}

// Сортировка выбором
void selection_sort(
    bank_operation* array[],
    int size,
    int (*compare)(bank_operation* a, bank_operation* b)
) {
    for (int i = 0; i < size - 1; i++) {
        int min_idx = i;
        for (int j = i + 1; j < size; j++) {
            if (compare(array[j], array[min_idx]) < 0) {
                min_idx = j;
            }
        }
        if (min_idx != i) {
            bank_operation* tmp = array[i];
            array[i] = array[min_idx];
            array[min_idx] = tmp;
        }
    }
}

// Быстрая сортировка
void quick_sort_recursive(
    bank_operation* array[],
    int left,
    int right,
    int (*compare)(bank_operation* a, bank_operation* b)
) {
    if (left >= right) return;
    int pivot_idx = (left + right) / 2;
    bank_operation* pivot = array[pivot_idx];
    int i = left, j = right;

    while (i <= j) {
        while (compare(array[i], pivot) < 0) i++;
        while (compare(array[j], pivot) > 0) j--;
        if (i <= j) {
            bank_operation* tmp = array[i];
            array[i] = array[j];
            array[j] = tmp;
            i++;
            j--;
        }
    }
    if (left < j) quick_sort_recursive(array, left, j, compare);
    if (i < right) quick_sort_recursive(array, i, right, compare);
}

void quick_sort(
    bank_operation* array[],
    int size,
    int (*compare)(bank_operation* a, bank_operation* b)
) {
    if (size > 0) {
        quick_sort_recursive(array, 0, size - 1, compare);
    }
}
