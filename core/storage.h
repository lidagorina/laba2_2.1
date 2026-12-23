// storage.h — бинарная сериализация (файл .bin)
#ifndef STORAGE_H
#define STORAGE_H

#include "common.h"

// Каждая строка базы — набор слов: ТИП имя элементы
// В файле: число слов, потом каждое слово как (длина, байты)
void writeBinary(const string& fileName, const vector<vector<string>>& rows);
vector<vector<string>> readBinary(const string& fileName);

#endif
