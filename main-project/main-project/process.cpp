#include "pch.h"
#include "processing.h"
#include <cstring>

double process(bank_operation* array[], int size) {
<<<<<<< HEAD
    return 0.0;
}
=======
    double balance = 0.0;
    for (int i = 0; i < size; i++) {
        if (strcmp(array[i]->type, "приход") == 0) {
            balance += array[i]->sum;
        }
        else if (strcmp(array[i]->type, "расход") == 0) {
            balance -= array[i]->sum;
        }
    }
    return balance;
}
>>>>>>> dev
