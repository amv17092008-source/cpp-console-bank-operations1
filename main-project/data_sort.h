#ifndef DATA_SORT_H
#define DATA_SORT_H

#include "bank_operation.h"

void selection_sort(
    bank_operation* array[],
    int size,
    int (*compare)(bank_operation* a, bank_operation* b)
);

void quick_sort(
    bank_operation* array[],
    int size,
    int (*compare)(bank_operation* a, bank_operation* b)
);

int compare_by_purpose(bank_operation* a, bank_operation* b);
int compare_by_account_type_sum(bank_operation* a, bank_operation* b);

#endif
