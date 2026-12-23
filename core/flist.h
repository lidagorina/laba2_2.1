// flist.h — односвязный список (команды на букву F).
#ifndef FLIST_H
#define FLIST_H

#include "common.h"

// Узел: значение + ссылка на след узел
struct FNode {
    string value;
    FNode* next;
};

class FList {
public:
    FList();
    ~FList();

    // Добавление (4 способа)
    void pushHead(const string& value);
    void pushTail(const string& value);
    void insertBefore(const string& target, const string& value);
    void insertAfter(const string& target, const string& value);

    // Удаление (4 способа + по значению)
    string delHead();
    string delTail();
    string delBefore(const string& target);
    string delAfter(const string& target);
    string delValue(const string& value);

    // Поиск и чтение
    int find(const string& value) const;  // номер
    string get(int index) const;          // по номеру
    int getSize() const;
    string print() const;                 // с начала:  A -> B -> C
    string printReverse() const;          // с конца:   C -> B -> A

    string toText() const;  // для файла
    void clear();           // освободить память

    string command(const string& cmd, const vector<string>& args);

private:
    FNode* head;  // первый узел
    FNode* tail;  // последний узел
    int size;     // для проверки индекса без обхода

    FNode* findNode(const string& value) const;
    FNode* prevOf(FNode* node) const;
    void insertAfterNode(FNode* node, const string& value);
    string removeNode(FNode* node);
};

#endif
