// array.h —  массив (команды на букву M).
#ifndef ARRAY_H
#define ARRAY_H

#include "common.h"

class Array {
public:
    Array();
    ~Array();

    void push(const string& value);               // добавить в конец
    void insert(int index, const string& value);  // добавить по индексу
    string get(int index) const;                  // получить по индексу
    void set(int index, const string& value);     // заменить по индексу
    string remove(int index);                     // удалить по индексу

    int getSize() const;
    int getCapacity() const;
    string print() const;   // для экрана:  [a, b, c]
    string toText() const;  // для файла:   a b c
    void clear();           // освободить память

    // Выполнить команду M
    string command(const string& cmd, const vector<string>& args);

private:
    string* data;  //  элементы
    int size;      // сколько элементов сейчас
    int capacity;  // сколько поместится без расширения

    void grow();
    void checkIndex(int index) const;
};

#endif
