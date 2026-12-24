#ifndef QUEUE_H
#define QUEUE_H

#include "common.h"

struct QNode {
    string value;
    QNode* next;
};

class Queue {
public:
    Queue();
    ~Queue();

    void push(const string& value);
    string pop();
    bool isEmpty() const;

    string print() const;
    string toText() const;
    void clear();

    string command(const string& cmd, const vector<string>& args);

private:
    QNode* head;
    QNode* tail;
};

#endif
