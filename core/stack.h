// stack.h — стек (команды на букву S).

#ifndef STACK_H
#define STACK_H

#include "common.h"

struct SNode {
    string value;
    SNode* next;  // элемент, который лежит ниже
};

class Stack {
public:
    Stack();
    ~Stack();

    void push(const string& value);  // положить наверх
    string pop();                    // снять верхний
    bool isEmpty() const;

    string print() const;
    string toText() const;  // для файла: от вершины ко дну
    void clear();

    string command(const string& cmd, const vector<string>& args);

private:
    SNode* top;  // верхний элемент
};

#endif
