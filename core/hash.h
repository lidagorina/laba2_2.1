#ifndef HASH_H
#define HASH_H

#include "common.h"

struct HNode {
    string key; // по нему ищем элемент
    string value; // то, что хранится под этим ключом
    HNode* next = nullptr;
};

class Hash {
public:
    Hash();
    ~Hash();

    void set(const string& key, const string& value);  // добавить/заменить
    string get(const string& key) const;               // получить по ключу
    bool contains(const string& key) const;            // есть ли ключ
    string remove(const string& key);                  // удалить по ключу
    int getSize() const;                               // число элементов
    int getCapacity() const;                           // число корзин

    string print() const;   // для экрана:  {a: 1, b: 2}
    string toText() const;  // для файла:   a 1 b 2
    void clear();           // освободить память

    string command(const string& cmd, const vector<string>& args);

private:
    HNode** buckets; // массив корзин
    int capacity; // сколько корзин
    int size; // сколько пар хранится

    void rehash();
    HNode* findNode(const string& key) const;
};

#endif
