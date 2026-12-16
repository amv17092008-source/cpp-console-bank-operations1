#include <iostream>
#include <iomanip>

using namespace std;

#include "bank_operation.h"
#include "file_reader.h"
#include "constants.h"

int main()
{
    setlocale(LC_ALL, "Russian");
    cout << "Лабораторная работа №8. GIT\n";
    cout << "Вариант №7. Банковские операции\n";
    cout << "Автор: Махлаёва Алина\n";
    cout << "Группа: XX\n\n";

    bank_operation* operations[MAX_FILE_ROWS_COUNT];
    int size;

    try {
        read("data.txt", operations, size);
        cout << "****** Банковские операции ******\n\n";
        for (int i = 0; i < size; i++) {
            cout << "Дата: " << setw(2) << setfill('0') << operations[i]->date.day << "."
                 << setw(2) << setfill('0') << operations[i]->date.month << "."
                 << setw(4) << setfill('0') << operations[i]->date.year << " "
                 << setw(2) << setfill('0') << operations[i]->time.hour << ":"
                 << setw(2) << setfill('0') << operations[i]->time.minute << ":"
                 << setw(2) << setfill('0') << operations[i]->time.second << "\n";
            cout << "Вид: " << operations[i]->type << "\n";
            cout << "Счёт: " << operations[i]->account << "\n";
            cout << "Сумма: " << fixed << setprecision(2) << operations[i]->sum << "\n";
            cout << "Назначение: " << operations[i]->purpose << "\n\n";
        }
        for (int i = 0; i < size; i++) delete operations[i];
    }
    catch (const char* error) {
        cout << error << '\n';
    }
    return 0;
}#include <iostream>

using namespace std;

int main()
{
    setlocale(LC_ALL, "Russian");
    cout << "Лабораторная работа №8. GIT\n";
    cout << "Вариант №7. Банковские операции\n";
    cout << "Автор: Махлаёва Алина\n";
    return 0;
}
