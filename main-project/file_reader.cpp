#include "file_reader.h"
#include "constants.h"

#include <fstream>
#include <cstring>
#include <cstdlib>

date convert_date(char* str) {
    date result;
    char* context = NULL;
    char* token = strtok_s(str, ".", &context);
    result.day = atoi(token);
    token = strtok_s(NULL, ".", &context);
    result.month = atoi(token);
    token = strtok_s(NULL, ".", &context);
    result.year = atoi(token);
    return result;
}

time convert_time(char* str) {
    time result;
    char* context = NULL;
    char* token = strtok_s(str, ":", &context);
    result.hour = atoi(token);
    token = strtok_s(NULL, ":", &context);
    result.minute = atoi(token);
    token = strtok_s(NULL, ":", &context);
    result.second = atoi(token);
    return result;
}

void read(const char* file_name, bank_operation* array[], int& size) {
    std::ifstream file(file_name);
    if (file.is_open()) {
        size = 0;
        char tmp_buffer[MAX_STRING_SIZE];
        while (!file.eof()) {
            bank_operation* item = new bank_operation;
            file >> tmp_buffer;
            item->date = convert_date(tmp_buffer);
            file >> tmp_buffer;
            item->time = convert_time(tmp_buffer);
            file >> item->type;
            file >> item->account;
            file >> item->sum;
            file.read(tmp_buffer, 1);
            file.getline(item->purpose, MAX_STRING_SIZE);
            array[size++] = item;
        }
        file.close();
    } else {
        throw "Ошибка открытия файла";
    }
}
