// queue.h — очередь (команды на букву Q).
// «Первым пришёл — первым ушёл»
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

    void push(const string& value);  // встать в конец
    string pop();                    // забрать первого
    bool isEmpty() const;

    string print() const;
    string toText() const;  // для файла: от начала к концу
    void clear();

    string command(const string& cmd, const vector<string>& args);

private:
    QNode* head;  // начало очереди
    QNode* tail;  // конец очереди
};

#endif
