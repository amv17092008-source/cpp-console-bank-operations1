#include "data_filter.h"
#include <cstring>

bank_operation** filter(
    bank_operation* array[],
    int size,
    bool (*check)(bank_operation* element),
    int& result_size
) {
    bank_operation** result = new bank_operation*[size];
    result_size = 0;
    for (int i = 0; i < size; i++) {
        if (check(array[i])) {
            result[result_size++] = array[i];
        }
    }
    return result;
}

// 1. Приходные операции
bool is_income(bank_operation* element) {
    return strcmp(element->type, "приход") == 0;
}

// 2. Операции за ноябрь 2021 года
bool is_november_2021(bank_operation* element) {
    return element->date.month == 11 && element->date.year == 2021;
}
