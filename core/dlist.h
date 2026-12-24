#ifndef DLIST_H
#define DLIST_H

#include "common.h"

struct DNode {
    string value;
    DNode* next;
    DNode* prev;
};

class DList {
public:
    DList();
    ~DList();

    void pushHead(const string& value);
    void pushTail(const string& value);
    void insertBefore(const string& target, const string& value);
    void insertAfter(const string& target, const string& value);

    string delHead();
    string delTail();
    string delBefore(const string& target);
    string delAfter(const string& target);
    string delValue(const string& value);

    int find(const string& value) const;
    string get(int index) const;
    int getSize() const;
    string print() const;
    string printReverse() const;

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
