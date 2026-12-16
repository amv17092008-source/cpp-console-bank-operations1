#ifndef DATA_FILTER_H
#define DATA_FILTER_H

#include "bank_operation.h"

bank_operation** filter(
    bank_operation* array[],
    int size,
    bool (*check)(bank_operation* element),
    int& result_size
);

bool is_income(bank_operation* element);
bool is_november_2021(bank_operation* element);

#endif
