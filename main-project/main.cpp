#include <iostream>

#include <iomanip>
#include <cstring>

using namespace std;

#include "bank_operation.h"
#include "file_reader.h"
#include "constants.h"
#include "data_filter.h"
#include "data_sort.h"


void print_operation(bank_operation* item) {
    cout << setw(2) << setfill('0') << item->date.day << "."
        << setw(2) << setfill('0') << item->date.month << "."
        << setw(4) << setfill('0') << item->date.year << " "
        << setw(2) << setfill('0') << item->time.hour << ":"
        << setw(2) << setfill('0') << item->time.minute << ":"
        << setw(2) << setfill('0') << item->time.second << " | "
        << item->type << " | "
        << item->account << " | "
        << fixed << setprecision(2) << item->sum << " | "
        << item->purpose << endl;
}

int main() {
    setlocale(LC_ALL, "Russian");
    cout << "Лабораторная работа №8. GIT\n";
    cout << "Вариант №7. Банковские операции\n";
    cout << "Автор: Махлаёва Алина\n";
    cout << "Группа: XX\n\n";

    bank_operation* operations[MAX_FILE_ROWS_COUNT];
    int size = 0;

    try {
        read("data.txt", operations, size);

        int choice = 0;
        while (true) {
            cout << "\n=== МЕНЮ ===\n";
            cout << "1. Вывести все записи\n";
            cout << "2. Фильтр: приходные операции\n";
            cout << "3. Фильтр: операции за ноябрь 2021\n";
            cout << "4. Сортировка\n";
            cout << "0. Выход\n";
            cout << "Выбор: ";
            cin >> choice;
            if (choice == 0) break;

            if (choice == 1) {
                for (int i = 0; i < size; i++) print_operation(operations[i]);
            }
            else if (choice == 2 || choice == 3) {
                bank_operation** filtered = nullptr;
                int filtered_size = 0;
                if (choice == 2)
                    filtered = filter(operations, size, is_income, filtered_size);
                else
                    filtered = filter(operations, size, is_november_2021, filtered_size);
                for (int i = 0; i < filtered_size; i++) print_operation(filtered[i]);
                delete[] filtered;
            }
            else if (choice == 4) {
                cout << "Метод: 1 — выбором, 2 — быстрая: ";
                int sc; cin >> sc;
                cout << "Критерий: 1 — по назначению, 2 — по счёту/виду/сумме: ";
                int cc; cin >> cc;

                void (*sort_functions[2])(bank_operation * [], int, int(*)(bank_operation*, bank_operation*)) = {
                    selection_sort, quick_sort
                };
                int (*compare_functions[2])(bank_operation*, bank_operation*) = {
                    compare_by_purpose, compare_by_account_type_sum
                };

                if (sc >= 1 && sc <= 2 && cc >= 1 && cc <= 2) {
                    sort_functions[sc - 1](operations, size, compare_functions[cc - 1]);
                    cout << "Отсортировано.\n\n";
                    for (int i = 0; i < size; i++) {
                        print_operation(operations[i]);
                    }
                }
                else {
                    cout << "Неверный выбор\n";
                }
            }
        }

        for (int i = 0; i < size; i++) delete operations[i];
    }
    catch (const char* error) {
        cout << error << '\n';
    }
    return 0;
}