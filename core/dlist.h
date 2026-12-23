// dlist.h — двусвязный список (команды на букву L).
#ifndef DLIST_H
#define DLIST_H

#include "common.h"

// Узел: значение + ссылка на СЛЕДУЮЩИЙ и на ПРЕДЫДУЩИЙ узел.
struct DNode {
    string value;
    DNode* next;
    DNode* prev;
};

class DList {
public:
    DList();
    ~DList();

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
    int find(const string& value) const;
    string get(int index) const;
    int getSize() const;
    string print() const;         // с начала:  1 <-> 2 <-> 3
    string printReverse() const;  // с конца:   3 <-> 2 <-> 1

    string toText() const;
    void clear();

    string command(const string& cmd, const vector<string>& args);

private:
    DNode* head;
    DNode* tail;
    int size;

    DNode* findNode(const string& value) const;
    void insertAfterNode(DNode* node, const string& value);
    string removeNode(DNode* node);
};

#endif
