#ifndef BANK_OPERATION_H
#define BANK_OPERATION_H

#include "constants.h"

struct date {
    int day;
    int month;
    int year;
};

struct time {
    int hour;
    int minute;
    int second;
};

struct bank_operation {
    date date;
    time time;
    char type[MAX_STRING_SIZE];
    char account[MAX_STRING_SIZE];
    double sum;
    char purpose[MAX_STRING_SIZE];
};

#endif
