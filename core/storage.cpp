// storage.cpp — бинарная сериализация
#include "storage.h"
#include <cstdint>
#include <fstream>

//O(N), где N — общий размер всех слов. каждый байт записывается один раз

//записать число. нужна, потому что в бинарном файле нет пробелов и переводов строки
static void writeNumber(ofstream& file, uint32_t number) {
    file.write((const char*)&number, sizeof(number));
}

//прочитать число. она читает из бин файла числа, которые туда записала
static bool readNumber(ifstream& file, uint32_t& number) {
    file.read((char*)&number, sizeof(number)); //читает байта из файла прямо в память переменной number
    return bool(file);
}

//сохраняет всю базу в бинарный файл
void writeBinary(const string& fileName, const vector<vector<string>>& rows) {
    ofstream file(fileName, ios::binary);
    for (const vector<string>& row : rows) {
        writeNumber(file, uint32_t(row.size()));
        for (const string& word : row) {
            writeNumber(file, uint32_t(word.size()));
            file.write(word.data(), word.size());
        }
    }
}

// читает бинарный файл обратно в список строк со словами
vector<vector<string>> readBinary(const string& fileName) {
    vector<vector<string>> rows;
    ifstream file(fileName, ios::binary);
    uint32_t count = 0;
    while (readNumber(file, count)) {
        vector<string> row;
        for (uint32_t i = 0; i < count; i++) {
            uint32_t len = 0;
            if (!readNumber(file, len)) error("файл повреждён");
            string word(len, ' ');
            file.read(&word[0], len);
            if (!file) error("файл повреждён");
            row.push_back(word);
        }
        rows.push_back(row);
    }
    return rows;
}
